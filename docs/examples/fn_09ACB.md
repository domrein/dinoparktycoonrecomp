# fn_09ACB (linear 0x09ACB)

Cleaned body of 091D:03FB, a run-length sprite drawer for Mode X windows with row skip, left/right column clipping, mirroring and a bottom clip at row 0xC7. Each visible run goes to the near span drawer fn_09DC7. The name draw_rle_sprite_mode_x is inferred from behavior. fn_09ACB stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 15: survey category AB (hardcoded bottom clip 0xC7, stride cs:[0x2C] row step). Depth 1; callee fn_09DC7 (near span drawer).

## Behavior

Far. Arguments from [bp+6]: sprite far pointer, window index [bp+0xA] (segment table cs:[0x2E]), x [bp+0xC], y [bp+0xE], clip left [bp+0x10] and clip right [bp+0x12] in sprite columns, rows to skip [bp+0x14], height [bp+0x16], mirror flag [bp+0x18], and [bp+0x1A] (stored at cs:[0x16] for fn_09DC7).

- Sprite header: +0 width, +9 far pointer to the run stream, +0xD far pointer to the pixels. The second lds wins, so the run stream is read in the pixel segment (as in the lift).
- Run byte: 0 ends; bit 7 starts a new row (cs:[0xA] += stride, column 0, row + 1); bit 6 set draws (low 6 bits) pixels, clear skips that many columns.
- Last row = min(y + height, 0xC7), signed. A draw run on a row past it ends the sprite.
- Right clip: pixels past cs:[0x1C] are dropped (cs:[0x20]); left clip: pixels before cs:[0x24] are skipped in the source (cs:[0x22]). Screen x = x base + left clip + column (or x base - left clip - column when mirrored; x base is x + width - 1 then).
- The GC mode register gets write mode and read mode cleared (in 0x3CF, and 0xF4, out).
- The window segment is pushed early and popped after the skip loop. A zero byte inside the skip loop exits with it still on the stack, so the epilogue pops shift by one word; kept as in the lift.
- Exit: cld, then retf.

## Callers checked

- `grep -n "fn_09ACB" src/recomp/gen/*.c`: no direct caller; only the dispatch entry 0x09ACB. It is reached through the graphics driver table, which cannot be enumerated, so the test compares everything except AF (see Test).

## Test

src/recomp/fn_09ACB_test.c, 3000 cases on src/recomp/test/harness.h with a recording fn_09DC7 stub (CX, BX, SI, DS, SP per span; scripted AX, BX, CX, DI back). Compared: every CPU field except AF, the whole memory image, the port log and the span log. AF is masked in both runs: the exit flags come from OR AL,AL or CMP, and AF is architecturally undefined after OR, so no caller can read it. Cases build a header at 6000:0000 and a 1 KB run stream with rare zero bytes, small skip counts, heights and clip columns, both mirror values, and some random y.

## Deviations from original

None.

## Name

draw_rle_sprite_mode_x, inferred: the run format, the per-run span call and the row step by the Mode X stride. The parallel slices named fn_0A648 draw_rle_sprite and fn_0A905 draw_rle_sprite_unclipped; this is the Mode X window variant.

Widescreen: 0xC7 is a hardcoded last screen row (SCREEN_LAST_ROW in the cleaned file); the row step is the global plane stride cs:[0x2C]. Unchanged.

## Open questions

- The skip loop exits on a zero byte with the window segment still pushed, which shifts the epilogue pops by one word. Kept as is; probably never hit by real sprite data.
