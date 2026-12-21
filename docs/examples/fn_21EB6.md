# fn_21EB6 — draw_money_value (inferred)

Linear address 0x21EB6.

## Behavior

Far, entry 202C:1BF6, called with push cs + near call from fn_21F3B.
Arguments:
  ss:[bp+6]:[bp+8]  int32 amount
  ss:[bp+0xA]       x (right edge)
  ss:[bp+0xC]       y (bottom edge)
Frame of 0x18 bytes: text [bp-0x18], height [bp-0x4], width [bp-0x2].
SI (x) and DI (y) saved.

  text = format_money(amount) copied to the local buffer
  width = string_pixel_width(text); height = font_height()
  x -= width; y -= height
  fill_rect_on_page(2, x, y, width, height, 0x9F)
  draw_string(text, x, y, 2, 0xF9)

Name inferred from behavior. fn_21EB6 is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_21EB6_test.c, 4000 cases.
Arguments: ss:[bp+6]:[bp+8] int32 amount (0 every fifth case, else
random), ss:[bp+0xA] x and ss:[bp+0xC] y (screen coordinates mostly,
sometimes any word). fn_031FF, format_money fn_21D62 (near call),
strcpy fn_05E79, string_pixel_width fn_10FD9, font_height fn_10F4A,
fill_rect_on_page fn_0FA1E and draw_string fn_1101A are recording stubs.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

draw_money_value, inferred from behavior. fn_21EB6 stays as a one-line shim in draw_money_value.c.
