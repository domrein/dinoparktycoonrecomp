# fn_1AEC5 — set_act_object_id (inferred)

Linear address 0x1AEC5.

## Behavior

Far (SEG_1A4E:09E5), ACT script command handler called from fn_1A649
(command 0x47). One word argument: ss:[bp+6] (int16_t id).
Writes id into the current ACT object record ds:0xA8F8[ds:0x580E] at
+0x9B (ds:[bx - 0x566D]), the record id word. Does not set AX.

Widescreen: none.

## Test

src/recomp/fn_1AEC5_test.c, 4000 cases. fn_031FF is a recording stub; ds:[0x3DE4] triggers the stack check on a
quarter of cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_object_id, inferred from behavior. fn_1AEC5 stays as a one-line shim in set_act_object_id.c.
