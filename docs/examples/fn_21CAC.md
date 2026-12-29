# fn_21CAC — draw_pen_selection_marker (inferred)

Linear address 0x21CAC.

## Behavior

Far, near-called. One word argument ss:[bp+6]: pen index. Frame of 6 bytes:
shape [bp-0x6], width [bp-0x2], height [bp-0x4]. SI and DI saved. Stack check.
Called from office_screen_handler (fn_2220C) for each pen whose record
+0x10 is set, and twice from office_report_handler (fn_22A6D) when a pen
selection is toggled (controls 0x12C..0x135).

  push_font(ds:[0x9AAB])
  shape = ds:0xB92E[index * 0x14] + 0x4B
  y = 0x2D - byte es:[font+0x75A] + index * 0xC
  width = word es:[font+0x76C]; height = byte es:[font+0x76E]
    (the font pointer DG_FONT ds:[0x97F9] is re-read after push_font)
  fill_rect_on_page(2, 0x24F, y, width, height, 0x9F)  (AL = 2, AH 0)
  draw_shape_clipped(shape, 2, 0x24F, y, 0)
  pop_font()
  mark_dirty_rect_both(0x24F, y, width, height)

0x24F is a world x, kept as in the image.

The name draw_pen_selection_marker is inferred from behavior. fn_21CAC is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- office_screen_handler (fn_2220C) for each selected pen, and office_report_handler (fn_22A6D) twice when a pen selection is toggled; near calls with the pen index. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_21CAC_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; all return forms. No branches otherwise. The address shim is not called by the test.

## Deviations from original

none

## Name

draw_pen_selection_marker, inferred from behavior. fn_21CAC stays as a one-line shim in draw_pen_selection_marker.c.
