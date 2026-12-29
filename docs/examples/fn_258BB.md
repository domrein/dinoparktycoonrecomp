# fn_258BB — draw_centered_money_box (inferred)

Linear address 0x258BB.

## Behavior

Far, entry 234B:240B. Six word arguments: value lo/hi ss:[bp+6]/[bp+8],
x1 [bp+0xA], y1 [bp+0xC], x2 [bp+0xE], y2 [bp+0x10]. Frame of 0x1A
bytes: text buffer [bp-0x1A], text y [bp-6], text x [bp-4], height
[bp-2]. SI (x1) and DI saved.

Called from draw_bank_figures for each money figure.

  text = format_money(value) copied to the stack buffer
  text x = (x1 + x2) / 2 - string_pixel_width / 2 (halves toward zero)
  text y = y2 - font_height - 1
  w = x2 - x1 + 1; h = y2 - y1 + 1
  fill_rect_on_page(2, x1, y1, w, h, 0xF7)
  draw_string(text, text x, text y, 2, 0x30)
  mark_dirty_rect_both(x1, y1, w, h)
  (the colour / style byte pushes keep AH)

Name inferred from behavior. fn_258BB is a one-line shim.

src/recomp/fn_258BB_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. See todo.md for any recorded constants.

## Callers checked

- draw_bank_figures calls it five times with push cs / near call. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_258BB_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov line counts): Stack check both ways; single path; negative and positive halves exercised. The address shim is not called by the test.

## Deviations from original

none

## Name

draw_centered_money_box, inferred from behavior. fn_258BB stays as a one-line shim in draw_centered_money_box.c.
