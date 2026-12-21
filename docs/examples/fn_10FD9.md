# fn_10FD9 — string_pixel_width (inferred)

Linear address 0x10FD9.

## Behavior

Far, entry 10AE:04F9. Argument: far pointer to a string at ss:[bp+6]:[bp+8].

Returns in AX the pixel width of the whole string: near fn_10F77(string,
0xFFFF), which sums glyph widths (+1 spacing). Used to centre and size dialog
rows and captions.

## Test

src/recomp/fn_10FD9_test.c, 4000 cases. fn_031FF and fn_10F77 are recording
stubs. The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

string_pixel_width, inferred from behavior. fn_10FD9 stays as a one-line shim in string_pixel_width.c.
