# fn_0AB68 — copy_window_rect_nowrap (inferred)

Linear address 0x0AB68.

## Behavior

Far, 091D:1998. Variant of the rectangle copy that copies width/2 words per row and advances SI/DI by stride - width without normalizing; only low 16 bits of y * stride; height 0 runs 65536 rows. No reference to this entry found in the executable.

## Test

`src/recomp/fn_0AB68_test.c`, 4000 cases: source in 0x2000, destination in 0x3000; widths 0..8, heights 0..12 (height 0 cases use width <= 2); unnormalized pointers; both DF values. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`copy_window_rect_nowrap`, inferred from behavior. `fn_0AB68` stays as a one-line shim in `copy_window_rect_nowrap.c`.
