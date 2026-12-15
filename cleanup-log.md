# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0A4C0 linear_vline

| | |
|---|---|
| Functions | `fn_0A4C0` `0x0A4C0`, named `linear_vline` |
| File | `src/recomp/linear_vline.c` |
| Status | `named` |
| Test | `fn_0A4C0_test`, 1761 cases, in `make test` |
| Docs | `docs/examples/fn_0A4C0.md` |

Draws a vertical stosb run. The length is the unsigned distance between the
two Y words, plus one; a wrapped length of 0 makes `loop` run 65536 times.
Segment 0 starts at the lower Y and steps 0x140 (stosb plus 0x13F), with ES
from the first word of cs:[0x2E]. A nonzero segment is a bitmap: the width
word is at the far pointer, the anchor Y is bp+0xC even when that is the
higher Y, and a nonzero high word of Y * width adds 0x1000 to ES once.
Those steps were not widened. The image's mov ax,0x3020 / mov ds / mov es
are omitted; nothing reads DS after them and both paths overwrite ES.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`. Opening them needs `gh` auth. This slice is branched
  from main, so it does not contain those ledger rows. On this branch the
  ledger still lists those functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_0C434` (order 8 here, 78 insns, 7 callers, rank 10). It is a separate
  slice, branched from main. A widescreen behavior change still stops
  for Paul.
