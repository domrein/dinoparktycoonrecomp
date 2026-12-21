# fn_1C27D — reset_click_state (inferred)

Linear address 0x1C27D.

## Behavior

Far, entry 1B5D:0CAD. No arguments, no frame. Stack check.

Clears the far pointer ds:[0x5913]:[0x5915] (the object under the mouse
when pressed, used by park_frame), the button-held flag ds:[0x5917] and
ds:[0x5919], then calls fn_07A6D, which clears the mouse button state
(ds:[0x9AAF], ds:[0x9AB1], ds:[0x9C], ds:[0x9ABB], ds:[0x9ABD] = 0xFFFF).
Called when leaving the auction (auction_bid_step tail, fn_28063).

Widescreen: none.

## Test

src/recomp/fn_1C27D_test.c, 4000 cases. fn_07A6D recording stub. ds:[0x3DE4] is 0 on a quarter
of the cases so the stack check fires. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

reset_click_state, inferred from behavior. fn_1C27D stays as a one-line shim in reset_click_state.c.
