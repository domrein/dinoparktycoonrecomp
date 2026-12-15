# fn_0AE54 (linear 0x0AE54)

Cleaned body of a routine that draws one cell of a 128-pixel-wide sheet (8x8 or 16x16 cells) into a bitmap or, when the bitmap segment is 0, into screen window 0. The name `draw_sheet_cell` is inferred from behavior. `fn_0AE54` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 13 (survey category A: the `0x140` screen stride), depth 1 in the ledger (the lift decodes the next function's entry, fn_0AF6F, as a tail past its `retf`).

## Behavior

Far, entry `091D:1C84`. Arguments: `[bp+6]/[bp+8]` sheet far pointer (128 bytes per row), `[bp+0xA]` cell index, `[bp+0xC]/[bp+0xE]` destination bitmap (first word = stride, pixels 4 bytes in), `[bp+0x10]` x, `[bp+0x12]` y, `[bp+0x14]` mode bits, `[bp+0x16]` colour mask, `[bp+0x18]` size class k.

Size tables (words at `cs:0x1B57`, two entries each, values from the image): index mask (0xF0, 0xF8), shift (6, 8), column mask (0x0F, 0x07), rows (8, 16), width in words (4, 8). So k = 0 is a 16x16 grid of 8x8 cells and k = 1 an 8x16 grid of 16x16 cells. The source is sheet + ((index & mask) << shift) + ((index & column mask) << (k ? 4 : 3)) + 4.

The bitmap's stride goes to `cs:[0x1C]`. If the bitmap segment is 0 the stride becomes 0x140, ES the window-0 segment `cs:[0x2E]` and the offset 0. The destination is offset + 4 + y * stride (a nonzero high word moves ES by 0x1000 once), normalized, plus x.

Mode bit 0 clear: each row is `rep movsw` of the width, or with bit 1 set a byte copy that skips 0s. Bit 0 set (fill): each nonzero pixel writes `0xFF & colour`; a 0 pixel is skipped when bit 1 is set, otherwise writes `AX & colour` with AL 0. Rows advance the source by 0x80 and the destination by the stride, for DL rows. DS, DI, SI, ES and BP are restored.

## Callers checked

- No direct call of fn_0AE54 in the lifted code, no `call far 091D:1C84` in `DINOPARK.EXE`, and no store of 0x1C84 into a driver slot. It is reached only through the dispatch table entry 0x0AE54 so far.
- Because no caller could be enumerated, the test compares everything (playbook section 0).

## Test

`src/recomp/fn_0AE54_test.c`, 3000 cases. Each case writes the image's size tables and uses size class 0 or 1. A quarter of the cases use bitmap segment 0 (the screen path). Mode bits, colour, positions and pixel data are random, and DF is random. Full CPU, full memory image and the retf dispatch are compared.

## Widescreen notes

Kept as is (no widescreen change):
- `mov word cs:[0x1C], 0x140` (recomp_006.c, the segment-0 path): drawing to the screen assumes 320-byte rows, ignoring the plane stride `cs:[0x2C]`. A wider linear screen needs this to follow the configured width.
- ES = `cs:[0x2E]` (window 0 segment) on that path. No 200-row clip.

## Deviations from original

None.

## Name

`draw_sheet_cell`, inferred from behavior (index into a 128-wide sheet of 8x8 / 16x16 cells, with copy, transparent and fill modes; it looks like a font or icon sheet).

## Open questions

- Who calls it? Nothing direct or slot-based was found; a computed far call or a table in another segment may.
- The fill mode's opaque-0 path writes `AX & colour` with AH left from the previous pixel; harmless (only AL is stored), noted for the native pass.
