# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — checkbox host re-check

| | |
|---|---|
| Function | `checkbox` `0x115FC` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `checkbox_test`, 82 cases, in `make test` |
| Docs | `docs/examples/checkbox.md` |

Proved against the lifted body from `84ae21e^`: the control record, the
hit rectangle, the glyph id, AX:DX, and SP match. Callers are
`set_control`, `fn_135BA`, and `run_dialog`'s paint loop. Each adds
0xA to SP. `set_control` and `fn_135BA` keep AX:DX, which is 0.

Deviations: the high byte of two arguments whose callees load a byte,
ES, and auxiliary carry. No caller reads those.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`, `fn_02A04`,
  `fn_02A35`, `fn_02FA6`, `fn_05BE8`). One dialog entry remains:
  `run_dialog`.
