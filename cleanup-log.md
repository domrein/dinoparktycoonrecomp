# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — run_dialog host re-check

| | |
|---|---|
| Function | `run_dialog` `0x129CD` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `run_dialog_test`, 57 cases, in `make test` |
| Docs | `docs/examples/run_dialog.md` |

Proved against the lifted body from `8e6e77b^`: the dialog record, the
installed far pointers, AX, DX, and SP match. Callers are `fn_0D1FE`,
`fn_130A0`, `fn_13336`, and `fn_29A05`. Each adds 4 to SP and reads AX.
`fn_13638` is one call; the test stub writes `ds:DG_RESULT` and both
sides return that word in AX.

Deviations: the high byte of the title argument whose callee loads a
byte, ES on the paths that skip the control loop, and auxiliary carry.
No caller reads those.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. Six are in
  `dino_impl.c` (`fn_00419`, `fn_005E0`, `fn_02A04`, `fn_02A35`,
  `fn_02FA6`, `fn_05BE8`) and were never lifted.
