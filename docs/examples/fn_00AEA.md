# Decomp: fn_00AEA (linear 0x00AEA), named `far_strlen`

Applied to the tree. The cleaned body is in `src/recomp/far_strlen.c` and is
linked into the game. The lifted body was removed from
`src/recomp/gen/recomp_000.c`; it stays in git history, verbatim in section (c)
below, in a comment above the cleaned code, and in the fidelity test
`src/recomp/fn_00AEA_test.c`. The address symbol `fn_00AEA` stays as a
one-line shim, so every existing call site is untouched; the dispatch entry
for 0x00AEA points at `far_strlen`.

This follows `docs/DECOMP_STRATEGY.md` and `todo.md`: docs first, then a
body commit (address name, cleaned body, fidelity test), then a separate name
commit.

## Why this function

- Leaf: 26 bytes, no calls, no interrupts, no ports, writes only its own stack words.
- Picked in the ranked pure-candidate list (2026-12-14) and authorized by Paul for cleaning.

## (a) Original assembly

Source: the original `DINOPARK.EXE`, local only (not in the repo), image
loaded at linear 0. Disassembled with `objdump -D -b binary -m i8086 -M intel`.
Every instruction matches the trailing asm comments in the lifted code.

```
aea:  55               push   bp
aeb:  8b ec            mov    bp,sp
aed:  06               push   es
aee:  57               push   di
aef:  c4 7e 06         les    di,DWORD PTR [bp+0x6]
af2:  33 c0            xor    ax,ax
af4:  b9 ff ff         mov    cx,0xffff
af7:  f2 ae            repnz scas al,BYTE PTR es:[di]
af9:  f7 d1            not    cx
afb:  8b c1            mov    ax,cx
afd:  48               dec    ax
afe:  5f               pop    di
aff:  07               pop    es
b00:  8b e5            mov    sp,bp
b02:  5d               pop    bp
b03:  cb               retf
```

## (b) Ghidra pseudocode

Ghidra 12.2 decompiler output for `DINOPARK.EXE` (Old-style DOS Executable (MZ) loader, x86:LE:16:Real Mode, default auto-analysis), function at Ghidra `1000:0aea` = linear 0x00AEA. Pasted verbatim from the local export `ghidra-export/fn_00AEA.c` (not committed). See "Ghidra exports" in `docs/DECOMP_STRATEGY.md` for how it was generated and the address mapping.

```c
int __cdecl16far fn_00AEA(char *param_1)

{
  char *pcVar1;
  uint uVar2;
  char *pcVar3;
  
  pcVar3 = (char *)param_1;
  uVar2 = 0xffff;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar1 != '\0');
  return ~uVar2 - 1;
}
```

### Ghidra vs the verified behavior

**Agrees with the verified behavior for the value in AX.** `~uVar2 - 1` with `uVar2` counting down from 0xFFFF equals the lift's `not cx` / `mov ax, cx` / `dec ax`, including the 0xFFFE result when no 0 byte is found within 65535 bytes.

Differences:

- Ghidra shows the far pointer as one `char *param_1` (it has no real-mode far pointer type here); the `les di, [bp+6]` segment and offset halves are not separated.
- **Not shown:** CX out (= AX + 1, the `not cx` value), the flags from `dec ax` (CF kept from the last compare), and the `retf` that pops four bytes of caller arguments (SP + 4).
- **ES and DI** are saved and restored by the function; Ghidra correctly shows no side effect for them.
- Like `fn_01DD7`, Ghidra assumes DF is clear; the lift reads DF (no `cld`).

No contradiction of the verified behavior.

## (c) Lifted recomp code, verbatim

From `src/recomp/gen/recomp_000.c` before the body commit:

```c
void fn_00AEA(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_00AEA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
```

## Contract read from the lift

| Item | Behavior | Evidence |
|---|---|---|
| Input | far pointer at `[bp+6]` (offset) and `[bp+8]` (segment), i.e. `ss:[sp+4]` and `ss:[sp+6]` at entry | `les di, [bp+6]` |
| AX out | bytes before the first 0, or 0xFFFE when none of the 65535 bytes looked at is 0 | `not cx` / `mov ax, cx` / `dec ax` |
| CX out | AX + 1 (the `not cx` value) | `not cx`, not changed after |
| BP, ES, DI | saved and restored | pushes and pops |
| BX, DX, SI, DS, SS | unchanged | never written |
| CS | set to `SEG_0000`, then whatever the retf path leaves | first line; `retf` |
| DF | read, not written | no `cld` |
| SP | +4 from entry (`retf`); the caller pops the 4 argument bytes | `retf` |
| Stack bytes | caller's BP, ES, DI stay below the return address | the three pushes |
| Return | pops IP and CS; a real IP (not 0xFFFF or 0) goes to `recomp_dispatch` | lifted `retf` |

### Flags on return

`xor ax, ax`'s flags are dropped: the first `scasb` compare (always run) rewrites all six. `not cx` and `mov ax, cx` write none. `dec ax` writes OF, AF, SF, ZF, PF and keeps CF from the last compare (clear when a 0 was found). The pops, `mov sp, bp` and `retf` write none.

### Callers and what they observe

No direct call in the lifted code (`grep fn_00AEA(cpu)`: none). In the image: no `9A` far call to 0000:0AEA, no `E8` near call to it, and the word 0x0AEA does not occur. The dispatch table has `{0x00AEA, fn_00AEA}`, so a computed far call could reach it; none was found statically. It may be unused library code.

## Name

`far_strlen`: it takes one far pointer argument and returns the length of the 0-terminated byte string there in AX. Inferred from behavior; no symbols or debug info.

Paul authorized naming these five helpers on 2026-12-14, after the verified
body passed its fidelity test. The name is marked as inferred in the source
comment and in the log.

## (d) Cleaned C

The old lifted code is in `//` comments directly above the new code in
`src/recomp/far_strlen.c`. Changes from the lift, each justified from the asm:

1. `push bp` / `mov bp, sp` / `push es` / `push di` and their pops are kept: the pushed words stay in the stack.
2. `les di, [bp+6]` becomes two `mem_read16` calls, offset then segment, as the lift reads them, assigned to DI and ES.
3. `xor ax, ax` becomes `cpu->ax = 0`; its flags are dropped (the first scan compare rewrites them).
4. `repnz scasb` becomes the `repnz_scasb` loop, same reads and order.
5. `not cx` / `mov ax, cx` / `dec ax` become `cx = ~cx; ax = dec16(cx)`.
6. `mov sp, bp` is dropped: after two pushes and two pops SP already equals BP, and nothing else moves SP.
7. `retf` is the `retf` helper, the lifted logic unchanged.

No behavior was added, removed, or "improved".

## Verification

```
make test
```

`fn_00AEA: ok, 44736 cases` on Linux (clang). Same inputs as fn_01DD7 (lengths 0..300 plus 511/4095/65533/65534, a 0 just past the scan, no 0 in the segment; 4 segments x 6 offsets, wrapping; DF clear and set; 30000 random), with the far return IP the 0xFFFF marker in most cases and 0 or 0x1234 in the rest, so the dispatch path is compared. Contract checks: AX equals the expected length; SP delta +4. Mutation checks: dropping the CF restore failed 96 cases; not restoring ES failed 44735.

`fn_00AEA_test.c` contains the lifted body copied verbatim (only the function
name differs) and calls the address symbol `fn_00AEA`, so after the name
commit it checks the shim and `far_strlen` together. The game links the
cleaned body: `make -j8 bin/dinopark` builds on Linux.

## Readability experiment

`far_strlen_plain(mem, seg, off)` in `src/recomp/examples/fn_00AEA_readable.c`, test `src/recomp/far_strlen_plain_test.c` (written first). Name inferred. `far_strlen_plain: ok, 3007 checks`. Not behavior-preserving, not linked into the game, nothing in dispatch points at it.

## Open questions

- Ghidra pseudocode is now in section (b); where it disagrees with the verified behavior is listed there. The lift stays the spec.
- No static caller found. Whether anything reaches it through dispatch at run time is unknown.
