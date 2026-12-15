# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_27075 sync_park_scroll

| | |
|---|---|
| Functions | `fn_27075` `0x27075`, named `sync_park_scroll` |
| File | `src/recomp/sync_park_scroll.c` |
| Status | `named` |
| Test | `fn_27075_test`, 555 cases, in `make test` |
| Docs | `docs/examples/fn_27075.md` |

When ds:[0xBB3E] is 0xFFFF, DG_SCROLL and the mirror at ds:0x3C58 become
0x140. Any other selector leaves DG_SCROLL alone, and the mirror is loaded
from it either way. ds:[0xA8B8] is set to 1 and AX is cleared. 0x140 was
not widened. The image has one copy of these 42 bytes. The lift had pasted
them again after fn_26E05's real retf; that paste is dropped. fn_26C68
still has a similar unreachable paste, and this slice does not rewrite it.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_18952`
  (order 10, 15 insns, 0 callers, widescreen D, not top 10). Widescreen
  rank 5, `fn_17C46`, is still lifted at depth 11, so the depth-first
  order reaches `fn_18952` first. It is a separate slice, branched from
  main. A widescreen behavior change still stops for Paul.
