# fn_135AA — `dialog_leave_noop` (inferred)

Linear address `0x135AA` (`10AE:2ACA`). Far, 1 word argument at `ss:[bp+0x6]`, ignored.

## Behavior

Checks the stack and returns with every register unchanged (`AX` is not set). `run_dialog` (`dialog.c`) installs it in the screen handler slot `ds:[0x97E3]`. `fn_0B6CD` (`src/recomp/gen/recomp_006.c`) calls that slot with one word derived from `ds:[0x4292]`, and `fn_13638` (`src/recomp/gen/recomp_009.c`) calls `fn_135AA` directly with a similar word.

## Callers checked

- `fn_13638` (`src/recomp/gen/recomp_009.c`)
- Indirectly through `ds:[0x97E3]`
- Dispatch entry `0x135AA`.

## Test

`src/recomp/fn_135AA_test.c`, 4000 cases (argument 0, 1 and random; stack check taken and not taken). Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`dialog_leave_noop`, inferred from behavior: a do-nothing handler that `run_dialog` puts in place of the screen's `ds:[0x97E3]` handler. The exact role of that slot is not fully traced. `fn_135AA` stays as a one-line shim.
