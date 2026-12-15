# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_18E2B place_centered_text

| | |
|---|---|
| Functions | `fn_18E2B` `0x18E2B`, named `place_centered_text` |
| File | `src/recomp/place_centered_text.c` |
| Status | `named` |
| Test | `fn_18E2B_test`, 195 cases, in `make test` |
| Docs | `docs/examples/fn_18E2B.md` |

Centered text x at ds:[0xBE54] is (0x140 - font width) >> 1. That value is
also copied to the slide word ds:[0x5850]. ds:[0xBB42] becomes 0x168,
ds:[0xBA92] becomes 0, ds:[0xBE52] becomes 0x32, ds:[0xBE58] becomes
0xFFFF, and ds:[0xBE4E] becomes 0. 0x140 was not widened. fn_19224 stores
the entry as the far pointer 17E5:0FDB at ds:[0x97F1]:ds:[0x97EF]. The
image has one copy of these 62 bytes. The lift had pasted them again after
fn_18D26's real retf; that paste is dropped. fn_18E69 and fn_19224 are
not rewritten.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_0A1C5`
  (order 13, 35 insns, 0 callers, widescreen A, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
