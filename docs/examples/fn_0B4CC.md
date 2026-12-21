# fn_0B4CC — ctrl_key_down (inferred)

Linear address 0x0B4CC.

## Behavior

Far, entry 0B29:023C. No arguments, no frame. Stack check.

AX = fn_02353(2) & 4. fn_02353(2) is INT 16h AH=02h, the keyboard shift
flags, whose bit 2 (0x4) is Ctrl: AX = 4 when Ctrl is held, else 0.
Called from park_tick_and_click.

Widescreen: none.

## Test

src/recomp/fn_0B4CC_test.c, 4000 cases. fn_02353 recording stub returning scripted AX. ds:[0x3DE4] is 0 on a quarter
of the cases so the stack check fires. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

ctrl_key_down, inferred from behavior. fn_0B4CC stays as a one-line shim in ctrl_key_down.c.
