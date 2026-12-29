# fn_0AA8F — copy_linear_window_rect (inferred)

Linear address 0x0AA8F.

## Behavior

Far, 091D:18BF. Copies a width x height rectangle between two linear windows (source x/y, destination x/y), odd widths copying one byte before the words, pointers advanced by their strides and normalized each row. Source segment raised by 0x1000 when src_y * stride exceeds 64K. Slot ds:[0xA2B2] of the linear driver; also called by copy_wide_rect_to_screen.

## Test

`src/recomp/fn_0AA8F_test.c`, 4000 cases: source in 0x2000, destination in 0x3000; widths 0..40, heights 0..12, strides 1..80 and large strides forcing the source 64K fixup and destination overflow; unnormalized pointers; both DF values. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`copy_linear_window_rect`, inferred from behavior. `fn_0AA8F` stays as a one-line shim in `copy_linear_window_rect.c`.
