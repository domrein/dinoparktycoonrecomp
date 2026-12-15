# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_18C2B place_title_logo_slide

| | |
|---|---|
| Functions | `fn_18C2B` `0x18C2B`, named `place_title_logo_slide` |
| File | `src/recomp/place_title_logo_slide.c` |
| Status | `named` |
| Test | `fn_18C2B_test`, 179 cases, in `make test` |
| Docs | `docs/examples/fn_18C2B.md` |

Logo x at ds:[0xBA4C] is 0xA0 minus half the font width word. Logo y at
ds:[0xBA4E] is the constant 0x34, not 0x64 - h/2. The slide word
ds:[0x5850] is then set to 0x2. ds:[0xBB1A] becomes 0 and ds:[0xBB42]
becomes 0x1E. 0xA0, 0x34, 0x2, and 0x1E were not changed. The image has
one copy of these 56 bytes. The lift had pasted them again after
fn_18B26's real retf; that paste is dropped. fn_18952 and fn_18E2B are
the same shape with different constants, and this slice does not rewrite
them.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_18E2B`
  (order 12, 16 insns, 0 callers, widescreen D, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
