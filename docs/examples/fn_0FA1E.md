# fn_0FA1E (linear 0x0FA1E)

Fills a rectangle on one of the game's drawing pages. In Mode X it picks a window number and draws one driver hline per row through ds:[0xA258]; page 2 is drawn with the plane stride switched to 640 and then reset to 320. In the linear mode it picks a bitmap far pointer (screen, ds:[0xA0BF] or ds:[0xA0C3]) and calls fn_0F7A8. Proposed name `fill_rect_on_page` (inferred from behavior). fn_0FA1E stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 22 (ledger order 384), depth 2. Category A: it passes 0x280 and 0x140 to the stride setter fn_0B099.

## Behavior

Far, entry 0F0B:096E. Arguments: page (byte at [bp+6]), x, y, width, height, colour (byte at [bp+0x10]).

Mode X (ds:[0xA27E] != 0), window number by page: 0 -> byte ds:[0x4292]; 3 -> 1 if that byte is 0, else 0; 1 -> 1; 2 -> 2 with set_plane_stride(0x280) first; anything else -> 2. Then for row = y while (y + height) > row (signed): far call ds:[0xA258](window, x, x + width - 1, row, colour), add sp, 0xA. After the loop, page 2 calls set_plane_stride(0x140).

Linear (ds:[0xA27E] == 0): pointer by page: 0 -> 0:0 (screen); 2 -> ds:[0xA0BF]; else -> ds:[0xA0C3]. Then push cs / near call fn_0F7A8(pointer, x, y, width, height, colour), add sp, 0xE.

A second copy of the epilogue after the first retf is unreachable and is not repeated.

Ghidra (1f0b:096e, ok) agrees on the page cases and the row loop.

## Callers checked

38 far call sites in 32 callers (recomp_008.c to recomp_012.c, `grep -n "fn_0FA1E(cpu)" src/recomp/gen/*.c`). Also a dispatch table entry, so the test compares everything (CPU, memory, event log).

## Plan

Test first with fn_031FF, fn_0B099, fn_0F7A8 and the far slot stubbed and recorded. Clean body: the page cases as an if/else chain with the same byte compares, the row loop as a for loop, a set_stride helper.
