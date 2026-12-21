# fn_125DA — `text_control_handler` (inferred)

Linear address `0x125DA` (`10AE:1AFA`). Far. Control type handler in the `DG_CTRLS` table (`ds:[0x42A8 + 4 * type]`), slot 7: the text control that `text_edit` (`0x139AC`) edits. Arguments at `ss:[bp+0x6..0xE]`: `(record_off, record_seg, message, param_lo, param_hi)`. Locals: `[bp-0x6..-0x4]` the `DX:AX` result (starts 0), `[bp-0x2]` a word. The text far pointer is `record[+0x12..+0x14]`.

## Behavior

Dispatch on `message` (`ss:[bp+0xA]`) with the signed compare tree (`cmp 0x34`, `jg`, `cmp 3`, `cmp 0x32`, `cmp 0x35`, `cmp 0x3C`).

| Message | Actions |
|---|---|
| `0x32` (paint) | push `0`, `0`, `record[+2]`, `record[+6] + record[+0xA]`; `ax = fn_10F5E(...) + 1`; `fn_0B977(DG_SCROLL + record[+4], record[+6], record[+4] + ax * record[+8], ...)` (the pushed words follow the lift exactly); falls through into the `0x3C` path |
| `0x3C` | `[bp-0x2] = 0`; `fn_123D6(record[+4], record[+6], record[+8], record[+0xC], text_off, text_seg, &[bp-0x2], ss, 0xFFFF)` |
| `0x35` (set) | `fn_05E79(text_off, text_seg, param_lo, param_hi)`, then `send_control_message(record[+2], 0x3C, 0, 0)` (`fn_135BA`) |
| `0x34` (get) | result = the text far pointer `record[+0x12..+0x14]` (`dx` = seg, `ax` = off) |
| `3` | `len = fn_05EE3(text)` (`far_strlen_or_zero`); `key = text_edit(record[+4], record[+6], record[+8], record[+0xC], text_off, text_seg, len, param_lo)`; if `key == 0xD`, `fn_127BB` (`dispatch_dialog_callback`)`(record[+2], 3, 0, 0)` |
| other | nothing |

Returns `DX:AX` = the result local.

## Callers checked

- Only through the `DG_CTRLS` table (entry 7) and dispatch entry `0x125DA`; no direct call sites.

## Test

`src/recomp/fn_125DA_test.c`, 4000 cases. All eight callees are stubbed and recorded with their arguments; the stubbed `text_edit` returns a scripted `ax`, so both the `0xD` and non-`0xD` paths run. The message cycles through `0x32`, `0x3C`, `0x35`, `0x34`, `3` and other values, and is random in 1 of 8 cases. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`text_control_handler`, inferred from behavior. `fn_125DA` stays as a one-line shim.
