# fn_21A8F — draw_quarterly_admission_columns (inferred)

Linear address 0x21A8F.

## Behavior

Far, no arguments. Frame of 0x2A bytes. SI and DI saved. Stack check.
Called near from office_screen_handler (fn_2220C) for pages 4 and 5
(page 3 skips it) and from office_report_handler (fn_22A6D) when the
office page ds:[0x6254] < 7.

  mask = ds:0xBAEC[ds:[0x6254]] (word table, index * 2)
  si = index of the lowest set bit of mask, scanning bits 0..4; 5 if none
  page 4: ptr A = ds:0xCA13 + si*0x18, ptr B = ds:0xC99B + si*0x18, flag 0
  else:   ptr A = ds:0xC99B + si*0x18, ptr B = ds:0xCA13 + si*0x18, flag 1
  ptr C = ds:0xCA8B + si*0x18; saved index [bp-0x2A] = si
  x = 0x188, y = 0x2D, h = 9; select_font(0); di = 0
  for column = 0; column < 4; column++:
    value = 0; total = 0
    for k = 0; k < 3; k++:
      if saved index == 0 and di > ds:[0xCCFE] (signed): stop
      value = *ptr A
      total = fn_2BA4A(flag, value, *ptr B, *ptr C)
      ptr A, ptr B, ptr C += 2; di++; 
    width = 0x20
    mark_dirty_rect_both(x, width, y, 0x14)
    fill_rect_on_page(2, x, width, y, h, 0x9F)   (AL = 2, AH as left)
    sprintf(buf, "%d", value); draw centered in the box, color 0xF9, mode 2
    width = 0x2C
    fill_rect_on_page(2, x, width, y, h, 0x9F)
    sprintf(buf, "%d", total); draw centered; x += 0x30
  Centering: x + y/2 - width/2, halves by cwd/sub/sar (toward zero).

The name draw_quarterly_admission_columns is inferred from behavior.
fn_21A8F is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- office_screen_handler (fn_2220C) for pages 4 and 5, and office_report_handler (fn_22A6D) when the office page is below 7; both near calls. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_21A8F_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; bit scan ends on a set bit and at 5; page 4 and other pages; inner scan stops at 3 and on the month limit; column loop 4 times. The address shim is not called by the test.

## Deviations from original

none

## Name

draw_quarterly_admission_columns, inferred from behavior. fn_21A8F stays as a one-line shim in draw_quarterly_admission_columns.c.
