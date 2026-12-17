# fn_06A8D (linear 0x06A8D)

Cleaned body of 0693:015D. When the cursor flag ds:[0xAF] is set, it saves the screen area under the mouse cursor through driver slot 0xA2C6 (Mode X) or 0xA24C (linear), with the rectangle cut at the screen bottom (200) and at the right limit ds:[0x7BCC], draws the cursor with fn_072B0(3), and records the rectangle in ds:[0xB1..0xB5] for restore_cursor_flip (fn_06B67). The name draw_mouse_cursor is inferred from behavior. fn_06A8D stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 47: survey category B (cursor bottom clip at 200). Depth 4; callees fn_031FF, fn_079CB, fn_072B0, the host hook settings_paint_under_cursor and driver slots 0xA2C6, 0xA24C.

## Behavior

Far, no arguments.

- top = ds:[0x7BBC] - ds:[0x7BC0]; height = byte ds:[0x7BC3]; top + height > 0xC8 (signed) sets height = 0xC8 - top.
- ds:[0xAF] == 0: return (flags from that compare).
- fn_079CB() (push cs, near call); settings_paint_under_cursor (host hook, kept as in the lift).
- left = max(0, ds:[0x7BBA] - ds:[0x7BBE]); width = byte ds:[0x7BC2]; left + width > ds:[0x7BCC] (signed) sets width = ds:[0x7BCC] - left.
- Mode X: slot 0xA2C6(window, left, top, width + 3, height, ds:[0x7B86]); window = 1 if byte ds:[0x4292] == 0, else 0. Linear: slot 0xA24C(left, top, width, height, far ds:[0x428E], far ds:[0xA0C3]).
- fn_072B0(3); ds:[0xB1] = left, ds:[0xB3] = top, ds:[0xB5] = width.
- The bytes after the retf are fn_06B67 (restore_cursor_flip; case b), not repeated.

## Callers checked

- Direct callers: one site in fn_1005A (per the survey), plus the dispatch entry. The test compares everything.

## Test

src/recomp/fn_06A8D_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF, a local dispatch_far recorder (seg:off and 8 argument words), recording stubs for fn_079CB and fn_072B0, and a recording stub for the settings_paint_under_cursor hook. Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

draw_mouse_cursor, inferred: it saves the area under the cursor rectangle and calls fn_072B0, which draws the cursor buffer through blit_buffer_clamped_to_screen (fn_10E25). Its partner fn_06B67 restores from ds:[0xB1..0xB5].

Widescreen: 0xC8 is the screen height (200) used as the bottom clip, named SCREEN_H_200. The right limit is the global ds:[0x7BCC], not a constant here.
