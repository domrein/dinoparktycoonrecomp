# fn_0C5DF — check_timer_expired (inferred)

Linear address 0x0C5DF.

## Behavior

Far, entry 0B29:1A4F, no arguments.

DX:AX = fn_0C631() (deadline set by fn_0C607). If the deadline is less than the tick count ds:[0x25A]:ds:[0x258] (signed 32-bit), ds:[0x3D19] = 1. Returns AX = ds:[0x3D19].

## Test

src/recomp/fn_0C5DF_test.c, 4000 cases. Ticks at edges and around the deadline; fn_031FF and fn_0C631 stubbed. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

check_timer_expired, inferred from behavior. fn_0C5DF stays as a one-line shim in check_timer_expired.c.
