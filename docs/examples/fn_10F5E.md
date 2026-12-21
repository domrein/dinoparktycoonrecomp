# fn_10F5E — m_char_pixel_width (inferred)

Linear address 0x10F5E.

## Behavior

Far, entry 10AE:048E, no arguments.

Returns AX = string_pixel_width(ds:0x42D3), the pixel width of the string "M".

## Test

src/recomp/fn_10F5E_test.c, 4000 cases. fn_031FF and fn_10FD9 stubbed. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

m_char_pixel_width, inferred from behavior. fn_10F5E stays as a one-line shim in m_char_pixel_width.c.
