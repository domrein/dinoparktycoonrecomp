# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0FDC1 clip_screen_rect

| | |
|---|---|
| Functions | `fn_0FDC1` `0x0FDC1`, named `clip_screen_rect` |
| File | `src/recomp/clip_screen_rect.c` |
| Status | `named` |
| Test | `fn_0FDC1_test`, 8094 cases, in `make test` |
| Docs | `docs/examples/fn_0FDC1.md` |

No direct callers. Rejects y signed-above 199 or x signed-above 319, and
trims height to 200-y and width to 320-x. Then calls ds:[0xA29E],
ds:[0xA2A2], or ds:[0xA2B2]. The 199/319 and 200/320 pairs are unchanged.
The stack check is unchanged.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`. Opening them
  needs `gh` auth. This slice is branched from main, so the ledger here
  still lists those three widescreen rows first.
- Next unstarted row in that order is `fn_0A34C` (25 insns, rank 6, no
  direct callers). Rank 5 `fn_17C46` is deeper and is not the next row.
  A widescreen behavior change still stops for Paul.
