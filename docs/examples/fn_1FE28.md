# fn_1FE28 — place_flyby_critter (inferred)

Linear address 0x1FE28.

## Behavior

Far (retf), entry 1D0A:2D88. No arguments, no frame. Stack check. Called
near from food_shop_handler (fn_1F773) when food page button 0x71 or
0x72 is clicked.

If ds:[0x5EE7] == 0: return. If the mouse is inside the placement area
(x > 0x11 and y > 0x31 signed, x < 0x13A - DG_FONT word +0x96 unsigned,
y < 0xB1 - DG_FONT byte +0x98 - 4 signed): play the brush sound, append
{x, y, ds:[0x5EE3]} to ds:0xBA10, count ds:[0x5EE5]++; if the count is
10, drop the oldest record and count--; ds:[0x5EDD] = rand() % 100 + 1;
ds:[0x5EE7] = 0. Otherwise ds:[0x5EE7] = 1, update_flyby_sound(),
ds:[0x5EDD] = rand() % 100 + 1.

Screen constants: 0x13A (314) and 0xB1 (177) are placement bounds near
the right and bottom edges. Recorded in todo.md, unchanged.

## Callers checked

Near call at linear 0x1F905 in food_shop_handler.

## Test

src/recomp/fn_1FE28_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. Mouse positions cycle around every bound, the count reaches 10, and the early return runs. Uncovered: the fn_1FE28 shim only.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1FE28 shim, which the test does not call.

## Deviations from original

None.

## Name

place_flyby_critter, inferred from behavior. fn_1FE28 stays as a one-line shim in place_flyby_critter.c.
