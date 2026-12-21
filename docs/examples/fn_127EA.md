# fn_127EA — `dialog_enter_noop` (inferred)

Linear address `0x127EA` (`10AE:1D0A`). Far, no arguments.

## Behavior

Installed by `run_dialog` (`src/recomp/dialog.c`) into the screen enter hook at `ds:[0x97EF]`. Performs the stack check and returns `AX = 0`.

## Callers checked

- Installed as far pointer `10AE:1D0A` by `run_dialog` (`src/recomp/dialog.c:677`)
- Dispatch entry `0x127EA`.

## Test

`src/recomp/fn_127EA_test.c`, 4000 cases. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`dialog_enter_noop`, inferred from behavior. `fn_127EA` stays as a one-line shim.
