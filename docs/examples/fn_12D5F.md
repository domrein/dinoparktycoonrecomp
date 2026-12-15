# fn_12D5F (linear 0x12D5F)

Draws a raised (bevelled) panel on a drawing page: a face filled with colour 0xF7, a two-pixel dark edge (0xF8) on the right and bottom, and a two-pixel light edge (0xF6) on the left and top. Proposed name `draw_bevel_panel` (inferred from behavior). fn_12D5F stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 30 (ledger order 477), depth 3. Category A: it passes 0x280 and 0x140 to the stride setter fn_0B099.

## Behavior

Far, entry 10AE:227F. Arguments: page, x, y, width, height.

| Call | Arguments | Part |
|---|---|---|
| fn_0FA1E fill_rect_on_page | page, x, y, w, h, 0xF7 | face |
| fn_0F7E9 (vline) | page, x+w-1, y, y+h-1, 0xF8 | right edge |
| fn_0F7E9 | page, x+w-2, y, y+h-1, 0xF8 | right edge, inner |
| fn_0F905 (hline) | page, x, x+w-1, y+h-1, 0xF8 | bottom edge |
| fn_0F905 | page, x, x+w-1, y+h-2, 0xF8 | bottom edge, inner |
| fn_0F7E9 | page, x, y, y+h-1, 0xF6 | left edge |
| fn_0F7E9 | page, x+1, y, y+h-2, 0xF6 | left edge, inner |
| fn_0F905 | page, x, x+w-1, y, 0xF6 | top edge |
| fn_0F905 | page, x, x+w-2, y+1, 0xF6 | top edge, inner |

Page 2: set_plane_stride(0x280) before, set_plane_stride(0x140) after. The colour and page words are pushed with `mov al, imm / push ax`, so their high byte is leftover AH; the cleaned body pushes the same words.

Ghidra (20ae:227f, ok) shows the same nine calls.

## Callers checked

recomp_008.c:4856 (push cs / near call), recomp_011.c:6751, recomp_012.c:1155 and :4569 (far calls), plus the dispatch table. The test compares everything.

## Plan

Test first with fn_031FF, fn_0B099, fn_0FA1E, fn_0F7E9 and fn_0F905 stubbed (all argument words recorded, scripted AX so AH varies). Clean body: helpers for the repeated push patterns, one commented block per edge.

## Results

src/recomp/fn_12D5F_test.c: 4000 cases pass (page 2, pages 0-3 and random; coordinates small and random). Full CPU, full memory and the event log (every call with all argument words and SP) match.

## Widescreen

Page 2 is drawn under set_plane_stride(0x280) (the 640-wide park buffer), and the stride is then forced to the literal 0x140 (320) rather than restored. Same pattern as fn_0FA1E. Must follow the screen width for widescreen. Unchanged.

## Deviations from original

None.

## Name

`draw_bevel_panel`, inferred: face plus dark right/bottom and light left/top edges is the usual raised-panel look. No symbol.

## Open questions

- fn_0F7E9 / fn_0F905 are read as page-aware vline / hline from their argument order here; see their own docs pages.
