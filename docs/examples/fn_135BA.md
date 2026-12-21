# fn_135BA — `send_control_message` (inferred)

Linear address `0x135BA` (`10AE:2ADA`). Far, 4 word arguments at `ss:[bp+0x6..0xC]`: `(control_id, message, param_lo, param_hi)`.

## Behavior

1. `index = find_dialog_control_index(control_id)` (`fn_1273E`).
2. If `index == 0xFFFF` (not found), returns `DX:AX = param_hi:param_lo` (the caller's `ss:[bp+0xC]`:`ss:[bp+0xA]`) unchanged.
3. Otherwise builds the far pointer to the 22-byte control record, `ds:[0xA2D8] : ds:[0xA2D6] + index * 0x16 + 0x0E`, and keeps it in `[bp-0x4..-0x2]`.
4. Calls the control type's far handler at `ds:[type * 4 + 0x42A8]` (`DG_CTRLS`; `type` is the record's first word, shifted left by 2) with `(record_off, record_seg, message, param_lo, param_hi)`, stores the handler's `DX:AX` into `ss:[bp+0xC..0xA]`, and returns it in `DX:AX`.

Same shape as `set_control` (`dialog.c`), which always sends message `0x35`.

## Callers checked

- `fn_11C1D`, `fn_125DA` (`text_edit`), `fn_1280E` (`src/recomp/gen/recomp_008.c`)
- `fn_2954F` (`src/recomp/gen/recomp_013.c`)
- Dispatch entry `0x135BA`.

## Test

`src/recomp/fn_135BA_test.c`, 4000 cases. `fn_1273E` is stubbed, returning `0xFFFF` in half the cases and an index 0..11 otherwise. The type handler is reached through `dispatch_far`, which the harness records with its target and SP; the type word is random memory. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`send_control_message`, inferred from behavior. `fn_135BA` stays as a one-line shim.
