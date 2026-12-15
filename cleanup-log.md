# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_05BE8 host re-check

| | |
|---|---|
| Function | `fn_05BE8` `0x05BE8` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_05BE8_test`, 18 cases, in `make test` |
| Docs | `docs/examples/fn_05BE8.md` |

Proved against the 34 image bytes: the host writes the formatted
destination and returns its length in AX, and SP comes back at entry+4.
Fifty-two callers add the argument bytes to SP and read that buffer.
The image stores a NUL and near-calls `fn_01DBD`, which the test stubs.

Deviations: formatting is done in this function instead of calling
`fn_01DBD`, and ES is left as the caller had it. No caller reads ES.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. Five are still in `dino_impl.c`
  (`fn_00419`, `fn_005E0`, `fn_02A04`, `fn_02A35`, `fn_02FA6`). `fn_02A04`
  and `fn_02A35` build an `int` instruction on the stack.
