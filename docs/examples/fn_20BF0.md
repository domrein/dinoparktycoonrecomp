# fn_20BF0 — draw_report_year_buttons (inferred)

Linear address 0x20BF0.

## Behavior

Far, no arguments. Frame of 6 bytes: x [bp-0x2] = 0x24A, width [bp-0x4] = 0x21,
button height [bp-0x6] = font_height() + 8. SI and DI saved. Stack check.
Called near from office_screen_handler (fn_2220C) for office pages 4 and 5,
after fn_20E95(page).

  first index si = 1 when month ds:[0xCCFE] == 0 and ds:[0x6FCB] == 0, else 0
  y = di = 0x2D
  while si <= min(ds:[0xCCFC], 4) (signed; the year count, at most 4):
    add_hotspot(0x24A, y, 0x24A + 0x21, y + height, si + 0xFB,
                ds:0x6542 "Show history", caller ds)
    draw_report_year_button(si) (fn_20ADE, near call)
    y += height + 1; si++

The name draw_report_year_buttons is inferred from behavior. fn_20BF0 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- office_screen_handler (fn_2220C) calls it near for office pages 4 and 5. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_20BF0_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; month/fees combinations for the first index 0 and 1; year count below, equal and above 4, negative; loop runs 0 to 5 times. The address shim is not called by the test.

## Deviations from original

none

## Name

draw_report_year_buttons, inferred from behavior. fn_20BF0 stays as a one-line shim in draw_report_year_buttons.c.
