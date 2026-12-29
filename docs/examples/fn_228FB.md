# fn_228FB — enter_office_screen (inferred)

Linear address 0x228FB.

## Behavior

Far, no arguments, no frame. Stack check.
Screen enter hook installed as ds:[0x97EF] = 202C:263B by the office
screen setup in office_report_handler (fn_22A6D). Also called near from
office_report_handler when control 2 leaves the office screen.

  ds:[0x3C69] = 1; office page ds:[0x6254] = 0xFFFF; ds:[0x685E] = 0
  setup_screen_hotspots() (fn_20A85, near call)
  fn_08F75()
  if ds:[0x6256] != 0:
    office_screen_handler(9) (fn_2220C, near call)
    input mode ds:[0x3C5A] = 0xB; ds:[0x6256] = 0
  else:
    DG_SCROLL ds:[0x3DEE] = 0
  set_item_records_byte(-1, 0) (fn_1A4A6)
  select_font(0)
  returns 0

The name enter_office_screen is inferred from behavior. fn_228FB is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- Office setup in office_report_handler (fn_22A6D) stores 202C:263B in the screen enter slot ds:[0x97EF]; also called near from fn_22A6D when control 2 leaves the office screen. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_228FB_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; ds:[0x6256] zero and nonzero, including changed by callees. The address shim is not called by the test.

## Deviations from original

none

## Name

enter_office_screen, inferred from behavior. fn_228FB stays as a one-line shim in enter_office_screen.c.
