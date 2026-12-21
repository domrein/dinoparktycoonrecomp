# fn_127BB — `dispatch_dialog_callback` (inferred)

Linear address `0x127BB` (`10AE:1CDB`). Far, 4 word arguments at `ss:[bp+0x6..0xC]`: `(control_id, message, param_lo, param_hi)`.

## Behavior

Pushes the 4 arguments and invokes the active dialog's far callback pointer at `[ds:[0xA2D6] + 0x1C6]`. Sign-extends `AX` into `DX:AX` (`cwd`) and writes `DX:AX` back to `ss:[bp+0xA..0xC]`.

The lifted body in `recomp_008.c` had a duplicate copy of `fn_127EA` trailing after its `retf`; that unreachable code lives in `dialog_enter_noop.c`.

## Callers checked

- `run_dialog` and `checkbox` (`src/recomp/dialog.c`)
- `src/recomp/gen/recomp_008.c` and `src/recomp/gen/recomp_013.c`
- Dispatch entry `0x127BB`.

## Test

`src/recomp/fn_127BB_test.c`, 4000 cases. Full CPU, full memory image, and event logs (including `dispatch_far` target and SP) compared.

## Deviations from original

None.

## Name

`dispatch_dialog_callback`, inferred from behavior. `fn_127BB` stays as a one-line shim.
