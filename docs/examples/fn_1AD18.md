# fn_1AD18 — set_act_frame_count (inferred)

Linear address 0x1AD18.

## Behavior

Far (SEG_1A4E:0838), ACT script command 0x19 handler called from fn_1A649.
Argument: uint8_t count at ss:[bp+6]. 4 bytes of locals: far pointer to the
current object at [bp-4] (ds:0xA8F8 + ds:[0x580E] * 0xEA).
Writes count to byte +0x99 of that object (frame count used by the animation
step and set_act_anim_mode). Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x19.

## Test

`src/recomp/fn_1AD18_test.c`, 4000 cases: randomized object index, count bytes, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_frame_count, inferred from behavior. fn_1AD18 stays as a one-line shim in set_act_frame_count.c.
