# fn_1B1C4 — mirror_object_frame_rows (inferred)

Linear address 0x1B1C4.

## Behavior

Far, entry 1A4E:0CE4. No arguments. Frame of 0x14E bytes: a 320-byte row
buffer at [bp-0x14E], then locals: pixel count [bp-0xE] = width * height,
row offset [bp-0xC], frame index [bp-6], width [bp-8] (object +0x9F),
height [bp-0xA] (object +0xA1), and the far pointer to the current object
ds:0xA8F8 + ds:[0x580E] * 0xEA at [bp-4]. SI and DI are saved. Stack check.

For each frame from 0 to the signed byte object[+0x99] (frame count):
for each row, width bytes are copied from the frame bitmap (far pointer at
object[+4 + frame*4]) plus the row offset into the buffer, the buffer is
NUL-terminated, fn_0601A reverses the string in place, and the bytes are
copied back. The row offset advances by width while it is less than
width * height (signed). Each row of every frame is reversed, so the frames
are mirrored left-right (inferred). AX = 0.

## Caller checked

No direct call, jump or stored far pointer to this entry was found in
DINOPARK.EXE. It is in the dispatch table.

## Test

src/recomp/fn_1B1C4_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The fn_0601A stub reverses the NUL-terminated string it is given.
Width is bounded to 0..8, height to 0..2, and the frame count to 0..2 or a
small negative value: a negative width with a negative height can make
width * height positive while the row offset decreases, so the row loop
would not end.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1B1C4 shim, which the test does not call.

## Deviations from original

None.

## Constants

The row buffer is 320 bytes (bp-0x14E to bp-0xE). It is a stack buffer, not
a screen width, and is recorded in todo.md unchanged.

## Name

mirror_object_frame_rows, inferred from behavior. fn_1B1C4 stays as a
one-line shim in mirror_object_frame_rows.c.
