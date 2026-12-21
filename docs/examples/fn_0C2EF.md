# fn_0C2EF — mark_all_dirty_tiles (inferred)

Linear address 0x0C2EF.

## Behavior

Far. No arguments, no frame.

memset (fn_05000) both 0x208-byte dirty-tile maps at ds:0x91DB and ds:0x93E3 with 1:
the current map byte ds:[0x4292], then the other (neg / sbb / inc).

## Test

src/recomp/fn_0C2EF_test.c, 4000 cases. fn_031FF and fn_05000 are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

mark_all_dirty_tiles, inferred from behavior. fn_0C2EF stays as a one-line shim in mark_all_dirty_tiles.c.
