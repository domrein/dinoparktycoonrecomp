# fn_1AD4C — set_act_move_delay (inferred)

Linear address 0x1AD4C.

## Behavior

Far (SEG_1A4E:086C), ACT script command 0x15 handler called from fn_1A649.
Argument: uint8_t delay at ss:[bp+6].
Writes delay into the current object record ds:0xA8F8[ds:0x580E] at +0xD5
(ds:[bx - 0x5633]); step_act_objects sets the next move tick +0xD6 to
byte +0xD5 * 2 + timer. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x15.

## Test

`src/recomp/fn_1AD4C_test.c`, 4000 cases: randomized object index, delay bytes, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_move_delay, inferred from behavior. fn_1AD4C stays as a one-line shim in set_act_move_delay.c.
