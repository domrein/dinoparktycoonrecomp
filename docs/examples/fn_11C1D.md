# fn_11C1D — `list_control_handler` (inferred)

Linear address `0x11C1D` (`10AE:113D`). Far. Control type handler in the `DG_CTRLS` table (`ds:[0x42A8 + 4 * type]`), slot 5 (checked in `DINOPARK.EXE`: the table holds `10AE:091A`, `10AE:09B3`, `10AE:0B1C`, `10AE:0D76`, `10AE:1806`, `10AE:113D`, `10AE:183F`, `10AE:1AFA` for types 0..7). Arguments at `ss:[bp+0x6..0xE]`: `(record_off, record_seg, message, param_lo, param_hi)`. DI = `record[+4] + record[+8] - 0xD`, the left edge of the 13-pixel arrow column. Locals: `[bp-0x8]` row height (`fn_10F4A() + 2`); `[bp-0x2]` text x / mouse x; `[bp-0x4]` text y / mouse y; `[bp-0x6]` text colour; `[bp-0xA]` end row; `[bp-0xC]` row width; `[bp-0x10..-0xE]` arrow glyph far pointer; `[bp-0x74..-0xD]` a copy of the row text.

List state in DGROUP: `ds:[0xA412]` control id, `ds:[0xA414]` item count, `ds:[0xA416]` selected item, `ds:[0xA418]` first visible item, `ds:[0xA41A]` visible rows, `ds:[0xA41C..0xA41E]` far pointer to the `0:0`-terminated array of item string far pointers, `ds:[0xA420]` 1 while the arrow column is shown, `ds:[0x9ABB]`.

## Behavior

| Message | Actions |
|---|---|
| `0x32` (init/paint) | id = `record[+2]`; count, selection, top, item pointer and arrow flag cleared; `record[+0xA]` (h) shrunk by 2 and then by 1 until it is a multiple of the row height; visible rows = h / row height; h restored (+2). With the Mode X driver (`ds:[0xA27E] != 0`) `record[+4]` (x) is moved left until it is a multiple of 4, DI recomputed, then DI moved left (`record[+8]` w shrunk) until DI is a multiple of 4. Title `record[+0x12..+0x14]` if not `0:0`: drawn centred over the width at `y - row height`. `fn_0B977` registers the hit rect, then `send_control_message(id, 0x3C, 0, 0)` |
| `0x35` (set items) | `restore_cursor`; item pointer = param pair; count = items before the `0:0` terminator; selection and top = 0; falls into `0x3C` |
| `0x3C` (redraw) | `restore_cursor`; DI = x + w; arrow flag = 0. If count > visible rows: DI -= `0xD`, draw the up and down arrow buttons (`draw_bevel_panel_page0`, glyphs `ds:0x42D5` / `ds:0x42D7`), `send_control_message(id, 2, DI, y)` and `(id, 2, DI, y + h/2)`, arrow flag = 1. `draw_control_frame(x, y, DI - x, h)`. Draw rows from top while row < min(top + visible, count): the selected row gets a `0xF9` fill and is drawn in `0xF7`, others in `0xF9`; each item string is copied to the local buffer and trailing characters are cut until its width fits the row width - 4. `save_under_cursor` unless `DG_PAINTING` |
| `0x36` (set selection) | selection = `param_lo`; if the selection (32-bit param) is below top or at/after top + visible rows, top = `param_lo`; `send_control_message(id, 0x3C, 0, 0)` |
| `1`, `2`, `3` (mouse) | If the arrow column is shown and mouse x > `DI - 8`: up half (mouse y < `y + h/2`) or down half. On message `3` the up arrow scrolls up a page (top -= visible, or 0) unless top is 0, and the down arrow scrolls down a page unless top + visible reaches count - 1; both set selection = top, `ds:[0x9ABB]` = 1, `send_control_message(id, 0x3C)` and `dispatch_dialog_callback(id, 0x36, selection)`. On messages `1` and `2` the arrow glyph is redrawn in `0xFB` (message 1) or `0xF9`. Otherwise (row area) message `3` selects `top + (mouse y - y - 1) / row height`, clamped to count - 1, and sends `0x3C` and the `0x36` callback |
| other | nothing |

Returns `DX:AX` = 0.

## Callers checked

- Only through the `DG_CTRLS` table (entry 5) and dispatch entry `0x11C1D`; no direct call sites.

## Structure

Structured C. The `0x3C` redraw is a static helper, `list_redraw`, called by message `0x3C` and by the fall-through from `0x35`. The mouse path is `list_mouse`, and the arrow glyph redraw on messages 1 and 2 is `list_arrow_redraw`. The alignment, item-count and trim loops are test-first in the original (`jmp` to the test), so they are `for (;;)` loops with the test and `break` first. No `goto` in the cleaned body. The old lifted code is kept commented above it.

## Test

`src/recomp/fn_11C1D_test.c`, 4000 cases, against a verbatim copy of the lifted body. `fn_10F4A` returns a font height of 1..12, `fn_05E79` copies strings, `fn_05EE3` returns the length, `fn_10FD9` returns length * 6, and the other callees are recorded stubs. The message cycles through `0x32`, `0x35`, `0x36`, `0x3C`, `1`, `2`, `3`, `0`, `4` and `0x37`, and is random in 1 of 8 cases. The item array holds 0..11 items, some strings long enough to force trimming. Full CPU, full memory image, and event logs compared.

Coverage: init 400, set items 300, set selection 400, redraw 300, mouse 1100, other messages 1500; arrows drawn 202, trim loops 300, callbacks 386, Mode X init 200, titled init 343, selection scrolls 218, mouse callbacks 386, mouse arrow redraws 86, `ds:[0x9ABB]` set 56.

## Deviations from original

None.

## Name

`list_control_handler`, inferred from behavior. `fn_11C1D` stays as a one-line shim. The dispatch key `0x11C1D` is unchanged.
