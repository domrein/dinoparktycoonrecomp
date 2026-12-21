# fn_20ADE — draw_report_year_button (inferred)

Linear address 0x20ADE.

## Behavior

Far, entry 202C:081E. One word argument: ss:[bp+6] (year button index).
Frame of 0x16 bytes: text [bp-0x16], hotspot record far pointer
[bp-0xC]/[bp-0xA], bit [bp-0x8], color [bp-0x6], height [bp-0x4],
width [bp-0x2]. SI and DI saved.

Office report year buttons (controls 0xFB..0x100 call it with
control - 0xFB; fn_20BF0 draws the row of buttons):
  select_font(1)
  record = find_object_by_id(index + 0xFB)
  if record != 0:0:
    width = x2 - x1 + 1; height = y2 - y1 + 1 of the record rectangle
    draw_bevel_panel(2, x1, y1, width, height)
    sprintf(text, "Year %d" (ds:0x653A), year ds:[0xCCFC] - index + 1)
    bit = 1 << index; mask = ds:0xBAEC[ds:[0x6254]]
    color = (mask & bit) ? ds:0x633C[index] : 0xF9
    draw_string(text, x1 + width / 2 - text width / 2, y1 + 4, 2, color)
      (halves round toward zero)
    mark_dirty_rect_both(x1, y1, width, height)
    select_font(0)

Name inferred from behavior. fn_20ADE is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_20ADE_test.c, 4000 cases.
One word argument: ss:[bp+6] (year button index, 0..5 mostly, sometimes
any word). fn_031FF, select_font fn_10F17, draw_bevel_panel fn_12D5F,
sprintf fn_05BE8, string_pixel_width fn_10FD9, draw_string fn_1101A and
mark_dirty_rect_both fn_0C33E are recording stubs. find_object_by_id
fn_0BACC is a recording stub that returns 0:0 half the time and
3000:1000 otherwise; the record rectangle there is filled with plausible
coordinates. ds:[0x6254] is 0..7 mostly, year ds:[0xCCFC] small mostly,
and the page masks at ds:0xBAEC are random or have runs of bits set.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

draw_report_year_button, inferred from behavior. fn_20ADE stays as a one-line shim in draw_report_year_button.c.
