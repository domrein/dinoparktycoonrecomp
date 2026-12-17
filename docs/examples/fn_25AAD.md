# fn_25AAD (linear 0x25AAD)

Cleaned body of the routine that fills one 16-byte walker record: it enters from the left or right edge at random, at y 200, on a lane picked from the slot number. The name `init_side_walker` is inferred from behavior. `fn_25AAD` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 45 (survey category C: screen-edge constants 0x6E / 0x131 / 0xC8), depth 8.

## Behavior

Far (`retf`), entry `234B:25FD`. Argument `[bp+6]` slot n. Locals `[bp-4]/[bp-2]`: far pointer to the record `ds:[0xBB0C]:(ds:[0xBB0A] + n * 16)`.

1. Roll `fn_01B4D()` (looks like rand) `% 2` via `cwd / idiv`. Nonzero: `+0xC = 1, +8 = 1, +4 = 0x6E`. Zero: `+0xC = 0, +8 = 0xFFFF, +4 = 0x131`.
2. `+0xA = 0xC8`, `+0 = n * 3 + 8`.
3. Roll again `% 3` into `+2` (the remainder of a signed divide, so it can be negative).
4. `+6 = 0x60 - byte[far ds:[0x97F9] + rec[0] * 0x19 + 2] + (n < 4 ? -1 : n < 7 ? 0 : 1)` (signed compares).

The lifted function also contains the body of the next routine after its `retf` (code from 0x25B76 calling fn_2597F, fn_0BB0B, fn_0BCB4 and fn_0B977). It cannot run from this entry, and there is no dispatch entry or call for 0x25B76, so the cleaned body ends at the `retf`. The roll's `idiv` divides by the constants 2 and 3, so the lift's divide-error path cannot be taken and is not kept.

## Callers checked

- Two `push cs / call near` callers in recomp_012.c (lines 11582 and 11935); the test compares the whole CPU state anyway.
- Dispatch entry 0x25AAD.

## Test

`src/recomp/fn_25AAD_test.c`, 3000 cases. fn_01B4D and the stack check are recorded stubs with random AX, so both roll outcomes and negative remainders occur. n is 0..9 in 4 of 5 cases (all three lane adjustments), random otherwise. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- Start x **0x6E (110)** when entering from the left and **0x131 (305)** when entering from the right: the right-edge start assumes a 320-wide view (or a fixed area of it).
- y **0xC8 (200)** in +0xA: the screen height.
- Lane base 0x60 minus the picture height.

## Deviations from original

None.

## Name

`init_side_walker`, inferred from behavior: a random side (x 110 moving +1, or x 305 moving -1, with +0xC as the facing), y 200, and a lane from the slot number. What walks (visitor, dino) is not traced.

## Open questions

- Is fn_01B4D rand()? (two calls reduced with % 2 and % 3 here.)
- What table is ds:[0xBB0A] (16-byte walker records)?
