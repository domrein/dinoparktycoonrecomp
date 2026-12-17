# fn_1CA93 (linear 0x1CA93)

Cleaned body of the routine that draws every object of the 10-byte table at `ds:0x585E` into the 640-wide buffer and marks each one dirty. The name `draw_objects_to_wide_buffer` is inferred from behavior. `fn_1CA93` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 37 (survey category A, 2 hits: the two `set_plane_stride` calls), depth 5.

## Behavior

Far, entry `1B5D:14C3`, no arguments. Locals `[bp-4]/[bp-2]`: far pointer to the current picture record.

1. `set_plane_stride(0x280)`.
2. For i = 0 .. `ds:[0x589A]` - 1, skipping i = 4: the object record is `ds:0x585E + i * 10` (+0 picture A, +2 picture B, +4 x, +6 y, +8 selector). The picture is A when the selector is nonzero, else B. `[bp-4]` = far `ds:[0x97F9]` + picture * 0x19. It calls `fn_10224(picture, 2, x, y, 0)` to draw, then `fn_0C33E(x, y, record.w, record.h)` with the word at +0 and the byte at +2 of the picture record (fn_0C33E marks both dirty maps; GLOBALS.md `0x4292`).
3. `set_plane_stride(0x140)`.

The record offset is recomputed with `imul si, 10` before every access, as in the lift. SI, DI, BP and SP are restored.

## Callers checked

- fn_1BA8F (recomp_011.c:1217) calls it directly, then tests its own local `[bp-2]` (not AX).
- fn_1C6F8 (recomp_011.c:2862) tail-calls it (its last instruction), so its caller sees what this function leaves; the test therefore compares everything.
- Dispatch entry 0x1CA93; no `call far 1B5D:14C3` in the image.

## Test

`src/recomp/fn_1CA93_test.c`, 3000 cases. fn_0B099, fn_10224, fn_0C33E and the stack check are recorded stubs (order, SP and arguments compared). The object count is 0..12 so index 4 is reached; selectors and records are random. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- `set_plane_stride(0x280)`: objects are drawn into the 640-wide world buffer.
- `set_plane_stride(0x140)` afterwards: the stride is reset to **320**, not to its previous value. Same pattern as `copy_wide_rect_to_screen` (fn_10176); a wider screen needs this restore to use the configured width.

## Deviations from original

None.

## Name

`draw_objects_to_wide_buffer`, inferred from behavior. What the objects are (index 4 is special) is not traced yet.

## Open questions

- Why is object 4 skipped? Possibly drawn elsewhere (a moving object or the cursor).
