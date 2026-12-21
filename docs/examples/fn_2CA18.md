# fn_2CA18 — quarter_end_blocked_in_view (inferred)

Linear address 0x2CA18.

## Behavior

Far call (also recurses via push-cs / call near), entry 28FF:3A28. No
arguments; SI saved. Called from `run_view_event_loop` and
`year_end_tax_and_ledger_shift`.

Returns AX = 1 if quarter-end processing must be deferred in the current view
mode `ds:[0x3C5A]`, or AX = 0 if it may run. For `ds:[0x3C5A]` in `2..10`,
dispatches via the CS jump table at `SEG_28FF:0x3A74`:
- `0x3A47` -> returns 1 (blocked)
- `0x3A4C` -> if `ds:[0x3C5E] == 5` returns 1; else copies `ds:[0x3C5E]` into
  `ds:[0x3C5A]`, recurses, copies `ds:[0x3C5A]` back into `ds:[0x3C5E]`, and
  returns the recursive result
- `0x3A6E` -> returns 0 (allowed)
- other -> `recomp_dispatch(SEG_28FF, target)`

The unreachable jump-table bytes after `retf` are kept only in the commented
lifted copy.

## Test

`src/recomp/fn_2CA18_test.c`, 4000 cases: `fn_031FF` is a recording stub.
Populates `SEG_28FF:0x3A74` with the three valid targets (and occasional unknown
target for default dispatch) with only slot 5 mapping to `0x3A4C` so recursion
terminates cleanly. Stack at `8000:F000`. Full CPU (including flags), full
memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

`quarter_end_blocked_in_view`, inferred from behavior and caller
`run_view_event_loop`. `fn_2CA18` stays as a one-line shim in
`quarter_end_blocked_in_view.c`.
