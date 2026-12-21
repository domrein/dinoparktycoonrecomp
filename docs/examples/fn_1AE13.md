# fn_1AE13 — set_act_velocity_y (inferred)

Linear address 0x1AE13.

## Behavior

Far (SEG_1A4E:0933), ACT script command 0x12 handler called from fn_1A649.
Argument: int8_t vy at ss:[bp+6].
Writes vy into the current object record ds:0xA8F8[ds:0x580E] at +0x92
(ds:[bx - 0x5676]); step_act_objects adds signed byte +0x92 to y +0x8B.
Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x12.

## Test

`src/recomp/fn_1AE13_test.c`, 4000 cases: randomized object index, vy bytes including 0 and sign edges, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_velocity_y, inferred from behavior. fn_1AE13 stays as a one-line shim in set_act_velocity_y.c.
