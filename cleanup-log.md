# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_09626 host re-check

| | |
|---|---|
| Function | `fn_09626` `0x09626`, Mode X vertical line |
| File | `src/recomp/vline.c` |
| Status | `cleaned-verified` (still address-named) |
| Test | `fn_09626_test`, 220 cases, in `make test` |
| Docs | `docs/examples/fn_09626.md` |

Proved against the lifted body removed in `af0da27`: pixels, the port
sequence, `cs:[0xA]`, and SP match when the top is positive and the span
is not empty. The only caller is `fn_0F7E9` through `ds:[0xA254]`. It
keeps SI, DI, BP, and DS, then adds 10 to SP.

Deviations, each in the docs page: a negative top is clipped; a
zero-length span draws nothing; the Y argument slots are not reordered;
AX, BX, CX, DX, and the flags are left alone. No behavior change. The
clip has been the host behavior since `af0da27`.

### Open questions

- Fourteen `host-recheck` rows remain. Five are the longmath entries
  (`fn_0163F`, `fn_01AE8`, `fn_0172F`, `fn_01736`, `fn_0173E`), re-checked
  on `decomp/longmath`. Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`,
  `fn_02A04`, `fn_02A35`, `fn_02FA6`, `fn_05BE8`). Three are in `dialog.c`
  (`checkbox`, `run_dialog`, `set_control`).
