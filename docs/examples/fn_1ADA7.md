# fn_1ADA7 — set_act_mirror (inferred)

Linear address 0x1ADA7.

## Behavior

Far (SEG_1A4E:08C7), ACT script command 0x1F handler called from fn_1A649.
Argument: uint16_t mirror at ss:[bp+6].
Writes mirror into the current object record ds:0xA8F8[ds:0x580E] at +0xA3
(ds:[bx - 0x5665]); animate_level_actors passes word +0xA3 to
draw_shape_and_mark_dirty (fn_0C392) as its mirror flag. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x1F.

## Test

`src/recomp/fn_1ADA7_test.c`, 4000 cases: randomized object index, mirror words, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_mirror, inferred from behavior. fn_1ADA7 stays as a one-line shim in set_act_mirror.c.
