# Decomp: fn_01DD7 (linear 0x01DD7), named `near_strlen`

Applied to the tree. The cleaned body is in `src/recomp/near_strlen.c` and is
linked into the game. The lifted body was removed from
`src/recomp/gen/recomp_002.c`; it stays in git history, verbatim in section (c)
below, in a comment above the cleaned code, and in the fidelity test
`src/recomp/fn_01DD7_test.c`. The address symbol `fn_01DD7` stays as a
one-line shim, so every existing call site is untouched; the dispatch entry
for 0x01DD7 points at `near_strlen`.

This follows `docs/DECOMP_STRATEGY.md` and `todo.md`: docs first, then a
body commit (address name, cleaned body, fidelity test), then a separate name
commit.

## Why this function

- Leaf: 13 bytes, no calls, no interrupts, no ports, writes only its own stack word.
- Picked in the ranked pure-candidate list (2026-12-14) and authorized by Paul for cleaning.
- Exhaustively checkable against the lifted body for every string length the scan can report.

## (a) Original assembly

Source: the original `DINOPARK.EXE`, local only (not in the repo), image
loaded at linear 0. Disassembled with `objdump -D -b binary -m i8086 -M intel`.
Every instruction matches the trailing asm comments in the lifted code.

```
1dd7:  57               push   di
1dd8:  b9 ff ff         mov    cx,0xffff
1ddb:  32 c0            xor    al,al
1ddd:  f2 ae            repnz scas al,BYTE PTR es:[di]
1ddf:  f7 d1            not    cx
1de1:  49               dec    cx
1de2:  5f               pop    di
1de3:  c3               ret
```

## (b) Ghidra pseudocode

Ghidra 12.2 decompiler output for `DINOPARK.EXE` (Old-style DOS Executable (MZ) loader, x86:LE:16:Real Mode, default auto-analysis), function at Ghidra `1000:1dd7` = linear 0x01DD7. Pasted verbatim from the local export `ghidra-export/fn_01DD7.c` (not committed). See "Ghidra exports" in `docs/DECOMP_STRATEGY.md` for how it was generated and the address mapping.

```c
void __cdecl16near fn_01DD7(void)

{
  char *pcVar1;
  int iVar2;
  char *unaff_DI;
  undefined2 unaff_ES;
  
  iVar2 = -1;
  do {
    if (iVar2 == 0) {
      return;
    }
    iVar2 = iVar2 + -1;
    pcVar1 = unaff_DI;
    unaff_DI = unaff_DI + 1;
  } while (*pcVar1 != '\0');
  return;
}
```

### Ghidra vs the verified behavior

**Ghidra gets the loop right and loses the result.** The loop is `repnz scasb` against 0 over ES:DI with a 0xFFFF count, as in the lift. Differences from the verified behavior:

- **No return value.** Ghidra declares `void` and drops the whole result: the string length is left in **CX** (`not cx` / `dec cx`), and Ghidra's final `iVar2` is never returned. The two `return` statements are the `cx == 0` exit and the byte-found exit; they are the same `ret`, with different CX values that Ghidra does not expose.
- **Inputs are shown as "unaffected" registers.** The string pointer appears as `unaff_DI` and `unaff_ES` (ES is never read in the C, although the scan reads `es:[di]`). The source of the string (ES:DI) is not visible as a parameter.
- **Flags dropped.** The CF/ZF/SF/OF/PF/AF left by `dec cx` (CF from the last compare) are not represented; the cleaned C keeps them exact.
- **DF.** Ghidra assumes the direction flag is clear (it steps `DI + 1`). The lift reads DF and steps down when it is set. The asm has no `cld`, so the verified behavior depends on the caller's DF.
- **DI restore** (`push di` / `pop di`) is correctly folded away: the net DI is the same.

So the verified contract (length in CX, not AX) is the thing to take from the lift, not from this output.

## (c) Lifted recomp code, verbatim

From `src/recomp/gen/recomp_002.c` before the body commit:

```c
void fn_01DD7(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01DD7");
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    cpu->cx = (uint16_t)(~cpu->cx);          /* not cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->sp += 2; return;                    /* ret */
}
```

## Contract read from the lift

| Item | Behavior | Evidence |
|---|---|---|
| Input | string at ES:DI; AL is not an input (`xor al, al`) | `repnz scas al, es:[di]` |
| CX out | bytes before the first 0, or 0xFFFE when none of the 65535 bytes looked at is 0 | `mov cx,0xFFFF` / `repnz scasb` / `not cx` / `dec cx` |
| AL | 0 | `xor al, al` |
| DI | saved and restored | `push di` ... `pop di` |
| AH, BX, DX, SI, BP, DS, ES, SS | unchanged | never written |
| CS | set to `SEG_0000` (0) | first line of the lifted body |
| DF | read, not written: DF = 1 scans downward | no `cld`; lift steps DI by `df(cpu)` |
| SP | +2 from entry (near `ret`) | `ret` lifted as `cpu->sp += 2` |
| Stack bytes | the caller's DI stays in the word at `ss:[sp-2]` (entry SP) | `push16(cpu, cpu->di)` |
| Memory reads | one byte per scan step, in order | `mem_read8` in the scan loop |

### Flags on return

`xor al, al` writes CF, OF, SF, ZF, PF, but the first `scasb` compare (always run, CX starts at 0xFFFF) rewrites all six arithmetic flags, so the `xor`'s flags are dropped. After the scan, `not cx` writes no flags. `dec cx` writes OF, AF, SF, ZF, PF from the result and leaves CF from the last compare `cmp 0, byte`: clear when a 0 was found, set when the scan ran out. The cleaned code keeps that exactly (`dec16`).

### Callers and what they observe

Six lifted direct near calls: `recomp_002.c` lines 713, 762, 787 (in `fn_01DBD`) and 1395, 1444, 1469 (in `fn_01DED`). Each loads ES:DI (DI = 0x7858) just before the call and then runs `cmp cx, word ss:[bp-0xA]`, so the caller reads CX and overwrites every flag. In the image, a scan of segment 0 for `E8` near calls that land on 0x1DD7 finds three (0x208E, 0x20EE, 0x2120); the six lifted sites are in two lifted functions whose relation was not traced (open question). The dispatch table has `{0x01DD7, ...}`, so a computed call could also reach it; static far calls (`9A`) to 0000:1DD7: none.

## Name

`near_strlen`: it is reached by a near `call`/`ret` and returns the length of a 0-terminated byte string in CX. Inferred from behavior; there are no symbols or debug info. The string is at ES:DI, so "near" describes the call, not the pointer.

Paul authorized naming these five helpers on 2026-12-14, after the verified
body passed its fidelity test. The name is marked as inferred in the source
comment and in the log.

## (d) Cleaned C

The old lifted code is in `//` comments directly above the new code in
`src/recomp/near_strlen.c`. Changes from the lift, each justified from the asm:

1. `push di` and `pop di` are kept: the pushed word stays in the stack below the return address.
2. `xor al, al` becomes `cpu->al = 0`. Its flags are dropped because the first `scasb` compare rewrites all of them and always runs (CX = 0xFFFF).
3. `repnz scasb` becomes the `repnz_scasb` loop: CX -= 1, compare AL with es:[di] using `flags_cmp8`, step DI by DF, stop on equal. Same reads, same order, same final CX, DI and flags.
4. `not cx` / `dec cx` become `cx = dec16(~cx)`: dec writes OF, AF, SF, ZF, PF and keeps CF, as the lift does.
5. `ret` stays `sp += 2`.

No behavior was added, removed, or "improved".

## Verification

```
make test
```

`fn_01DD7: ok, 44736 cases` on Linux (clang). Strings of every length 0..300 plus 511, 4095, 65533 and 65534, a 0 just past the 65535 bytes looked at, and no 0 in the whole segment, at segments 0000/1234/F000/FFFF and offsets 0000/0001/7FFF/FF00/FFF0/FFFF (wrapping across the segment end), DF clear and set, plus 30000 random cases. Compared: all registers (32-bit), flags, SP, the stack window, all of memory. Contract checks: CX equals the expected length, SP delta is +2. Mutation check: dropping the CF restore in `dec16` made 96 cases fail (the no-0 cases), so the test can fail.

`fn_01DD7_test.c` contains the lifted body copied verbatim (only the function
name differs) and calls the address symbol `fn_01DD7`, so after the name
commit it checks the shim and `near_strlen` together. The game links the
cleaned body: `make -j8 bin/dinopark` builds on Linux.

## Readability experiment

`near_strlen_plain(mem, seg, off)` in `src/recomp/examples/fn_01DD7_readable.c`, test `src/recomp/near_strlen_plain_test.c` (written first; it failed to link before the experiment existed). Forward only, reads the flat array, no registers or flags. Name inferred. `near_strlen_plain: ok, 3007 checks`. Not behavior-preserving, not linked into the game, nothing in dispatch points at it.

## Open questions

- Ghidra pseudocode is now in section (b); where it disagrees with the verified behavior is listed there. The lift stays the spec.
- Six lifted call sites in `fn_01DBD` and `fn_01DED` versus three `E8` calls found in the image: whether those two lifted functions overlap the same code was not traced.
- What the string at DS-relative 0x7858 (the callers' DI) is.
