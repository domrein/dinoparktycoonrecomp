# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0C434 mark_dirty_tiles

| | |
|---|---|
| Functions | `fn_0C434` `0x0C434`, named `mark_dirty_tiles` |
| File | `src/recomp/mark_dirty_tiles.c` |
| Status | `named` |
| Test | `fn_0C434_test`, 1498 cases, in `make test` |
| Docs | `docs/examples/fn_0C434.md` |

Marks dirty tiles for a rectangle. The end column and end row are an
arithmetic shift by 4 of (edge + size + 15), taken before that edge is
clamped. A signed edge <= 0 is written back as 0. The rectangle is
rejected when the clamped x is signed >= 0x280 or the clamped y is signed
>= 0xC8. Columns stop at 40 and rows at 13. ds:[0x4292] selects which of
the two 0x208-byte maps at ds:0x91DB and ds:0x93E3 receives the 1s.
0x280, 0xC8, 0x28, and 0xD were not widened.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_27075`
  (order 9, 13 insns, 0 callers, widescreen B, not top 10). Widescreen
  rank 5, `fn_17C46`, is still lifted at depth 11, so the depth-first
  order reaches `fn_27075` first. It is a separate slice, branched from
  main. A widescreen behavior change still stops for Paul.
