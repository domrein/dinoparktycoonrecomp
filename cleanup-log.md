# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_02A04 and fn_02A35 host re-check

| | |
|---|---|
| Functions | `fn_02A04` `0x02A04`, `fn_02A35` `0x02A35` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_02A04_test`, 5 cases, in `make test` |
| Docs | `docs/examples/fn_02A04.md` |

Proved against the image. `int86x` writes `push bp / int nn / pop bp / retf`
on the stack and far-calls it. The test executes that stub. The output
register block matches the host, which calls `int_handler` directly.
On carry the image calls `fn_0190B` and the host does not. Callers read
the output block after `add sp`.

Deviations: no stack stub, no carry errno, ES restored, SI, DI, BP, and
flags. The host body was not changed. No caller passes int 25h or 26h.

### Open questions

- Thirteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. `fn_05BE8` is re-checked on
  `decomp/fn_05BE8`. `fn_00419` and `fn_005E0` are re-checked on
  `decomp/fn_00419`. `fn_02FA6` is re-checked on `decomp/fn_02FA6`.
  Once those land, the host re-check list is done. Next are the lifted
  leaves, widescreen-relevant first.
