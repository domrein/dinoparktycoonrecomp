# fn_0F7E9 (linear 0x0F7E9)

Cleaned body of the rectangle fill that draws ds:[0x4293] vertical lines, either through the Mode X line slot ds:[0xA254] or with linear_vline into a far buffer. The column counterpart of fill_rect_rows (fn_0F905). The name fill_rect_cols is inferred from behavior. fn_0F7E9 stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 24 (ledger order 386, depth 2, category A): mode 2 brackets the columns with set_plane_stride(0x280) and set_plane_stride(0x140), the world and screen widths.

## Behavior

Far, C convention: [bp+6] mode byte, [bp+8] x, [bp+0xA] and [bp+0xC] the two row bounds (passed to linear_vline as its two Y words), [bp+0xE] colour byte. Two locals at [bp-4] (far buffer). Stack check through fn_031FF.

With ds:[0xA27E] != 0 (Mode X driver): window index from the jump table at cs:[0x084D] for modes 0..3, now a switch on the table word: 0 -> ds:[0x4292], 1 -> 1, 2 -> 2 with set_plane_stride(0x280) before and set_plane_stride(0x140) after, 3 -> (ds:[0x4292] == 0); above 3 -> 2 without the stride calls. A table word that is not one of the four goes to recomp_dispatch, as in the lift. Each column: push colour, y1, y0, x + i, window; call far ds:[0xA254]; add sp, 0xA.

Without the driver: buffer 0 -> 0:0, 2 -> ds:[0xA0BF]:[0xA0C1] as offset:segment, 3 -> ds:[0xA0C3]:[0xA0C5], others leave the locals as they were. Each column: linear_vline(buffer, x + i, y0, y1, colour); add sp, 0xC.

The loop compares SI with ds:[0x4293] signed, so a negative count draws nothing. The second epilogue after the mode-2 path and the bytes after the final retf are unreachable in the lift and are dropped.

## Callers checked

- Eight direct far calls in recomp_008.c: fn_10942 (1555), fn_12D5F (5386, 5402, 5447, 5462), fn_12E9A (5543, 5588), fn_12F32 (5694). Each drops the five words with add sp, 0xA and then reloads AL/AX or pops; none reads a flag or register the function leaves. The test still compares everything.
- Dispatch table entry 0x0F7E9.

## Test

src/recomp/fn_0F7E9_test.c, 3000 cases on src/recomp/test/harness.h. fn_031FF, fn_0B099 and fn_0A4C0 are stubbed; the slot call goes through the harness dispatch_far recorder. Compared: every CPU field, the whole memory image and the event log (callee, first argument and SP of every call, in order).

## Deviations from original

None.

## Name

fill_rect_cols, inferred from behavior: ds:[0x4293] adjacent vertical lines of one colour, the column twin of fill_rect_rows. DG_RECT_ROWS (0x4293) is the count for both.
