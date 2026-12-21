# fn_113FA — `type0_control_handler` (inferred)

Linear address `0x113FA` (`10AE:091A`). Far. Control type handler in the `DG_CTRLS` table (`ds:[0x42A8 + 4 * type]`), slot 0 (checked in `DINOPARK.EXE`: the table holds `10AE:091A`, `10AE:09B3`, `10AE:0B1C`, `10AE:0D76`, `10AE:1806`, `10AE:113D`, `10AE:183F`, `10AE:1AFA` for types 0..7). Arguments at `ss:[bp+0x6..0xE]`: `(record_off, record_seg, message, param_lo, param_hi)`. SI keeps the message. Locals: `[bp-0x4..-0x2]` a far pointer.

## Behavior

| Message | Actions |
|---|---|
| `0x35` | `fill_rect_on_page(0, record[+4], record[+6], record[+8], record[+0xA], 0xF5)` (`fn_0FA1E`); falls into the `0x32` path |
| `0x32`, `0x35` | far pointer = `record[+0x12..+0x14]` when SI == `0x32`, else `(param_lo, param_hi)`; if it is not `0:0` (`or` of both words), `fn_1101A(ptr_off, ptr_seg, record[+4], record[+6], 0, 0)` |
| other | nothing |

Returns `DX:AX` = 0.

## Callers checked

- Only through the `DG_CTRLS` table (entry 0) and dispatch entry `0x113FA`; no direct call sites.

## Test

`src/recomp/fn_113FA_test.c`, 4000 cases. `fn_0FA1E` and `fn_1101A` are stubbed and recorded with their arguments. The message cycles through `0x32`, `0x35`, `0`, `1`, `2`, `3`, `0x33` and `0x34`, and is random in 1 of 8 cases. The text far pointer in the record and the param pair are `0:0` in 1 of 4 cases. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`type0_control_handler`, inferred from behavior. `fn_113FA` stays as a one-line shim.
