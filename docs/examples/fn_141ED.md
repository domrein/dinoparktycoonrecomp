# fn_141ED — clear_draw_list (inferred)

Linear address 0x141ED.

## Behavior

Far, entry 13C5:059D. No arguments, no frame.

memset(far ds:[0xA490], 0xFF, 0x960): marks every 10-byte entry of the draw list free (word +0 == 0xFFFF).

## Test

src/recomp/fn_141ED_test.c, 4000 cases. No arguments; list pointer random. fn_031FF and fn_05000 are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

clear_draw_list, inferred from behavior. fn_141ED stays as a one-line shim in clear_draw_list.c.
