# fn_1AB88 — set_act_object_x (inferred)

Linear address 0x1AB88.

## Behavior

Far, entry 1A4E:06A8. One word argument: ss:[bp+6] (int16_t X coordinate).
Writes X (transformed through wide_wings_act_set_x under DINO_DYNAMIC_VGA) into
the current ACT object record ds:0xA8F8[ds:0x580E] at +0x89 (ds:[bx - 0x567F]).
Returns AX = 1.

Widescreen: preserves `#ifdef DINO_DYNAMIC_VGA` `wide_wings_act_set_x` hook.

## Test

src/recomp/fn_1AB88_test.c, 4000 cases. fn_031FF is a recording stub; under
DINO_DYNAMIC_VGA, wide_wings_act_set_x is stubbed deterministically so both
static and dynamic VGA builds verify identical behavior across edge X values
(-70, -40, -18, 0, 160, 320, 360) and random words. The stack is at 8000:F000.
Full CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_object_x, inferred from behavior. fn_1AB88 stays as a one-line shim in set_act_object_x.c.
