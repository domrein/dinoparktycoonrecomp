# fn_0C5AC — unmark_state_changed (inferred)

Linear address 0x0C5AC.

## Behavior

Far, entry 0B29:131C. No arguments, no frame. Stack check.

The inverse of mark_state_changed (fn_0C596): decrements the change
count ds:[0x3D17] unless it is 0; when the count is then 0, clears the
state-changed flag ds:[0x3C60]. park_tick_and_click calls it in a loop
while fn_0C5D0 (which returns ds:[0x3C60]) is nonzero. Both words are
saved in save files.

Widescreen: none.

## Test

src/recomp/fn_0C5AC_test.c, 4000 cases. No callees besides the stack check. ds:[0x3D17] is 0, 1, 2 or random. ds:[0x3DE4] is 0 on a quarter
of the cases so the stack check fires. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

unmark_state_changed, inferred from behavior. fn_0C5AC stays as a one-line shim in unmark_state_changed.c.
