# fn_1AE37 — set_act_target_x (inferred)

Linear address 0x1AE37.

## Behavior

Far (SEG_1A4E:0957), ACT script command handler called from fn_1A649
(command 0x43). One word argument: ss:[bp+6] (int16_t target_x).
Writes target_x into the current ACT object record ds:0xA8F8[ds:0x580E]
at +0x95 (ds:[bx - 0x5673]), the target X used by step_act_objects.
Returns AX = 1.

Widescreen: under DINO_DYNAMIC_VGA the value passes through
wide_wings_act_target_x(object condition byte +0x94, target_x); the hook is
preserved unchanged.

## Test

src/recomp/fn_1AE37_test.c, 4000 cases. fn_031FF is a recording stub; target_x covers edge values (-70..360) and
random values, ds:[0x3DE4] triggers the stack check on a quarter of cases.
Under DINO_DYNAMIC_VGA, wide_wings_act_target_x is a deterministic test stub. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_target_x, inferred from behavior. fn_1AE37 stays as a one-line shim in set_act_target_x.c.
