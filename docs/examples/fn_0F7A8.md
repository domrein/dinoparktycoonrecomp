# fn_0F7A8 — fill_bitmap_rect (inferred)

Linear address 0x0F7A8.

## Behavior

Far, entry 0F0B:06F8. Arguments: bitmap far pointer ss:[bp+6]:[bp+8], x, y, width, height, colour. SI and DI saved.

For SI = y while y + height > SI (signed): draw_hline(bitmap, x, x + width - 1, SI, colour).

## Test

src/recomp/fn_0F7A8_test.c, 4000 cases. Height 0, 1, 2..20, negative, up to 199 or up to 39. fn_031FF and fn_0A379 are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

fill_bitmap_rect, inferred from behavior. fn_0F7A8 stays as a one-line shim in fill_bitmap_rect.c.
