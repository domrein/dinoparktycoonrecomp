# fn_0BDD6 (linear 0x0BDD6)

Cleaned body of the routine that draws one park item's picture, either on screen at x minus the scroll or into a map buffer, with an extra overlay picture in mode 0. The name `draw_park_item` is inferred from behavior. `fn_0BDD6` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 41 (survey category A, 1 hit: `set_plane_stride(0x140)`), depth 6.

## Behavior

Far, entry `0B29:0B46`. Arguments: `[bp+6]` map select (byte), `[bp+8]` item id, `[bp+0xA]` x, `[bp+0xC]` y, `[bp+0xE]` mode. Locals: `[bp-2]` item index, `[bp-4]` picture.

1. index = `fn_0BBB0(id)`; picture = `ds:[0x913B + index * 10]`; `fn_0DC3F(ds:[0x9AAB])`. Mode 2 adds 1 to the picture.
2. If `ds:[0x429E]` is nonzero or the map select is 0: `fn_10224(picture, 0, x - ds:[0x3DEE], y, 0)` (screen). Otherwise `fn_0C392(picture, select, x, y, 0)` (the pushed select word has AH 0 from the `xor ax, ax` before it).
3. Mode 0: `set_plane_stride(0x140)`, then picture 0x20 the same way.
4. `fn_0DC76()`.

The `push cs / call near` pairs (fn_0BBB0, fn_0C392) are far calls within segment 0B29, written as `far_call`.

## Callers checked

- fn_0BF31 (recomp_006.c:4120, 4131) and fn_0C029 (recomp_006.c:4204) call it directly, then `add sp, 0xA` and read their own locals or `ds:[0xAF]`, not AX or flags.
- Dispatch entry 0x0BDD6. The test compares everything anyway.

## Test

`src/recomp/fn_0BDD6_test.c`, 3000 cases. All six callees and the stack check are recorded stubs (order, SP and pushed words compared). Modes 0..2 and map selects 0/1 in 4 of 5 cases and `ds:[0x429E]` zeroed in half, so every path runs. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- `mov ax, 0x140` / `set_plane_stride` in mode 0: the overlay is drawn with a hardcoded **320** stride.
- Screen x = world x - `ds:[0x3DEE]` (scroll), with no clip against the view width here.

## Deviations from original

None.

## Name

`draw_park_item`, inferred from behavior (item id -> picture table at ds:0x913B, drawn on screen or into the map; mode 0 adds overlay picture 0x20, perhaps a selection frame).

## Open questions

- What are pictures 0x20 (mode 0 overlay) and the mode-2 "+1" picture?
