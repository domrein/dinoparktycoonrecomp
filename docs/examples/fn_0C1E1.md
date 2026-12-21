# fn_0C1E1 — invalidate_window_scrolls (inferred)

Linear address 0x0C1E1.

## Behavior

Far, entry 0B29:0F51. No arguments, no frame. Stack check.

Sets both words of ds:[0x3D13] (the scroll each Mode X window was last
drawn at, see refresh_back_window) to 0xFFFF, so the next refresh sees a
difference from DG_SCROLL and redraws the whole window. The port does the
same when the window size changes (runtime16.c). Called when entering
screens such as the land, office, dinomart and pens screens.

Widescreen: none.

## Test

src/recomp/fn_0C1E1_test.c, 4000 cases. No callees besides the stack check. ds:[0x3DE4] is 0 on a quarter
of the cases so the stack check fires. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

invalidate_window_scrolls, inferred from behavior. fn_0C1E1 stays as a one-line shim in invalidate_window_scrolls.c.
