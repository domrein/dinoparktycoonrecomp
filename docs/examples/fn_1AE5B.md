# fn_1AE5B — set_act_target_y (inferred)

Linear address 0x1AE5B.

## Behavior

Far (SEG_1A4E:097B), ACT script command handler called from fn_1A649
(command 0x44). One word argument: ss:[bp+6] (int16_t target_y).
Writes target_y into the current ACT object record ds:0xA8F8[ds:0x580E]
at +0x97 (ds:[bx - 0x5671]). Returns AX = 1.

Widescreen: none.

## Test

src/recomp/fn_1AE5B_test.c, 4000 cases. fn_031FF is a recording stub; ds:[0x3DE4] triggers the stack check on a
quarter of cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_target_y, inferred from behavior. fn_1AE5B stays as a one-line shim in set_act_target_y.c.
