# fn_1AC18 — set_act_frame (inferred)

Linear address 0x1AC18.

## Behavior

Far (SEG_1A4E:0738), ACT script command 0x0E handler called from fn_1A649.
Argument: uint8_t frame at ss:[bp+6]. 4 bytes of locals: far pointer to the
current object at [bp-4].
Through that pointer (ds:0xA8F8 + ds:[0x580E] * 0xEA): byte +0xAB (animation
mode) = 0, byte +0xAC (sequence position) = 0, byte +0x9A (current frame) =
frame. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x0E.

## Test

`src/recomp/fn_1AC18_test.c`, 4000 cases: randomized object index, frame bytes (all 256 values covered), stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_frame, inferred from behavior. fn_1AC18 stays as a one-line shim in set_act_frame.c.
