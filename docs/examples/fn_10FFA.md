# fn_10FFA — char_pixel_width (inferred)

Linear address 0x10FFA.

## Behavior

Far, entry 10AE:052A. One byte argument: the character.

Returns AX = byte at far ds:[0xA2DA] + 0x12 + (signed char), the width of the character in the current text font.

## Test

src/recomp/fn_10FFA_test.c, 4000 cases. Character random or near 0x7F/0x80 and 0xFF; fn_031FF stubbed. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

char_pixel_width, inferred from behavior. fn_10FFA stays as a one-line shim in char_pixel_width.c.
