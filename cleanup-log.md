# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0B099 set_plane_stride

| | |
|---|---|
| Functions | `fn_0B099` `0x0B099`, named `set_plane_stride` |
| File | `src/recomp/set_plane_stride.c` |
| Status | `named` |
| Test | `fn_0B099_test`, 6160 cases, in `make test` |
| Docs | `docs/examples/fn_0B099.md` |

Leaf. Stores the width argument at cs:[0x2C], shifted right by 2 when
ds:[0xA27E] is nonzero. 56 call sites, all `add sp, 2` next. Seven of
them write AL and push AX, so AX stays the stride. The formula is
unchanged.

Deviations: none.

### Open questions

- The host re-check slices are still unmerged, each on its own branch:
  `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows.
- Next lifted leaf on the widescreen list is `fn_09429` (rank 2). It
  writes the same stride and programs the CRTC, so it is a separate
  slice. A widescreen behavior change still stops for Paul.
