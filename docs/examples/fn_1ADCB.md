# fn_1ADCB — set_act_field_ce (inferred)

Linear address 0x1ADCB.

## Behavior

Far (SEG_1A4E:08EB), ACT script command 0x10 handler called from fn_1A649.
Argument: uint8_t value at ss:[bp+6].
Writes value into the current object record ds:0xA8F8[ds:0x580E] at +0xCE
(ds:[bx - 0x563A]). No reader of +0xCE is known yet (reset_object_record
clears it), so the name uses the field offset. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x10.

## Test

`src/recomp/fn_1ADCB_test.c`, 4000 cases: randomized object index, value bytes, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_field_ce, inferred from behavior. fn_1ADCB stays as a one-line shim in set_act_field_ce.c.
