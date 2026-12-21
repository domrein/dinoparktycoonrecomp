# fn_1AA17 — set_act_custom_anim (inferred)

Linear address 0x1AA17.

## Behavior

Far, entry 1A4E:0537. Two word arguments: ss:[bp+6] (uint8_t animation mode)
and ss:[bp+8] (int16_t sequence count). Zeroes the current ACT object's 32-byte
animation sequence at +0xAD (ds:0xA9A5 + cur*0xEA) via fn_05000 (_fmemset),
copies count bytes from the staging buffer ds:0xB882 (ds:[si - 0x477E]) into
+0xAD, stores mode at +0xAB, sets sequence position +0xAC to 0xFF, and sets the
32-bit animation timer at +0xA7/+0xA9 to global timer (ds:0x258/0x25A) - 1.
Returns AX = 0.

Widescreen: none.

## Test

src/recomp/fn_1AA17_test.c, 4000 cases. fn_031FF and fn_05000 are recording
stubs; count covers negative, zero, small, and up-to-32 values, and
ds:0x258/0x25A exercises 32-bit borrow on decrement. The stack is at 8000:F000.
Full CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_custom_anim, inferred from behavior. fn_1AA17 stays as a one-line shim in set_act_custom_anim.c.
