# Global and struct field mappings

The running map of what fixed memory locations mean. Each entry says how sure
we are. A name goes into `src/recomp/dgroup.h` only when it is **traced**: at
least one read and one write found, or a caller that proves the use
(DECOMP_STRATEGY.md principle 3). Everything else stays here as
**likely** or **uncertain** until it is traced. Lifted code keeps the
number; new code uses the `DG_*` name once one exists.

Confidence:
- **traced**: reads and writes (or a proving caller) found and cited. In `dgroup.h`.
- **likely**: strong evidence from the asm, not fully traced. Not in `dgroup.h` yet.
- **uncertain**: one observation, or a guess from context. Do not build on it without checking.

Names: a name inferred from behavior is allowed and is marked "inferred"
in this file (and in the source comment and docs page); a name traced from
symbols or callers needs no mark (playbook section 9, decision 1).

How to add an entry: give the location, the proposed name, the type/width,
the evidence as `file:line` of a read and a write (or the caller), the
confidence, and who added it. When an entry moves to **traced**, add the
`DG_*` define in the same commit (playbook 3, step 10).

## DGROUP (DS = 0x3020 in the graphics library prologue; the game's data segment)

| Offset | Name | Width | Meaning | Evidence | Confidence |
|---|---|---|---|---|---|
| 0x3DEA | `DG_MUSIC` | byte | music on/off toggled by the Escape dialog | dgroup.h | traced |
| 0x3DEB | `DG_SFX` | byte | sound effects on/off | dgroup.h | traced |
| 0x3DEC | `DG_SFX_HW` | byte | set while sound starts; toggle is a no-op while 0 | dgroup.h | traced |
| 0x3DED | `DG_MUSIC_HW` | byte | as above, music | dgroup.h | traced |
| 0x3DFE | `DG_ANIM` | byte | Animation checkbox | dgroup.h | traced |
| 0x3DFF | `DG_MUSIC_VOL` | byte | music volume 0..0xB | dgroup.h | traced |
| 0x9AB3 | `DG_SCAN` | word | key park_frame reads for Escape (1) and slash (0x35) | dgroup.h | traced |
| 0x3DE4 | `DG_STACK_LIM` | word | stack limit compared with SP in every prologue | dgroup.h | traced |
| 0xA2D6 | `DG_DIALOG` | far ptr | dialog run_dialog is showing | dgroup.h | traced |
| 0x42A8 | `DG_CTRLS` | far ptr table | control handlers by control type | dgroup.h | traced |
| 0x3DEE | `DG_SCROLL` | word. fn_0C4EE (draw_centred_image3) passes DG_SCROLL + centred x to fn_0C33E as the dirty-rect x. | park horizontal scroll in pixels, 0..0x140. A checkbox hit rect adds it to x | dgroup.h; set/clamped in fn_17C46, fn_271F1, fn_2745B and ~12 more (docs/widescreen-survey.md) | traced |
| 0x3C58 | (scroll target / mirror) | word | written together with 0x3DEE at every "set scroll = 0x140" site. fn_27075 copies DG_SCROLL onto it on every path, and writes 0x140 to both when ds:[0xBB3E] is 0xFFFF. fn_17C46 adds ds:0x97DD to it and clamps it to 0x140 (recomp_009.c:8504-8506) | survey; fn_27075 | likely |
| 0x97DD | (scroll step) | word | set to 0x10 in fn_17C46 (recomp_009.c:8440) and added to 0x3C58 | survey | uncertain |
| 0xBB3E | ? | word | 0xFFFF makes fn_27075 set DG_SCROLL and ds:0x3C58 to 0x140. Any other value leaves DG_SCROLL as it was. fn_2710D writes, increments, and decrements the word and compares it with 0 and 0x13 | fn_27075; fn_2710D | uncertain |
| 0xA8B8 | ? | word | fn_27075 sets it to 1 on every path, after copying the scroll into ds:0x3C58. Other screen paths store 1 here as well, and fn_1BDA2 compares it with 0 | fn_27075 | uncertain |
| 0x97F9 | `DG_FONT` | far ptr | current font (fn_0DBF1). Title code reads `es:[bx]` of it as a width | dgroup.h | traced |
| 0x9AAB | `DG_FONT_ID` | word | font id checkbox passes to fn_0DC3F | dgroup.h | traced |
| 0x42A4 | `DG_PAINTING` | word | 1 while run_dialog walks its controls | dgroup.h | traced |
| 0x429E | `DG_IN_DIALOG` | word | 1 while inside a dialog | dgroup.h | traced |
| 0x42A6 | `DG_RESULT` | word | control id run_dialog returns | dgroup.h | traced |
| 0x7BBA / 0x7BBC | (mouse x / y) | word, word | cursor position in screen pixels. fn_071BA stores its args here; fn_17C46 compares 0x7BBA with 0xA0 (left/right half); park_frame compares scroll+0x140 with it. The mouse driver range is 0..639 in doubled units (fn_07488), so the stored x is halved | survey | likely |
| 0x7BC6, 0x7BC8, 0x7BCA, 0x7BCC | (cursor rectangle) | 4 words | written only by fn_0765B. bp+8 top -> 0x7BC6, bp+6 left -> 0x7BC8, bp+0xC bottom -> 0x7BCA, bp+0xA right -> 0x7BCC. Callers pass 0,0,0x140,0xC8, and fn_2220C passes right 0x145. fn_07793 clamps mouse x (0x7BBA) to the 0x7BC8/0x7BCC pair and mouse y (0x7BBC) to the 0x7BC6/0x7BCA pair | fn_0765B; fn_07793 | traced |
| 0x7BC3 | `DG_CURSOR_H` | byte | cursor height. fn_071EF stores a font byte here (`mov byte ds:[0x7BC3], al`). fn_06A12 zero-extends it, adds the saved y, and if that signed sum is greater than 200 replaces the height with `0xC8 - y` | fn_071EF write, fn_06A12 read | traced |
| 0x144 | `DG_KEY_TAIL` | word | scancode-ring producer index. clear_key_ring stores 0. The INT 9 producer writes the scancode at ds:[index+0x148] and advances this word unless the next index would equal DG_KEY_HEAD. Equal indices mean empty | clear_key_ring.c:45 write; fn_07BA2 compare recomp_005.c:388; fn_07AC8 zero recomp_005.c:250 | traced |
| 0x146 | `DG_KEY_HEAD` | word | scancode-ring consumer index. clear_key_ring stores 0. fn_07BA2 returns AX 0 when this word equals DG_KEY_TAIL; otherwise it reads ds:[bx+0x148] and advances this word, masked with 0xF | clear_key_ring.c:46 write; fn_07BA2 read recomp_005.c:387 | traced |
| 0x148 | (scancode buffer) | 16 bytes | ring slots filled by the INT 9 producer and drained by fn_07BA2. clear_key_ring does not read or write them | fn_07BA2 recomp_005.c:395; runtime16.c key_inject | likely |
| 0x158 | (held scancode bytes) | bytes | one byte per scancode, set while the key is down. clear_key_ring does not read or write them. fn_07C11 reads ds:[bx+0x158] | fn_07C11 recomp_005.c:445; runtime16.c key_inject | likely |
| 0xA9, 0xAB, 0xAD | `DG_CURSOR_X`, `DG_CURSOR_Y`, `DG_CURSOR_W` | words | saved cursor left, top, and width. fn_06939 stores them after drawing and then sets 0xAF to 1. fn_06A12 and fn_06B67 (restore_cursor_flip) pass them to the restore blit; fn_06B67 refills them from 0xB1/0xB3/0xB5 | fn_06939 write, fn_06A12 read | traced |
| 0xAF | `DG_CURSOR_SAVED` | word | nonzero when a cursor background is waiting. fn_06939 sets 1. fn_06A12 does nothing when it is 0; otherwise it stores 0 and blits. The 200 clip (`cmp ax, 0xC8`) stays as it is | fn_06939 write, fn_06A12 read and clear | traced |
| 0xA27E | (video-mode flag) | word. fn_0FA1E (fill_rect_on_page, inferred) picks its Mode X path (driver hlines) when nonzero and the linear fn_0F7A8 path when zero | written 1 and 0 by fn_0F033 / fn_0F0C5 (recomp_007.c:6167, 6267, 6500, 6600); tested at ~33 sites. When nonzero, fn_0B099 shifts the stride right by 2 (Mode X) and the cursor routines use slots 0xA2C2/0xA2C6. fn_0FD31 tests it: nonzero stores 0 at 0x4292 and calls slot 0xA296 for windows 0, 1, and 2 with rows 0 and 0xC7; zero calls that slot once for window 0 with the same rows, then calls slot 0xA292 | survey; clear_fullscreen.c | likely |
| 0xA240 / 0xA242 | (offscreen buffer far ptr) | far ptr | fn_0EC68 adds 0xFA00 (64000) + 4 to it; fn_0F033 pushes it as a far pointer argument and then stores a new dx:ax into it | survey; recomp_007.c fn_0F033 | uncertain |
| 0xA244..0xA2C8 | (graphics driver table) | far ptrs | far pointers, most installed by fn_0F033 (the §mov word ds:[0xA2xx]§ run before recomp_007.c:6167); 0xA244..0xA250 and 0xA260 are set elsewhere. The 0-mode branch overwrites some slots (e.g. 0xA2C6 -> 0F0B:0009), called with `call far word ds:[slot]` (`dispatch_far`). Slot map below | survey | likely |
| 0xA0BF / 0xA0C1, 0xA0C3 / 0xA0C5 | (buffers) | far ptrs | passed to slot 0xA2AE with 640x200 (0xA0BF) and 320x200 (0xA0C3) by fn_0F033/fn_0F0C5. On the zero-mode path fn_0FD31 pushes 0xA0C3/0xA0C5, then 0 and 0xC7, through slot 0xA292, and pushes 0xA0BF/0xA0C1 the same way when those two words are not both 0 | survey; clear_fullscreen.c | uncertain |
| 0xA288 | (right clip bound?) | word | fn_10224 writes 0x13F right after setting the stride to 0x140 (recomp_008.c:1823) | survey | uncertain |
| 0x4292 | (dirty-map select) | byte. fn_0FA1E uses the byte as the window number for page 0 and its inverse (1 if 0, else 0) for page 3 | fn_0C434 turns it into a word: 1 when the byte is 0, otherwise 0. That word times 0x208 picks ds:0x93E3 or ds:0x91DB. fn_0C33E and fn_0C3F6 flip the byte around the call so both maps are marked. Set to 0 before the full-screen clears in fn_0FB30/fn_0FD31; fn_0FD31 stores 0 when ds:[0xA27E] != 0, before the three slot 0xA296 clears of rows 0..0xC7. fn_0FDC1 reads it on the mode-nonzero path: the byte argument 0 passes it through, and a nonzero argument passes 1 when this byte is 0 and 0 otherwise | fn_0FDC1; fn_0C434; survey; clear_fullscreen.c | traced |
| 0x3C4A | ? | byte | fn_0FDC1 compares it with 1, 4, and 2. A match divides x by 8, 4, or 2 and adds the remainder to the width | fn_0FDC1 | traced |
| 0x91DB / 0x93E3 | (dirty tiles) | 40 by 13 bytes, two maps | fn_0C434 stores 1 at `ds:[bx+0x91DB]`. fn_1C1DC (`redraw_dirty_tile_world`, inferred) clears a byte and redraws that 16x16 tile. The index is the map word times 0x208, plus the row times 40, plus the column. Columns stop at 40 and rows at 13. A rectangle is rejected when the clamped x is signed >= 0x280 or the clamped y is signed >= 0xC8 | fn_0C434 | traced |
| 0xBA4C / 0xBA4E | (title logo x / y) | word | fn_18952 writes x = 0xA0 - (font width word >> 1) and y = 0xBE, not 0x64 - h/2. fn_18C2B writes x = 0xA0 - (font width word >> 1) and y = 0x34, not 0x64 - h/2. Other title screens write 0xA0 - w/2 and 0x64 - h/2 (fn_1872E etc., fn_189BD) | survey; place_title_logo.c; place_title_logo_slide.c | uncertain |
| 0xBE54 | (centered text x) | word | fn_18E2B writes (0x140 - font width word) >> 1. The same formula appears in fn_18C96, fn_18D26, and fn_18E69 | survey; place_centered_text.c | uncertain |
| 0x5850 | (slide position) | word | fn_18952 sets it to 0xE. fn_18C2B sets it to 0x2. fn_18E2B copies that centered x here. fn_18E69 sets it to 0x140 and compares it with 0x140; probably a slide-in animation | survey; place_title_logo.c; place_title_logo_slide.c; place_centered_text.c | uncertain |
| 0xBB1A | ? | word | fn_18952 and fn_18C2B set it to 0. Other title-screen code stores constants and increments it | recomp_010.c | uncertain |
| 0xBB42 | ? | word | fn_18952 and fn_18C2B set it to 0x1E. fn_18E2B sets it to 0x168. Other title-screen code stores constants, increments it, and compares it with many thresholds | recomp_010.c; recomp_013.c | uncertain |
| 0xBA92 | ? | word | fn_18E2B sets it to 0. fn_18E69 reads it | recomp_010.c | uncertain |
| 0xBE52 | ? | word | fn_18E2B sets it to 0x32 | place_centered_text.c | uncertain |
| 0xBE58 | ? | word | fn_18E2B sets it to 0xFFFF | place_centered_text.c | uncertain |
| 0xBE4E | ? | word | fn_18E2B sets it to 0 | place_centered_text.c | uncertain |
| 0xBA0E / 0xBA0C | ? | word | += 0x140 / += 0xC8 after a random sign flip (fn_1FCA3, fn_1FFA3) | survey | uncertain |
| 0xBAD4 / 0xBAD6 | (cash, long) | dword. fn_1D0A0 (save_period_snapshot, inferred) copies the dword at ds:[0x5C3A] into it unless ds:[0x3C5E] == 5 | fn_28063 adds amount x 90 / 100 into it (todo.md, "Name the cash settlement") | todo.md | likely |

## Graphics code segment 091D (data kept in the code segment, `cs:[...]`)

| Location | Proposed name | Meaning | Evidence | Confidence |
|---|---|---|---|---|
| cs:[0x2C] | plane stride | bytes per row in one plane (Mode X: width / 4). Written by fn_09429 (`[bp+6] >> 2`, recomp_005.c:4101) and fn_0B099 (arg, >> 2 when ds:[0xA27E] != 0, recomp_006.c:4100). fn_0A1C5 reads it twice and clears (stride * inclusive row span) >> 1 words at segment 0xA000. fn_092F8 reads it and copies bytes-per-row spans out of segment 0xA000, advancing the source by the stride. fn_0933A reads it and copies bytes-per-row spans into segment 0xA000, advancing the destination by the stride. fn_0A172 reads it as the Mode X getpixel row stride: the byte is at (x >> 2) + y * stride. fn_096C6 reads it twice and clears (stride * inclusive row span) bytes in the window segment. fn_0920E reads it once and advances the source by that stride after each row. fn_09283 reads it once and advances the destination by that stride. fn_0995A copies it to cs:[0x2A] and multiplies y by that copy. fn_09A10 multiplies source y by it and advances each source row by it, adding 0x1000 to DS when that add carries. Read at 30 sites in 19 primitives and by vline.c. Callers of fn_0B099 pass 0x140 (31 sites) or 0x280 (25 sites). fn_0B0C3 (blit_transparent_to_bitmap, inferred) reads it as the destination row step: y * stride MUL at entry and CLC / ADC per row (carry adds 0x1000 to ES). fn_0A905 (draw_rle_sprite_unclipped, inferred) copies it to cs:[0x2A] at entry and uses the copy as the screen row width | survey; vline.c header; clear_vga_rows.c; copy_vga_rows.c; copy_rows_to_vga.c; mode_x_getpixel.c; clear_mode_x_rows.c; copy_window_to_vga.c | traced (vline.c documents it) |
| cs:[0x2E] | window-segment table | 4 segment entries plus A000, built by fn_09429 (recomp_005.c:4160-4204), indexed by window word x 2. fn_0A4C0's segment-0 path reads the first word as the destination segment of its 0x140 vertical line. fn_0A172 indexes it with [bp+6] << 1 and reads the pixel through that segment. fn_096C6 indexes it with [bp+6] << 1 and clears through that segment. fn_0920E indexes it with [bp+6] << 1 and copies from that segment. fn_09283 indexes it with [bp+6] << 1 and copies into that segment. fn_0A41E's screen path (far segment 0) loads the first entry into DS. fn_0A379's screen path (far segment 0) loads the first entry into ES. fn_0995A loads source DS and destination ES from (window << 1) + 0x2E. fn_09A10 reads index 2 for the source and the destination-window argument for ES | survey; vline.c header; fn_0A4C0 image; mode_x_getpixel.c; clear_mode_x_rows.c; copy_window_to_vga.c | traced |
| cs:[0xA] | row offset scratch | low word of top x stride (vline.c) | vline.c | traced |
| cs:[0x2A] | (stride copy) | `mov cs:[0x2A], ax` right after reading cs:[0x2C] in fn_09729, fn_09848, fn_0995A, fn_0A648, fn_0A905, fn_0AF6F. fn_0995A then uses the copy as the MUL operand and as the packed-copy length. fn_0A905 (draw_rle_sprite_unclipped) uses the copy as the screen-path row width (MUL operand and stored to cs:[0xC]) | survey | uncertain |
| cs:[0x1C] | (buffer row width) | set to 0x140 when the destination segment is 0 (fn_0ACEC recomp_006.c:3662, fn_0AE54 :3811); written in many blits. fn_0A4C0's nonzero-segment path stores the inclusive unsigned row count here and reads it back as the loop CX; the segment-0 path does not write it. fn_0A41E's bitmap path writes the inclusive horizontal span here and reads it back; its screen path does not. fn_0A379's bitmap path writes the inclusive horizontal span here and reads it back; its screen path does not. fn_0995A stores the width argument shifted right twice. fn_09A10 stores the width argument shifted right twice. fn_0A207 stores the bitmap stride word and adds it to SI after each row. fn_0B0C3 stores the destination bitmap's first word here and does not read it back. fn_0A905 stores its [bp+0x14] argument here and does not read it back | survey; fn_0A4C0 image | traced for fn_0A4C0 |
| cs:[0x1E] | (row count scratch) | fn_0995A stores the row-count argument. The packed path multiplies it by the stride. The row path decrements it. fn_09A10 stores the height argument, then may replace it with 0xC8 minus dest y when the signed sum exceeds 0xC8 | fn_0995A; fn_09A10 | traced |

## Graphics driver table slots (ds:[slot] -> target)

Installed by fn_0F033 in the mode-1 (Mode X) branch; targets checked against
the §mov word ds:[slot], off§ / §ds:[slot+2], seg§ pairs (linear = seg x 16 + off).
Many primitives have no direct callers and are reached only through these.
The meanings are "likely" at best; confirm when you clean one.

| Slot | Target | What it seems to do |
|---|---|---|
| 0xA248 | (set outside fn_0F033) | mode-0 cursor restore. fn_06A12 calls it when ds:[0xA27E] is 0, passing the saved rectangle at DG_CURSOR_X/Y/W and the clipped height |
| 0xA254 | 0x09626 fn_09626 | Mode X vertical line (host body in vline.c) |
| 0xA258 | 0x09570 | ? |
| 0xA25C | 0x09C8E | ? (sprite blit family) |
| 0xA28A | 0x0A172 | Mode X getpixel. fn_0A172 returns the byte at (x >> 2) + y * stride, plane x & 3. fn_0F033 also stores 091D:117C (fn_0A34C) here on another path |
| 0xA28E | 0x0AF6F | ? |
| 0xA292 | 0x0A561 | fn_0FD31 calls this slot on the zero-mode path with a far pointer and the words 0 and 0xC7. What the callee does is still unknown |
| 0xA296 | 0x096C6 | Mode X row-span clear. fn_096C6 clears (stride * inclusive span) bytes, map mask 0x0F, bit mask 0xFF. fn_0F033 also stores 091D:0FF5 (fn_0A1C5) here on another path. fn_0FD31 calls it with windows 0, 1, and 2 and rows 0 and 0xC7 when ds:[0xA27E] != 0, and with window 0 only when that word is 0. The bottom row 0xC7 was not changed |
| 0xA29A | 0x09ACB | sprite blit, clips bottom to 199 |
| 0xA29E | 0x0995A | Mode X rectangle copy between two window segments. fn_0F033 and fn_0F0C5 store 091D:078A here when ds:[0x3C4A] is 4. fn_0FDC1 is the slot caller, when ds:[0xA27E] is nonzero |
| 0xA2A2 | 0x09848 / 0x0A207 | fn_0F033 and fn_0F0C5 store 091D:0678 (fn_09848) when ds:[0x3C4A] is 4, and 091D:1037 (fn_0A207) when it is 3. fn_0A207 copies bitmap rows into segment 0xA000 and clips the row count against 0xC8. fn_0FB30 and fn_1005A call the slot. fn_0FDC1 calls it in mode 0 when the byte argument is 0 |
| 0xA2A6 | 0x09501 | ? |
| 0xA2AA | 0x101F0 | ? |
| 0xA2AE | 0x0ABE8 | ? (called with a buffer pointer and 640x200 / 320x200; buffer setup?) |
| 0xA2B2 | 0x0F0B9 | fn_0FDC1 calls it in mode 0 when the byte argument is nonzero |
| 0xA2B6 | 0x0A648 | sprite/copy, clips bottom to 199, A000 path |
| 0xA2BA | 0x0AC38 | ? |
| 0xA2BE | 0x0EB09 (seg 0D88) | ? |
| 0xA2C2 | 0x09283 | copy segment 0xA000 -> window (Mode X). fn_09283 copies packed bytes at 0xA000 into the strided window. Map mask 0x0F02. Graphics-controller mode byte is masked with 0xFC and then ORed with 1. Cursor save calls this slot. fn_06A12 calls it while clearing `DG_CURSOR_SAVED` (Mode X restore path) |
| 0xA2C6 | 0x0920E | copy window -> 0xA000 (Mode X). fn_0920E copies a strided rectangle from the window segment into packed bytes at 0xA000. Map mask 0x0F02. Graphics-controller mode byte is masked with 0xFC and then ORed with 1. Cursor restore calls this slot |

## Segments

- 0x3020: DGROUP (`mov ax,0x3020; mov ds,ax` opens many graphics routines, 58 sites).
- 0xA000: VGA. Mode X, unchained (fn_09078). fn_0A34C reads one byte at A000:(y * 0x140 + x).
- 0xA000: VGA. Mode X, unchained (fn_09078): mode 13h, then the sequencer, graphics, and CRTC masks, then 64K cleared at A000:0.
- 0xA000: VGA. Mode X, unchained (fn_09078). fn_0A2D2 also writes bitmap rows here. The row offset is y shifted left six times, plus y with its bytes swapped, plus x; that is y * 0x140 when y is below 256. The next row advances by 0x140 minus the copy width. 0x140 was not widened.
- 0xA000: VGA. fn_0A207 writes bitmap rows here. The row offset is dest y shifted left six times, plus dest y with its bytes swapped, plus dest x. The next row advances by 0x140. 0x140 and 0xC8 were not widened.
- 0xB800: text mode (fn_00B8E, fn_00C4F; 160-byte rows, 80x25).
