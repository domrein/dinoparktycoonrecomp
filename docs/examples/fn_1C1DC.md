# fn_1C1DC (linear 0x1C1DC)

Cleaned body of the tile callback that redraws one dirty 16x16 park tile: it clears the tile's dirty byte and copies the tile from the 640-wide buffer to the screen when it is inside the 320-wide view. The name `redraw_dirty_tile_world` is inferred from behavior (renamed from `redraw_dirty_tile`, which fn_17D62 took at the same time; that sibling draws at x minus the scroll, this one passes the world x through). `fn_1C1DC` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 21 (survey category B, 3 hits: the 0x140 view check and the 0xC8 bottom trim), depth 2.

## Behavior

Far, entry `1B5D:0C0C`. Arguments: `[bp+6]` map-select byte, `[bp+8]` tile column, `[bp+0xA]` tile row. Locals: `[bp-2]` height, `[bp-4]` width, `[bp-8]/[bp-6]` far pointer to the dirty byte.

The dirty byte is `ds:[0x91DB + select * 0x208 + row * 40 + column]` (the two dirty maps in GLOBALS.md). If it is 0 the function returns AL = 1. Otherwise it clears the byte and computes x = column * 16. If x minus the scroll `ds:[0x3DEE]` is 320 or more (signed) it returns AL = 0; the byte stays cleared and nothing is drawn. Tiles left of the view are not rejected here. Otherwise y = row * 16, width and height are 16, and the height becomes 200 - y when y + 16 > 200. It calls `copy_wide_rect_to_screen(x, y, select, x, y, 16, h)` (fn_10176) and returns AL = 1. AH is whatever the path left; SI, DI, BP and SP are restored.

## Callers checked

- Slot `ds:[0x97DF]` (offset 0x0C0C, segment stored alongside): set by fn_1872E, fn_18824, fn_189BD, fn_18B26, fn_18C96, fn_18D26, fn_19158, fn_19224, fn_1941C, fn_19509, fn_1FCA3, fn_201E8, fn_26398, fn_26544, fn_26C68 and fn_26E05.
- Slot caller: fn_0C1F6 (recomp_007.c), which pushes (select, column, row), calls `call far word ds:[0x97DF]`, `add sp, 6`, then `inc si` and loops. It does not read AL.
- No direct call and no `call far 1B5D:0C0C` in the image. The test compares everything, AL included.

## Test

`src/recomp/fn_1C1DC_test.c`, 3000 cases. fn_10176 and fn_031FF are recorded stubs (call order, SP and the seven pushed words compared). Columns 0..44 and rows 0..15 in 7 of 8 cases, so both the 320 view test and the 200-row trim fire; the scroll word is set in range in a third of the cases. Full CPU, full memory image and event logs are compared.

## Widescreen notes

Kept as is (no widescreen change):
- `cmp ax, 0x140` after `sub ax, ds:[0x3DEE]`: a tile is drawn only if its x is less than scroll + **320**, the viewport width. A wider view needs this to be the configured width.
- `cmp ax, 0xC8` / `mov ax, 0xC8`: tiles are trimmed at row **200**.
- The tile size 16 and the 40-column, 0x208-byte dirty maps (640 / 16 = 40) are world-sized, not screen-sized.

## Deviations from original

None.

## Name

`redraw_dirty_tile_world`, inferred from behavior: it consumes one dirty-map byte and redraws that 16x16 tile through `copy_wide_rect_to_screen`.

## Open questions

- Left-of-view tiles (x < scroll) are not rejected here, only right-of-view ones; the copy routine or the caller must clip them.
