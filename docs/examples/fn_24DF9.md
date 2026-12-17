# fn_24DF9 (linear 0x24DF9)

Cleaned body of 234B:18C9. It fills a 200x27 panel at (334, 161) on page 2 (the 640-wide map page) with colour 0xFA, draws an optional string from a far pointer and stores the result of fn_10FD9 in ds:[0xBB0E], draws an optional image, and marks the panel dirty. The name draw_page2_message_panel is inferred from behavior, as are the argument names. fn_24DF9 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 39: survey category C (one 0xC8 hit, "200 stored as a height/limit field (uncertain)"). Depth 1; callees fn_031FF, fn_0DC3F, fn_0FA1E (fill_rect_on_page), fn_10F17, fn_1101A, fn_10FD9, fn_10F4A, fn_10224, fn_0C33E, fn_0DC76.

## Behavior

Far, three argument words: image [bp+6] (0xFFFF = none), far pointer [bp+8]/[bp+0xA] (0:0 = none).

- Panel: SI = 0x14E (x 334), DI = 0xA1 (y 161), [bp-2] = 0xC8 (width 200), [bp-4] = 0x1B (height 27).
- fn_0DC3F(ds:[0x9964]); fill_rect_on_page(2, x, y, 200, 27, 0xFA); fn_10F17(1).
- Pointer non-zero: fn_1101A(ptr, x, y, 2, 0xFC); ds:[0xBB0E] = fn_10FD9(ptr). Else ds:[0xBB0E] = 1.
- Image != 0xFFFF: fn_10224(image, 2, x + 10, fn_10F4A(0) + 0xA3).
- fn_0C33E(x, y, 200, 27); fn_0DC76(); fn_10F17(0).
- The byte arguments 0xFA, 2 and 0xFC are pushed as mov al, imm; push ax, so their high byte is the AH left by the previous callee. The cleaned body does the same.
- Exit: AX from fn_10F17; flags from add sp, 2.

## Callers checked

- Direct callers: 7 sites in 6 callers (fn_1DBE5, fn_1DE25, fn_23B05, fn_24646, fn_24ECF, fn_28063, per the survey), plus the dispatch entry. The test compares everything.

## Test

src/recomp/fn_24DF9_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for the nine callees (address and every argument word, scripted AX, BX, CX, DX, ES). Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

draw_page2_message_panel, inferred: it only draws a fixed panel on page 2 and its contents. What the string and image are is not traced.

Widescreen: no screen constant. The survey hit 0xC8 is the panel width (200), not the screen height. x 0x14E (334) is a page-2 coordinate on the 640-wide map page. All four values are named (PANEL_X/Y/W/H) in the cleaned file so step 3 can decide whether the panel moves with the screen.
