# fn_1ADEF — set_act_velocity_x (inferred)

Linear address 0x1ADEF.

## Behavior

Far (SEG_1A4E:090F), ACT script command 0x11 handler called from fn_1A649.
Argument: int8_t vx at ss:[bp+6].
Writes vx into the current object record ds:0xA8F8[ds:0x580E] at +0x91
(ds:[bx - 0x5677]); step_act_objects adds signed byte +0x91 to x +0x89.
Under DINO_DYNAMIC_VGA, wide_wings_act_on_set_vx may first adjust x +0x89
from the old vx, new vx and current x. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x11.

Widescreen: preserves the `#ifdef DINO_DYNAMIC_VGA` `wide_wings_act_on_set_vx` hook.

## Test

`src/recomp/fn_1ADEF_test.c`, 4000 cases: randomized object index, vx bytes including 0 and sign edges, old vx / x values, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_velocity_x, inferred from behavior. fn_1ADEF stays as a one-line shim in set_act_velocity_x.c.
