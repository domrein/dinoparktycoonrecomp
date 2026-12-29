# fn_0ABE8 — init_linear_window (inferred)

Linear address 0x0ABE8.

## Behavior

Far, 091D:1A18. Initializes a linear window: writes width at [0], height at [2], clears height rows of width bytes from +4, normalizing after each row. Slot ds:[0xA2AE]; called by init_graphics_driver (320x200, 640x200), init_text_system, load_font and run_mall_scene.

## Test

`src/recomp/fn_0ABE8_test.c`, 4000 cases: window in 0x2000; widths 0..699 and 0xFFF0..0xFFFF; heights 0..24; unnormalized pointers; both DF values. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`init_linear_window`, inferred from behavior. `fn_0ABE8` stays as a one-line shim in `init_linear_window.c`.
