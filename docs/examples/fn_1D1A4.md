# fn_1D1A4 — draw_land_slot_border (inferred)

Linear address 0x1D1A4.

## Behavior

Far, entry 1B5D:1BD4 (the lift sets cs = SEG_1B5D). Called by
draw_land_slot (fn_1D253, push cs / near call) as
fn_1D1A4(SI, DI, w, h, saved+0xA) when saved+0xA > -1.

Arguments: x [bp+6], y [bp+8], w [bp+0xA], h [bp+0xC], shape index
[bp+0xE]. Locals: right [bp-2] = x + w - 4, bottom [bp-4] = y + h - 4,
shape [bp-6] = ds:0x5C40[index]. SI and DI are saved. Stack check.

For SI = x; SI <= right; SI += 4: draw_shape_clipped(shape, 2, SI, y, 0)
and draw_shape_clipped(shape, 2, SI, bottom, 0). For DI = y; DI <= bottom;
DI += 4: draw_shape_clipped(shape, 2, x, DI, 0) and
draw_shape_clipped(shape, 2, right, DI, 0). This draws a dotted border of
4-pixel-spaced shapes around the slot (inferred).

## Caller checked

draw_land_slot, near call at linear 0x1D3F5.

## Test

src/recomp/fn_1D1A4_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. Width and height are bounded, with some zero, small and negative
values so both loops run zero, one and several times. fn_10224 is a
recording stub.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1D1A4 shim, which the test does not call.

## Deviations from original

None.

## Name

draw_land_slot_border, inferred from behavior. fn_1D1A4 stays as a one-line
shim in draw_land_slot_border.c.
