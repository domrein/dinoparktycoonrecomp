# fn_1AD70 — set_act_visible (inferred)

Linear address 0x1AD70.

## Behavior

Far (SEG_1A4E:0890), ACT script command 0x0F handler called from fn_1A649.
Argument: int16_t visible at ss:[bp+6], kept in CX.
Writes CL into the current object record ds:0xA8F8[ds:0x580E] at +0xCF
(ds:[bx - 0x5639]); animate_level_actors skips objects with byte +0xCF == 0.
If the argument word is 0, recomputes the record offset and sets byte +0xD0
(ds:[bx - 0x5638]) to 1. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x0F.

## Test

`src/recomp/fn_1AD70_test.c`, 4000 cases: argument 0, words with zero low byte (e.g. 0x0100, 0xFF00), 0/1, random words; object index; stack-check limit; return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_visible, inferred from behavior. fn_1AD70 stays as a one-line shim in set_act_visible.c.
