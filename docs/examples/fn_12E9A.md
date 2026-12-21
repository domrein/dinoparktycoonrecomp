# fn_12E9A — `draw_control_frame` (inferred)

Linear address `0x12E9A` (`10AE:23BA`). Far. 4 word arguments at `ss:[bp+0x6..0xC]`: `(x, y, w, h)`. SI = x, DI = y. No locals.

## Behavior

| Call | Arguments (page, ...) | Colour |
|---|---|---|
| `fill_rect_on_page` (`fn_0FA1E`) | `0, x, y, w, h` | `0xF7` |
| `fill_rect_cols` (`fn_0F7E9`) | `0, x, y, y + h - 1` | `0xF8` |
| `fill_rect_rows` (`fn_0F905`) | `0, x, x + w - 1, y` | `0xF8` |
| `fill_rect_rows` (`fn_0F905`) | `0, x, x + w - 1, y + h - 1` | `0xF6` |
| `fill_rect_cols` (`fn_0F7E9`) | `0, x + w - 1, y, y + h - 1` | `0xF6` |

Returns with DI, SI and BP popped; `DX:AX` are whatever the last callee left.

## Callers checked

- `frame_control_handler` (`0x122E6`, DG_CTRLS type 4), `fn_11856` (`recomp_008.c`), `fn_11C1D` (`recomp_008.c`), and dispatch entry `0x12E9A`.

## Test

`src/recomp/fn_12E9A_test.c`, 4000 cases. `fn_0FA1E`, `fn_0F7E9` and `fn_0F905` are stubbed and recorded with their arguments. Arguments are small in 3 of 4 cases and random otherwise; `w` or `h` is 0 sometimes, so `w - 1` / `h - 1` wrap. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`draw_control_frame`, inferred from behavior. `fn_12E9A` stays as a one-line shim.
