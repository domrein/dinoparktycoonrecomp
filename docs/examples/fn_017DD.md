# Decomp: fn_017DD (linear 0x017DD), named `long_shr`

Applied to the tree. The cleaned body is in `src/recomp/long_shr.c` and is
linked into the game. The lifted body was removed from
`src/recomp/gen/recomp_001.c`; it stays in git history, verbatim in section (c)
below, in a comment above the cleaned code, and in the fidelity test
`src/recomp/fn_017DD_test.c`. The address symbol `fn_017DD` stays as a
one-line shim, so every existing call site is untouched; the dispatch entry
for 0x017DD points at `long_shr`.

This follows `docs/DECOMP_STRATEGY.md` and `todo.md`: docs first, then a
body commit (address name, cleaned body, fidelity test), then a separate name
commit.

## Why this function

- Leaf: 30 bytes of function, register arguments, no calls, no interrupts, no ports, no memory writes.
- The lifted block runs past the function's end (see Function boundary), which needed documenting.

## (a) Original assembly

Source: the original `DINOPARK.EXE`, local only (not in the repo), image
loaded at linear 0. Disassembled with `objdump -D -b binary -m i8086 -M intel`.
Every instruction matches the trailing asm comments in the lifted code.

```
17dd:  80 f9 10         cmp    cl,0x10
17e0:  73 10            jae    0x17f2
17e2:  8b da            mov    bx,dx
17e4:  d3 e8            shr    ax,cl
17e6:  d3 ea            shr    dx,cl
17e8:  f6 d9            neg    cl
17ea:  80 c1 10         add    cl,0x10
17ed:  d3 e3            shl    bx,cl
17ef:  0b c3            or     ax,bx
17f1:  cb               retf
17f2:  80 e9 10         sub    cl,0x10
17f5:  92               xchg   dx,ax
17f6:  33 d2            xor    dx,dx
17f8:  d3 e8            shr    ax,cl
17fa:  cb               retf
17fb:  07               pop    es
17fc:  0e               push   cs
17fd:  06               push   es
17fe:  8e c2            mov    es,dx
1800:  93               xchg   bx,ax
```

### Function boundary

The function ends at the `retf` at 0x17FA. Both paths end in a `retf` (0x17F1 and 0x17FA). The lifter's linear sweep went on into 0x17FB..0x17FD (`pop es`, `push cs`, `push es`), which fall into 0x17FE, the start of `fn_017FE`, and emitted them after the second `retf` with `fn_017FE(cpu); return; /* fallthrough 0x0017FE */`. In the lifted C those lines come after an unconditional `return`, so they never run. Checked in the image: no direct near call (`E8`), far call (`9A`), or short/near jump in segment 0 targets 0x17FB; the one word 0x17FB in the image is at 0x1E85, inside an unrelated instruction (`83 FB 17`). The dispatch table has no 0x017FB entry. `fn_017FE` is unchanged and still has its four far callers in `recomp_005.c`. The cleaned body drops the dead tail and says so in a comment; the fidelity test keeps it in the verbatim lifted copy with a `fn_017FE` stub that fails the test if it ever runs.

## (b) Ghidra pseudocode

Ghidra 12.2 decompiler output for `DINOPARK.EXE` (Old-style DOS Executable (MZ) loader, x86:LE:16:Real Mode, default auto-analysis), function at Ghidra `1000:17dd` = linear 0x017DD. Pasted verbatim from the local export `ghidra-export/fn_017DD.c` (not committed). See "Ghidra exports" in `docs/DECOMP_STRATEGY.md` for how it was generated and the address mapping.

```c
uint __cdecl16far fn_017DD(void)

{
  uint in_AX;
  byte in_CL;
  uint in_DX;
  
  if (in_CL < 0x10) {
    return in_AX >> (in_CL & 0x1f) | in_DX << (0x10 - in_CL & 0x1f);
  }
  return in_DX >> (in_CL - 0x10 & 0x1f);
}
```

### Ghidra vs the verified behavior

**Ghidra agrees with the shift formulas, including the 5-bit count mask, and drops half of the result.**

- The count < 16 branch `in_AX >> (in_CL & 0x1f) | in_DX << (0x10 - in_CL & 0x1f)` is the lift's AX out (`shr ax, cl` with the DX bits ORed in through `shl bx, cl`). For CL = 0 the left shift is by 16, so it adds 0, as in the cleaned C.
- The count >= 16 branch `in_DX >> (in_CL - 0x10 & 0x1f)` is the lift's AX out for that path. Ghidra's x86 model masks shift counts to 5 bits, same as the lift, so counts 48 to 63 behave as the verified code does, not as an 8086 would.

Differences:

- **DX out is not returned.** The function declares `uint` (one register) and drops the high word of the result: DX >> count (count < 16) or 0 (count >= 16).
- **BX and CL out are not shown** (BX holds the DX bits shifted left in the short path; CL ends as 16 - count or count - 16).
- **Flags** (`or ax, bx` flags; the `shr` flags on the long path) and the `retf` (SP + 4) are not shown.
- The three bytes after the second `retf` (0x17FB to 0x17FD) are not part of Ghidra's function, which agrees with the cleaned C dropping them.

The inputs are the unaffected registers AX, DX and CL, so the argument roles (a 32-bit value in DX:AX, count in CL) are recoverable from this output; the output roles are not.

## (c) Lifted recomp code, verbatim

From `src/recomp/gen/recomp_001.c` before the body commit:

```c
void fn_017DD(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_017DD");
    flags_cmp8(cpu, cpu->cl, 0x10);          /* cmp cl, 0x10 */
    if (cc_ae(cpu)) goto L_fn_017DD_000015;  /* jae 0x0015 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
    cpu->cl = (uint8_t)(flags_sub8(cpu, 0, cpu->cl)); /* neg cl */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, 0x10)); /* add cl, 0x10 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    { uint16_t _r = cpu->ax | cpu->bx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, bx */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_017DD_000015:;
    cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, 0x10)); /* sub cl, 0x10 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->es);                    /* push es */
    fn_017FE(cpu); return;                   /* fallthrough 0x0017FE */
}
```

## Contract read from the lift

| Item | Behavior | Evidence |
|---|---|---|
| Input | DX:AX value, CL count (CH not read) | `cmp cl, 0x10`, the shifts |
| DX:AX out | count < 16: value >> count. count >= 16: AX = DX >> ((count - 16) & 31) (0 if that is 16 or more), DX = 0 | both paths |
| BX | count < 16: the DX bits moved into AX (DX << (16 - count), 0 for count 0). count >= 16: unchanged | `mov bx, dx` / `shl bx, cl` |
| CL | count < 16: 16 - count. count >= 16: count - 16 | `neg cl` / `add cl, 0x10`; `sub cl, 0x10` |
| CH, SI, DI, BP, segments | unchanged | never written |
| SP | +4 (`retf`) | lifted `retf` |
| Return | pops IP and CS; a real IP goes to `recomp_dispatch` | lifted `retf` |

### Flags on return

count < 16: the compare, the two `shr`s and `neg` are all overwritten before anything reads them; `add cl, 0x10` leaves AF (always 0 here), `shl` writes no AF, and `or ax, bx` sets CF = OF = 0 and SF/ZF/PF from AX. count >= 16: `sub cl, 0x10` writes all six, `xor dx, dx` sets CF = OF = SF = 0, ZF = PF = 1 (AF kept), then `shr ax, cl` with a nonzero masked count sets CF (last bit out), OF (old top bit) and SF/ZF/PF; with a masked count of 0 (count 16, 48, 80, ...) it changes nothing. The cleaned code reproduces each of those.

Shift counts: the lift masks every shift count to 5 bits, as a 286 or later does (an 8086 does not mask). So counts 48..63 give `(value >> 16) >> (count - 48)`, not 0. The cleaned code follows the lift. The only static caller passes CL = 2.

### Callers and what they observe

One lifted direct far call: `fn_0EC68` (`recomp_007.c` line 5570), with `mov cl, 0x2`, DX:AX from `[bp-0x20]:[bp-0x22]`; it stores DX and AX back and then subtracts 1 (`sub` / `sbb`), so it reads DX:AX and overwrites the flags. One `9A` far call in the image (0xECE2). The dispatch table has `{0x017DD, ...}`.

## Name

`long_shr`: a 32-bit (long) logical shift right of DX:AX by CL. Inferred from behavior; no symbols or debug info. It is probably a compiler runtime helper, which was not confirmed.

Paul authorized naming these five helpers on 2026-12-14, after the verified
body passed its fidelity test. The name is marked as inferred in the source
comment and in the log.

## (d) Cleaned C

The old lifted code is in `//` comments directly above the new code in
`src/recomp/long_shr.c`. Changes from the lift, each justified from the asm:

1. `cmp cl, 0x10` / `jae` becomes `if (count < 0x10)`; its flags are dropped (both paths rewrite all six before a read).
2. Short path: `mov bx, dx` becomes the local `high`; `shr ax, cl` / `shr dx, cl` become plain `>>` (count < 16, flags overwritten by `neg`); `neg cl` becomes `0 - count` (flags overwritten by `add`); `add cl, 0x10` keeps `flags_add8`; `shl bx, cl` becomes a plain shift with 16 giving 0 (flags overwritten by `or`, no AF); `or ax, bx` keeps `flags_logic16`.
3. Long path: `sub cl, 0x10` keeps `flags_sub8`; `xchg ax, dx` / `xor dx, dx` become AX = DX, DX = 0 with `flags_logic16(0)`; `shr ax, cl` uses `shr16`, the lift's shift with the 5-bit mask.
4. Both `retf`s become one call to the `retf` helper after the if/else.
5. The dead tail after the second `retf` is dropped (see Function boundary).

No behavior was added, removed, or "improved".

## Verification

```
make test
```

`fn_017DD: ok, 33554432 cases` on Linux (clang): every CL 0..255 (CH random), and for each every AX (DX random) and every DX (AX random), random flags and registers; every 4096th case uses a real return IP so dispatch is compared. Compared all registers (32-bit), flags, SP, the stack window, dispatch, all of memory; also asserts the dead tail never ran. Contract checks: DX:AX against an independent formula, SP +4. Mutation checks: dropping `add cl, 0x10`'s flags failed 1050126 cases; removing the 5-bit mask failed 14614915. About 5 s on this box.

`fn_017DD_test.c` contains the lifted body copied verbatim (only the function
name differs) and calls the address symbol `fn_017DD`, so after the name
commit it checks the shim and `long_shr` together. The game links the
cleaned body: `make -j8 bin/dinopark` builds on Linux.

## Readability experiment

`long_shr_plain(value, count)` in `src/recomp/examples/fn_017DD_readable.c`, test `src/recomp/long_shr_plain_test.c` (written first; it failed to link before the experiment existed). Keeps the DX:AX value for every count, including the 5-bit mask quirk; drops BX/CL, flags and the far return. Name inferred. `long_shr_plain: ok, 1048587 checks`. Not behavior-preserving, not linked into the game, nothing in dispatch points at it.

## Open questions

- Ghidra pseudocode is now in section (b); where it disagrees with the verified behavior is listed there. The lift stays the spec.
- Real-mode 8086 does not mask shift counts; the lift (and this code) does. With the one caller passing CL = 2 it makes no difference today.
- What `fn_017FE` and its 3-byte prefix at 0x17FB are (it looks like an entry stub) was not traced; it is outside this function.
