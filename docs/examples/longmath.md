# Host re-check: Borland 32-bit multiply and divide

The five entries in `src/recomp/longmath.c`. This is the playbook's host
re-check (decision 4), not a new rewrite. The bodies were already host C.
The fidelity test is `src/recomp/longmath_fidelity_test.c`, in `make test`.

| Entry | Address | Job | Return |
|---|---|---|---|
| `fn_0163F` | `0x0163F` | far multiply, DX:AX * CX:BX | `retf`, SP += 4 |
| `fn_01AE8` | `0x01AE8` | near multiply, same product | `ret`, SP += 2 |
| `fn_0172F` | `0x0172F` | signed quotient, selector 0 | `retf 8`, SP += 12 |
| `fn_01736` | `0x01736` | unsigned quotient, selector 1 | `retf 8`, SP += 12 |
| `fn_0173E` | `0x0173E` | signed remainder, selector 2 | `retf 8`, SP += 12 |

Names stay the addresses. Nothing in a caller spells a role past "the
32-bit product" or "the 32-bit quotient / remainder".

## Oracles

Multiply: the lifted functions removed in `e370d81`, copied verbatim into
the test (only the name differs). The bytes at `0x163F` and `0x1AE8` in
`DINOPARK.EXE` are that routine (`push si`, two `xchg`, `mul`, `retf` /
`ret`).

Divide: the common body at linear `0x1749`, still in
`src/recomp/gen/recomp_001.c` as `L_fn_0171B_00002E` (it sits after
`fn_0171B`'s own `retf`, so that function never runs it). The image bytes
are `xor cx,cx; jmp 0x1749` at `0x172F`, `mov cx,1; jmp 0x1749` at
`0x1736`, and `mov cx,2; jmp 0x1749` at `0x173E`. The test calls that
body with the selector in CX.

`fn_01736`'s own lifted function, removed in `f550bc9`, was
`mov cx, 1; recomp_dispatch(...); return`. That missed the jump and
returned the product still in DX:AX, which is the ×5250 cash bug. The
oracle is the jump target, not that stub. `fn_0172F` was never a separate
lifted function; the host body has been in the tree since `aae00f8`.

## Callers checked

Direct calls: `fn_0163F` 87, `fn_01AE8` 14, `fn_0172F` 45, `fn_01736` 37,
`fn_0173E` 4. The addresses appear nowhere else except the dispatch
table, so no other literal indirect target is written down. A computed
dispatch could still reach them; the contract below is what every
direct caller uses.

After the call, each caller reads DX:AX (stores them, pushes them, or
tests them with a fresh `or` / `cmp`). The flag tests that follow are on
that new `or` or `cmp`, not on flags the helper left:

- `fn_0173E`: `recomp_012.c` `or ax, dx` then `je`; `recomp_014.c` `or dx, dx` then `jl` (two sites).
- `fn_0172F`: `recomp_011.c` `or dx, dx` then `jl`; `recomp_012.c` stores AX.
- `fn_01736`: `recomp_012.c` `or dx, dx` then `ja`; `recomp_012.c` `or dx, dx` then `jb`.
- `fn_0163F` / `fn_01AE8`: the next flag use is a `cmp` of DX or AX, or an `add` of the product into a global.

SI, DI, and BP stay the caller's registers (frame pointer, loop index).
Both sides preserve them. BX and CX are reloaded (`mov`, `pop`, `xor`,
`les`) before the next use. CS is assigned by the next lifted function
(`cpu->cs = SEG_...`); no caller reads it in between. SP must come back
by 4, 2, or 12 so the next push lands on the caller's frame.

Compared: DX:AX, SP, and SI, DI, BP. Multiply also compares BX, which
both sides preserve. Not compared: flags, CS, CX, and BX on the divide.

## Results

`make test` runs 66000 cases (edge pairs plus a seeded random sweep).
Zero failures. The product is the low 32 bits. The quotient truncates
toward zero. The remainder takes the dividend's sign. SP deltas are 4,
2, and 12.

## Deviations from original

1. **Multiply CX.** Asm: `xchg ax, cx` on the path where CX is not zero
   (`jcxz` skipped), so CX comes back holding the partial cross product.
   Host: CX stays what the caller passed. 40197 of the test cases differ
   only there. Callers reload CX. BX and SI match the lift.

2. **Multiply flags.** Asm: the last `add dx, si` sets the flags. Host:
   flags are left alone. Callers that branch do it with a later `cmp` or
   `or` of DX:AX.

3. **Divide BX.** Asm: BX is the divisor's low word and is not popped.
   Host: BX stays. Callers reload BX.

4. **Divide flags.** Same as the multiply: the body ends on an arithmetic
   flag update, and every branching caller recomputes flags from DX:AX.

5. **Zero divisor.** Asm at the `div bx` fast path (`L_fn_0171B_0000B2`):
   divisor 0 calls `recomp_div0` and then returns the dividend's low word
   for a quotient, or its high word for a remainder, with DX cleared.
   Host: DX:AX = 0, and the frame is still popped (`retf 8`). The guest
   installs no divide-error handler. The 5% cash step divides by 100 and
   50. 60 edge cases in the test, all counted, none failed.

6. **Signed quotient of `0x80000000 / -1`.** Asm: negating `0x80000000`
   is a no-op in this sequence (the value does not fit), both operands
   are negative so the final negate is skipped, and the lift returns
   `0x80000000`. Host: 0, because that quotient does not fit in a signed
   32-bit result. One edge case. No direct caller builds this pair. The
   remainder of the same pair is 0 on both sides.

## Open questions

None for these five. The unsigned remainder at `0x1743` (`mov cx, 3`
after the near-call thunk) still has no caller and no dispatch entry.
