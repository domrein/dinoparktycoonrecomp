# fn_1FB8B — draw_food_stock_counts (inferred)

Linear address 0x1FB8B.

## Behavior

Far (retf), entry 1D0A:2AEB. No arguments. Frame of 0x16 bytes. SI and
DI saved. Stack check. Called near from food_shop_handler (fn_1F773,
three sites), start_view3 (fn_1F360) and refresh_selection_panel
(fn_1F47F).

width = string_pixel_width("000") + 4; height = font_height(). If the
food page ds:[0x5EE1] is 0..2 (signed): colour = ds:0x5ED7[page];
select_font(0); for i = 0..2: cell ds:0x5ECB + i*4; sprintf the saved
stock ds:0xB9E4[page*3+i]; fill the cell with the colour; draw the text
right aligned; mark_dirty_rect_both.

## Callers checked

Near calls at linear 0x1F5F4, 0x1FA3F, 0x1FB36 and 0x1FB76.

## Test

src/recomp/fn_1FB8B_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The food page cycles through 0xFFFF, 0, 1, 2, 3 and other values. Uncovered: the fn_1FB8B shim only.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1FB8B shim, which the test does not call.

## Deviations from original

None.

## Name

draw_food_stock_counts, inferred from behavior. fn_1FB8B stays as a one-line shim in draw_food_stock_counts.c.
