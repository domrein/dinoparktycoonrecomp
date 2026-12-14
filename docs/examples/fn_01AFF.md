# Decomp: fn_01AFF (linear 0x01AFF), named `huge_ptr_cmp`

Applied to the tree. The cleaned body is in `src/recomp/huge_ptr_cmp.c` and is
linked into the game. The lifted body was removed from
`src/recomp/gen/recomp_001.c`; it stays in git history, verbatim in section (c)
below, in a comment above the cleaned code, and in the fidelity test
`src/recomp/fn_01AFF_test.c`. The address symbol `fn_01AFF` stays as a
one-line shim, so every existing call site is untouched; the dispatch entry
for 0x01AFF points at `huge_ptr_cmp`.

This follows `docs/DECOMP_STRATEGY.md` and `todo.md`: docs first, then a
body commit (address name, cleaned body, fidelity test), then a separate name
commit.

## Why this function

- Leaf: 33 bytes, register arguments, no calls, no interrupts, no ports.
- Its one caller reads CF, so it shows how flags-only results are kept.

## (a) Original assembly

Source: the original `DINOPARK.EXE`, local only (not in the repo), image
loaded at linear 0. Disassembled with `objdump -D -b binary -m i8086 -M intel`.
Every instruction matches the trailing asm comments in the lifted code.

```
1aff:  51               push   cx
1b00:  8a e8            mov    ch,al
1b02:  b1 04            mov    cl,0x4
1b04:  d3 e8            shr    ax,cl
1b06:  03 d0            add    dx,ax
1b08:  8a c5            mov    al,ch
1b0a:  8a e3            mov    ah,bl
1b0c:  d3 eb            shr    bx,cl
1b0e:  59               pop    cx
1b0f:  03 cb            add    cx,bx
1b11:  8a dc            mov    bl,ah
1b13:  25 0f 00         and    ax,0xf
1b16:  83 e3 0f         and    bx,0xf
1b19:  3b d1            cmp    dx,cx
1b1b:  75 02            jne    0x1b1f
1b1d:  3b c3            cmp    ax,bx
1b1f:  c3               ret
```

## (b) Ghidra pseudocode

Ghidra 12.2 decompiler output for `DINOPARK.EXE` (Old-style DOS Executable (MZ) loader, x86:LE:16:Real Mode, default auto-analysis), function at Ghidra `1000:1aff` = linear 0x01AFF. Pasted verbatim from the local export `ghidra-export/fn_01AFF.c` (not committed). See "Ghidra exports" in `docs/DECOMP_STRATEGY.md` for how it was generated and the address mapping.

```c
uint __cdecl16near fn_01AFF(void)

{
  uint in_AX;
  
  return in_AX & 0xf;
}
```

### Ghidra vs the verified behavior

**Ghidra misses the point of this function.** The verified result is the *flags* of a comparison of two normalized pointers (DX:AX against CX:BX), plus the normalized values left in DX, CX, AX and BX. Ghidra reports `return in_AX & 0xf`, which is only one of those side values:

- **The comparison is gone.** The `add dx, ax` / `add cx, bx` and the final `cmp dx, cx` / `jne` / `cmp ax, bx` only affect flags, and Ghidra drops results that live only in the flags. So it shows nothing about "first pointer below, equal, or above the second". The only caller (`fn_0501F`) branches on CF straight after the call.
- **Inputs are not shown.** DX, BX and CX are never mentioned; only AX appears (as `in_AX`).
- **Output registers are not shown.** DX out (`DX + (AX >> 4)`), CX out (`CX + (BX >> 4)`) and BX out (`BX & 0xF`) are missing; only the AX out (`AX & 0xF`) is visible.

Use this output only as a confirmation of the AX half. The lift and the asm in (a) are the spec; do not infer the function's purpose from this pseudocode.

## (c) Lifted recomp code, verbatim

From `src/recomp/gen/recomp_001.c` before the body commit:

```c
void fn_01AFF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01AFF");
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ch = (uint8_t)(cpu->al);            /* mov ch, al */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_ne(cpu)) goto L_fn_01AFF_000020;  /* jne 0x0020 */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
L_fn_01AFF_000020:;
    cpu->sp += 2; return;                    /* ret */
}
```

## Contract read from the lift

| Item | Behavior | Evidence |
|---|---|---|
| Input | first pointer DX:AX, second pointer CX:BX (segment:offset) | register reads before writes |
| DX out | DX + (AX >> 4), 16-bit wrap | `shr ax, cl` / `add dx, ax` |
| CX out | CX + (BX >> 4) | `pop cx` / `add cx, bx` |
| AX out | AX & 0xF | `mov al, ch` / `and ax, 0xF` |
| BX out | BX & 0xF | `mov bl, ah` / `and bx, 0xF` |
| Flags | from `cmp dx, cx`; if equal, from `cmp ax, bx` | the final compares |
| SI, DI, BP, segments | unchanged | never written |
| SP | +2 (near `ret`) | `cpu->sp += 2` |
| Stack bytes | the caller's CX stays at `ss:[sp-2]` (entry SP) | `push cx` |

### Flags on return

`shr`, `add` and `and` write flags, but `cmp dx, cx` always runs and rewrites all six arithmetic flags, so only the compares matter. When the normalized segments differ the flags are those of `cmp dx, cx`; when equal, those of `cmp ax, bx`. CF set means the first pointer is below the second (unsigned), ZF means equal.

### Callers and what they observe

One lifted direct near call: `fn_0501F` (`recomp_003.c` line 4038). It loads BX, DX, AX from its arguments (`[bp+0xA]`, `[bp+8]`, `[bp+6]`) and, after the call, branches on CF (`jae`), then sets DF (`std`) on one path. One `E8` call in the image lands on 0x1AFF (0x5031). The dispatch table has `{0x01AFF, ...}`.

## Name

`huge_ptr_cmp`: it compares two far pointers after normalizing them to paragraph:offset form, which is how a huge pointer is compared. Inferred from behavior; no symbols or debug info. It is probably a compiler runtime helper, which was not confirmed.

Paul authorized naming these five helpers on 2026-12-14, after the verified
body passed its fidelity test. The name is marked as inferred in the source
comment and in the log.

## (d) Cleaned C

The old lifted code is in `//` comments directly above the new code in
`src/recomp/huge_ptr_cmp.c`. Changes from the lift, each justified from the asm:

1. `push cx` kept, and `pop cx` reads the second segment back from the stack.
2. The register shuffling (`mov ch, al`, `mov cl, 4`, `mov al, ch`, `mov ah, bl`, `mov bl, ah`) becomes four expressions on named copies (`off1`, `seg1`, `off2`, `seg2`); CL = 4 and CH were scratch and end overwritten by the pop.
3. Flags of `shr`, `add`, `and` dropped (rewritten by `cmp dx, cx`).
4. `cmp dx, cx` / `jne` / `cmp ax, bx` become two `flags_cmp16` calls, the second only when equal.
5. `ret` stays `sp += 2`.

No behavior was added, removed, or "improved".

## Verification

```
make test
```

`fn_01AFF: ok, 9453568 cases` on Linux (clang): all 8^4 combinations of 0, 1, 0xF, 0x10, 0x7FFF, 0x8000, 0xFFF0, 0xFFFF with 4 flag patterns; every AX x 64 random others; every BX x 64 random others; 2^20 pairs with equal normalized segments so the second compare runs. Compared all registers (32-bit), flags, SP, the stack window, all of memory. Contract checks: DX, CX, AX, BX values, CF = below, ZF = equal, SP +2, the pushed CX word. The first draft of the cleaned code forgot the `pop cx` SP effect and this test caught it. Mutation checks: skipping the second compare failed 491861 cases; `>> 3` for `>> 4` failed 9448302.

`fn_01AFF_test.c` contains the lifted body copied verbatim (only the function
name differs) and calls the address symbol `fn_01AFF`, so after the name
commit it checks the shim and `huge_ptr_cmp` together. The game links the
cleaned body: `make -j8 bin/dinopark` builds on Linux.

## Readability experiment

None. The result is only in the flags, so a plain-C reading would be a different function; the brief said to skip it unless clearly warranted, and it is not.

## Open questions

- Ghidra pseudocode is now in section (b); where it disagrees with the verified behavior is listed there. The lift stays the spec.
- The segment add wraps at 16 bits (no carry into a 21st address bit); that is preserved, and whether any caller passes pointers where it matters was not checked.
