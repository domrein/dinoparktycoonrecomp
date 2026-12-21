# fn_2CD14 — redraw_current_park_view (inferred)

Linear address 0x2CD14.

## Behavior

Far call, entry 28FF:3D24. No arguments, no saved registers. Called from
`check_dino_escapes`, `disaster_events`, `end_quarter` and
`carnivore_eats_neighbour`.

Refreshes the active screen based on `ds:[0x3C5A]`:
- `0` -> calls `setup_park_screen` (`fn_17777`) then `draw_pens_screen` (`fn_17257`)
- `2` or `7` -> calls `draw_all_land_slots` (`fn_1D591`)
- any other value -> no-op.

## Test

`src/recomp/fn_2CD14_test.c`, 4000 cases: `fn_031FF`, `setup_park_screen`,
`draw_pens_screen` and `draw_all_land_slots` are recording stubs. `ds:[0x3C5A]`
covers `0`, `2`, `7`, other small values and random words. Stack at
`8000:F000`. Full CPU (including flags), full memory image and event logs
compared against a verbatim lifted copy.

## Deviations from original

none

## Name

`redraw_current_park_view`, inferred from behavior and callees. `fn_2CD14`
stays as a one-line shim in `redraw_current_park_view.c`.
