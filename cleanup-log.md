# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_00419 and fn_005E0 host re-check

| | |
|---|---|
| Function | `fn_00419` `0x00419`, `fn_005E0` `0x005E0` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_00419_test`, 10 cases, in `make test` |
| Docs | `docs/examples/fn_00419.md` |

Proved against the 176 image bytes. Both loaders share one control flow.
`fn_0881A` adds 4 to SP and branches on AX. On the path where the image
returns 1, the host does too. The host also returns 1 where the image
returns 0, and it does not load the COM driver.

Deviations: no load (`fn_00903`, the driver entry, `fn_08671`); AX is 1
on the image's failure paths; DX is 0; DF is left alone; the cs slots
stay at their image initial values, so the unloaders skip.

### Open questions

- Thirteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. `fn_05BE8` is re-checked on
  `decomp/fn_05BE8`. Three are still in `dino_impl.c` (`fn_02FA6`,
  `fn_02A04`, `fn_02A35`). `fn_02A04` and `fn_02A35` build an `int`
  instruction on the stack.
