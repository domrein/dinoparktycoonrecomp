# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0A34C linear_getpixel

| | |
|---|---|
| Functions | `fn_0A34C` `0x0A34C`, named `linear_getpixel` |
| File | `src/recomp/linear_getpixel.c` |
| Status | `named` |
| Test | `fn_0A34C_test`, 2504 cases, in `make test` |
| Docs | `docs/examples/fn_0A34C.md` |

No direct caller. Returns the byte at A000:(y * 0x140 + x), zero-extended
in AX. Only the low 16 bits of the multiply are added to x. The stride
is the immediate 0x140, not cs:[0x2C], and that formula was not changed.
The image loads DS and ES with 0x3020 and replaces both before any read;
those two moves are omitted. Exit state matches the lift.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists `fn_0B099`, `fn_09429`,
  `fn_0765B`, and `fn_0FDC1` first for that reason.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_06A12` (order 5 here, 43 insns, 12 callers, rank 7). It is a
  separate slice. A widescreen behavior change still stops for Paul.
