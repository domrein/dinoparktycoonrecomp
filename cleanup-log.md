# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_02FA6 host re-check

| | |
|---|---|
| Function | `fn_02FA6` `0x02FA6` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_02FA6_test`, 3 cases, in `make test` |
| Docs | `docs/examples/fn_02FA6.md` |

Proved against the image bytes at linear `0x2FA6` and the lifted tail in
`recomp_002.c`. The image builds argc/argv, restores DS/SI/DI, and jumps
to the return address it popped. The host drops the near frame and leaves
argc/argv at 0. The `_INIT_` walker pops ES next. main walks argv from
index 1, so argc 0 and argc 1 both skip that loop.

Deviations: no argv build, SP stays at entry+2, no jump to the saved IP,
DF, ES, `cs:[0x2FA4]`, and AX. The host body was not changed.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. `fn_05BE8` is re-checked on
  `decomp/fn_05BE8`. `fn_00419` and `fn_005E0` are re-checked on
  `decomp/fn_00419`. Two are still in `dino_impl.c` (`fn_02A04`,
  `fn_02A35`). Those two build an `int` instruction on the stack.
