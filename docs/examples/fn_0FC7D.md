# fn_0FC7D — clear_page_rows (inferred)

Linear address 0x0FC7D.

## Behavior

Far call. Arguments: page byte [bp+6], row words [bp+8] (SI) and [bp+0xA] (DI). Clears rows SI..DI of one drawing page. With the Mode X driver (ds:[0xA27E] != 0) it picks a window: page 0 -> ds:[0x4292]; page 3 -> 1 if ds:[0x4292] == 0 else 0 (neg/sbb/inc); page 1 -> 1; other -> 2; then calls slot ds:[0xA296](window, SI, DI). Without it: page 0 -> slot ds:[0xA296](0, SI, DI); page 2 -> slot ds:[0xA292](ds:[0xA0BF]:[0xA0C1], SI, DI); other -> slot ds:[0xA292](ds:[0xA0C3]:[0xA0C5], SI, DI). Same page mapping as clear_fullscreen (fn_0FD31).

## Callers checked

show_fatal_error (fn_0EB32) calls it as fn_0FC7D(3, 0, 0xC7), fn_0FC7D(0, 0, 0xC7), fn_0FC7D(3, 0, 0xC7); also the dispatch table. No caller reads a register afterwards.

## Test

`src/recomp/fn_0FC7D_test.c`, 4000 cases: DS 0x2000; callees and fn_031FF recording stubs. ds:[0xA27E] 0/nonzero; page 0, 1, 2, 3 and others; ds:[0x4292] 0/nonzero; both stack-check paths. All branches reachable. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Screen constants

None in this function.

## Deviations from original

none

## Name

`clear_page_rows`, inferred from behavior. `fn_0FC7D` stays as a one-line shim in `clear_page_rows.c`.
