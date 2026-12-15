#!/usr/bin/env python3
"""Regenerate the decomp ledger from the lifted code.

Usage (from the repo root):  make ledger   (or: python3 tools/ledger/gen_ledger.py)
Writes docs/ledger.csv and docs/LEDGER.md. Reads only files in the repo:
  src/recomp/gen/recomp_*.c        lifted bodies (asm in trailing comments)
  src/recomp/gen/recomp_all.h      prototypes (names with a linear-address comment)
  src/recomp/gen/recomp_dispatch.c address -> C symbol table
  src/recomp/*.c                   hand-written bodies, shims, host callers
  tools/ledger/status.csv          hand-maintained status/name/note overrides
  tools/ledger/widescreen.csv      reviewed result of docs/widescreen-survey.md
  tools/ledger/balance.csv         reviewed result of docs/balance-survey.md
No game files are read. Output is deterministic (sorted, no timestamps).
"""
import csv, os, re, sys
from collections import Counter, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GEN = os.path.join(ROOT, 'src', 'recomp', 'gen')
HOST = os.path.join(ROOT, 'src', 'recomp')
HERE = os.path.dirname(os.path.abspath(__file__))
STACK_CHECK = 'fn_031FF'   # prologue stack-overflow check; ignored for leaf and depth
STATUSES = ['lifted', 'cleaned-verified', 'named', 'native', 'blocked', 'host-recheck', 'host']

DEF_RE = re.compile(r'^void\s+(\w+)\s*\(\s*(?:struct\s+)?CPU\s*\*\s*cpu\s*\)\s*(\{.*)?$')
ASM_RE = re.compile(r'/\*\s*(.*?)\s*\*/\s*$')
CALL_RE = re.compile(r'\b(\w+)\(cpu\)')
MARKERS = ('far call return addr', 'near call return addr', 'nop')


def read(p):
    with open(p, encoding='utf-8', errors='replace') as f:
        return f.read().split('\n')


def parse_bodies(path):
    """(name, first_line, [lines]) for each top-level void f(CPU *cpu) definition."""
    lines = read(path)
    cur = None; start = 0; body = []
    for i, l in enumerate(lines, 1):
        m = DEF_RE.match(l)
        if m:
            if cur: yield cur, start, body
            cur, start, body = m.group(1), i, ([m.group(2)] if m.group(2) else [])
            continue
        if cur is not None:
            if l.startswith('}') and not l.startswith('};'):
                yield cur, start, body; cur = None
            else:
                body.append(l)
    if cur: yield cur, start, body


def main():
    disp = {}
    for l in read(os.path.join(GEN, 'recomp_dispatch.c')):
        m = re.match(r'\s*\{0x([0-9A-Fa-f]+),\s*(\w+)\}', l)
        if m: disp[int(m.group(1), 16)] = m.group(2)
    sym2addr = {v: k for k, v in disp.items()}
    for l in read(os.path.join(GEN, 'recomp_all.h')):
        m = re.match(r'void (\w+)\(CPU \*cpu\);.*?0x([0-9A-Fa-f]{5})', l)
        if m: sym2addr.setdefault(m.group(1), int(m.group(2), 16))

    def addr_of(name):
        if name in sym2addr: return sym2addr[name]
        m = re.fullmatch(r'fn_([0-9A-Fa-f]{5})', name)
        return int(m.group(1), 16) if m else None

    bodies = []
    for fn in sorted(os.listdir(GEN)):
        if re.fullmatch(r'recomp_\d+\.c', fn):
            for name, start, body in parse_bodies(os.path.join(GEN, fn)):
                bodies.append(('gen', fn, name, start, body))
    for fn in sorted(os.listdir(HOST)):
        if fn.endswith('.c') and not fn.endswith('_test.c'):
            for name, start, body in parse_bodies(os.path.join(HOST, fn)):
                bodies.append(('host', fn, name, start, body))

    funcs = {}
    def rec(a):
        if a not in funcs:
            funcs[a] = dict(symbol=disp.get(a, 'fn_%05X' % a), defs=[], insns=0, callees=set(),
                            indirect=0, memw=False, portint=False, host_callers=set())
        return funcs[a]
    for a in disp: rec(a)

    for kind, fname, name, start, body in bodies:
        a = addr_of(name)
        if a is None:
            if kind == 'host':   # host helper that is not itself a game function
                for l in body:
                    for c in CALL_RE.findall(l):
                        ca = addr_of(c)
                        if ca is not None: rec(ca)['host_callers'].add(fname)
            continue
        r = rec(a)
        r['defs'].append((kind, fname, start))
        for l in body:
            m = ASM_RE.search(l)
            asm = m.group(1) if m else ''
            code = l[:m.start()].strip() if m else l.strip()
            if kind == 'gen' and m and code and not code.endswith(':;') and asm not in MARKERS:
                r['insns'] += 1
            for c in CALL_RE.findall(l):
                ca = addr_of(c)
                if ca is not None and ca != a: r['callees'].add(ca)
            # a far return (retf/iret) also calls recomp_dispatch; it is not an indirect call
            if ('dispatch_far' in l or 'recomp_dispatch(' in l) and not re.match(r'(retf|iret)\b', asm):
                r['indirect'] += 1
            if 'mem_write' in l or re.search(r'\b(stos|movs)[bw]\b', asm): r['memw'] = True
            if ('port_in' in l or 'port_out' in l or re.match(r'(int|in|out)\b', asm)
                    or 'int_handler' in l or 'mouse_int33' in l):
                r['portint'] = True
    for r in funcs.values():
        r['callees'] = set(c for c in r['callees'] if c in funcs)

    callers = defaultdict(set)
    for a, r in funcs.items():
        for c in r['callees']: callers[c].add(a)

    graph = {a: sorted(c for c in r['callees'] if funcs[c]['symbol'] != STACK_CHECK) for a, r in funcs.items()}
    # iterative Tarjan; SCCs come out callees-first, so depth can be filled in order
    index = {}; low = {}; onstk = set(); stk = []; comp = {}; comps = []; n = 0
    for root in sorted(graph):
        if root in index: continue
        work = [(root, 0)]
        while work:
            v, i = work.pop()
            if i == 0:
                index[v] = low[v] = n; n += 1; stk.append(v); onstk.add(v)
            recurse = False
            for j in range(i, len(graph[v])):
                w = graph[v][j]
                if w not in index:
                    work.append((v, j + 1)); work.append((w, 0)); recurse = True; break
                elif w in onstk:
                    low[v] = min(low[v], index[w])
            if recurse: continue
            if low[v] == index[v]:
                c = []
                while True:
                    w = stk.pop(); onstk.discard(w); comp[w] = len(comps); c.append(w)
                    if w == v: break
                comps.append(c)
            if work:
                u = work[-1][0]; low[u] = min(low[u], low[v])
    cdepth = {}
    for ci, members in enumerate(comps):
        d = 0
        for v in members:
            for w in graph[v]:
                if comp[w] != ci: d = max(d, cdepth[comp[w]] + 1)
        cdepth[ci] = d

    over = {}
    sp = os.path.join(HERE, 'status.csv')
    if os.path.exists(sp):
        for row in csv.DictReader(open(sp, encoding='utf-8')):
            over[int(row['address'], 16)] = row
    ws = {}
    wp = os.path.join(HERE, 'widescreen.csv')
    if os.path.exists(wp):
        for row in csv.DictReader(open(wp, encoding='utf-8')):
            ws[int(row['address'], 16)] = row
    bal = {}
    bp = os.path.join(HERE, 'balance.csv')
    if os.path.exists(bp):
        for row in csv.DictReader(open(bp, encoding='utf-8')):
            bal[int(row['address'], 16)] = row

    rows = []
    for a in sorted(funcs):
        r = funcs[a]
        sym = r['symbol']
        name = '' if re.fullmatch(r'fn_[0-9A-Fa-f]{5}', sym) else sym
        gen_defs = [d for d in r['defs'] if d[0] == 'gen']
        host_defs = [d for d in r['defs'] if d[0] == 'host']
        where = '; '.join('%s:%d' % (d[1], d[2]) for d in (gen_defs + host_defs))
        # a body that exists only outside gen/ predates the playbook and must be re-checked
        status = 'lifted' if gen_defs or not host_defs else 'host-recheck'
        note = 'name only; body still lifted' if (name and gen_defs) else ''
        o = over.get(a)
        if o:
            status = o['status'] or status
            note = o.get('note') or note
            name = o.get('name') or name
        w = ws.get(a)
        b = bal.get(a)
        rows.append(dict(
            address='0x%05X' % a, name=name, status=status,
            insns=r['insns'] if gen_defs else '',
            callees=len(r['callees']), indirect=r['indirect'], callers=len(callers[a]),
            host_callers=';'.join(sorted(r['host_callers'])),
            writes_mem='yes' if r['memw'] else 'no', port_int='yes' if r['portint'] else 'no',
            widescreen='yes' if w else 'no', ws_category=w['categories'] if w else '',
            ws_hits=w['hits'] if w else '', ws_rank=w['top10_rank'] if w else '',
            balance='yes' if b else 'no', bal_category=b['categories'] if b else '',
            bal_rank=b['bal_rank'] if b else '',
            leaf='yes' if not graph[a] and not r['indirect'] else 'no',
            depth=cdepth[comp[a]], recursive='yes' if len(comps[comp[a]]) > 1 else 'no',
            file=where, note=note))

    def key(x):
        group = 0 if x['widescreen'] == 'yes' else (1 if x['balance'] == 'yes' else 2)
        return (x['depth'], group,
                int(x['ws_rank']) if x['ws_rank'] else 99,
                int(x['bal_rank']) if x['bal_rank'] else 99,
                x['insns'] if x['insns'] != '' else 0, x['address'])
    for i, x in enumerate(sorted([x for x in rows if x['status'] == 'lifted'], key=key), 1):
        x['order'] = i
    for x in rows: x.setdefault('order', '')

    cols = ['address', 'name', 'status', 'order', 'depth', 'leaf', 'recursive', 'insns', 'callees',
            'indirect', 'callers', 'host_callers', 'writes_mem', 'port_int', 'widescreen',
            'ws_category', 'ws_hits', 'ws_rank', 'balance', 'bal_category', 'bal_rank', 'file', 'note']
    with open(os.path.join(ROOT, 'docs', 'ledger.csv'), 'w', newline='', encoding='utf-8') as f:
        wr = csv.DictWriter(f, fieldnames=cols, lineterminator='\n'); wr.writeheader()
        for x in rows: wr.writerow({c: x[c] for c in cols})

    st = Counter(x['status'] for x in rows)
    nleaf = sum(x['leaf'] == 'yes' for x in rows)
    nleaf_l = sum(x['leaf'] == 'yes' and x['status'] == 'lifted' for x in rows)
    nws = sum(x['widescreen'] == 'yes' for x in rows)
    nbal = sum(x['balance'] == 'yes' for x in rows)
    nbal_l = sum(x['balance'] == 'yes' and x['status'] == 'lifted' for x in rows)
    o = ['# Decomp ledger', '',
         'Generated by `tools/ledger/gen_ledger.py` (`make ledger`). Do not edit by hand:',
         'change `tools/ledger/status.csv` (status, name, note) or the code, then regenerate.',
         'The full table is `docs/ledger.csv`. How to use it: `docs/DECOMP_PLAYBOOK.md` section 2.', '',
         '## Totals', '', '| Measure | Count |', '|---|---|',
         '| Functions (dispatch table plus defined bodies) | %d |' % len(rows)]
    for s in STATUSES + sorted(set(st) - set(STATUSES)):
        o.append('| Status `%s` | %d |' % (s, st.get(s, 0)))
    o += ['| Leaves (no calls except `%s`, no indirect dispatch) | %d (%d still lifted) |' % (STACK_CHECK, nleaf, nleaf_l),
          '| In a recursive cycle | %d |' % sum(x['recursive'] == 'yes' for x in rows),
          '| Widescreen-relevant (survey) | %d |' % nws,
          '| Balance-relevant (survey) | %d (%d still lifted) |' % (nbal, nbal_l),
          '| Max depth | %d |' % max(x['depth'] for x in rows), '',
          '## Columns', '',
          '- `status`: lifted, cleaned-verified, named, native, blocked (playbook section 2). `host-recheck` = body hand-written in `src/recomp/*.c` before the playbook (`longmath.c`, `vline.c`, `dialog.c`, `dino_impl.c`); to be re-checked against the current standard: a fidelity test of observable behavior against the lifted asm, deviations documented (playbook section 9, decision 4). `host` = such a body after a re-check that fits no other status.',
          '- `order`: suggested work order among `lifted` rows: depth first; inside a depth, widescreen top-10 rank, then other widescreen rows, then balance top-10 rank, then other balance rows, then smallest first.',
          '- `depth`: 0 = calls nothing but the stack check `%s`; otherwise 1 + the deepest direct callee. Functions in a recursive cycle share a depth. Indirect calls and jumps are not followed; they are counted in `indirect` (`dispatch_far`, and `recomp_dispatch` other than the far-return check), and such a function is never a `leaf`.' % STACK_CHECK,
          '- `callees` / `callers`: distinct direct calls written as `name(cpu)` in the bodies (lifted and host). Callers through the driver table (`ds:0xA240..0xA2C8`) or `recomp_dispatch` are not counted, so 0 callers does not mean dead code. `host_callers` lists host files that call it.',
          '- `insns`: lifted instructions with an asm comment, call markers excluded (empty for host-only bodies). A lifted body can run past a `retf` into another entry; the count covers the whole body.',
          '- `writes_mem`: any `mem_write*`, `stos` or `movs`. `port_int`: `in` / `out` / `int`, or a port/int host hook.',
          '- `widescreen`, `ws_category` (A address math, B clip/bounds, C full-screen copy/rect, D layout), `ws_hits`, `ws_rank`: from `tools/ledger/widescreen.csv`, the reviewed result of `docs/widescreen-survey.md`. Not recomputed by this script.',
          '- `balance`, `bal_category` (E economy/prices/bank, V visitors/admission/concessions, D dinos, S staff, R random events, T simulation step/data load, W win/lose/score), `bal_rank`: from `tools/ledger/balance.csv`, the reviewed result of `docs/balance-survey.md`. Not recomputed by this script.', '',
          '## Next 40 by order', '',
          '| order | address | name | depth | insns | callers | writes mem | port/int | ws |', '|---|---|---|---|---|---|---|---|---|']
    for x in sorted([x for x in rows if x['order'] != ''], key=lambda x: x['order'])[:40]:
        wsx = (x['ws_category'] + (' #' + x['ws_rank'] if x['ws_rank'] else '')) if x['widescreen'] == 'yes' else ''
        o.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (x['order'], x['address'], x['name'], x['depth'], x['insns'],
                 x['callers'], x['writes_mem'], x['port_int'], wsx))
    o += ['', '## Widescreen top 10', '',
          '| rank | address | status | order | depth | leaf | insns | callers | category |', '|---|---|---|---|---|---|---|---|---|']
    for x in sorted([x for x in rows if x['ws_rank']], key=lambda x: int(x['ws_rank'])):
        o.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (x['ws_rank'], x['address'], x['status'], x['order'], x['depth'],
                 x['leaf'], x['insns'], x['callers'], x['ws_category']))
    o += ['', '## Balance top 10', '',
          '| rank | address | status | order | depth | leaf | insns | callers | category |', '|---|---|---|---|---|---|---|---|---|']
    for x in sorted([x for x in rows if x['bal_rank']], key=lambda x: int(x['bal_rank'])):
        o.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (x['bal_rank'], x['address'], x['status'], x['order'], x['depth'],
                 x['leaf'], x['insns'], x['callers'], x['bal_category']))
    o += ['', '## Rows that are not plain lifted, or carry a name', '',
          '| address | name | status | file | note |', '|---|---|---|---|---|']
    for x in rows:
        if x['status'] != 'lifted' or x['name'] or x['note']:
            o.append('| %s | %s | %s | %s | %s |' % (x['address'], x['name'], x['status'], x['file'], x['note']))
    with open(os.path.join(ROOT, 'docs', 'LEDGER.md'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(o) + '\n')
    print('ledger: %d functions; %s; %d leaves (%d lifted); %d widescreen; %d balance (%d lifted)' % (
        len(rows), ', '.join('%s %d' % kv for kv in sorted(st.items())), nleaf, nleaf_l, nws, nbal, nbal_l))


if __name__ == '__main__':
    main()
