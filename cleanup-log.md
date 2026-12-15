# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — set_control host re-check

| | |
|---|---|
| Function | `set_control` `0x13712` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `set_control_test`, 90 cases, in `make test` |
| Docs | `docs/examples/set_control.md` |

Proved against the lifted body from `b14e380^`: the handler pointer, its
five argument words, AX:DX, and SP match. Thirteen callers, eight in
`fn_0CFCC` and five in `fn_2954F`. Each adds 6 to SP and does not read
the flags.

Deviation: auxiliary carry. The bytes after the `retf` are the next
routine (`fn_13780` is the next split); they never run.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`,
  `fn_02A04`, `fn_02A35`, `fn_02FA6`, `fn_05BE8`). Two dialog entries
  remain: `checkbox` and `run_dialog`.
