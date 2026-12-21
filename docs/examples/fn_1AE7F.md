# fn_1AE7F — set_act_wait_condition (inferred)

Linear address 0x1AE7F.

## Behavior

Far (SEG_1A4E:099F), ACT script command handler called from fn_1A649 for
the blocking/action opcodes accepted by is_script_action_cmd.
Arguments: uint8_t cond at ss:[bp+6], int16_t target_x at ss:[bp+8],
int16_t target_y at ss:[bp+0xA]. Stores cond at +0x94 (ds:[bx - 0x5674]),
target_x at +0x95 (ds:[bx - 0x5673]) and target_y at +0x97
(ds:[bx - 0x5671]) of the current object record ds:0xA8F8[ds:0x580E];
the index is recomputed before each store. Returns AX = 1.

Widescreen: under DINO_DYNAMIC_VGA target_x passes through
wide_wings_act_target_x(stored cond, target_x); the hook is preserved.

## Test

src/recomp/fn_1AE7F_test.c, 4000 cases. fn_031FF is a recording stub; cond covers the action opcodes and random
bytes, target_x covers edge values and random values. Under
DINO_DYNAMIC_VGA, wide_wings_act_target_x is a deterministic test stub. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_wait_condition, inferred from behavior. fn_1AE7F stays as a one-line shim in set_act_wait_condition.c.
