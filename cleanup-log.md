# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_09A10 copy_wide_to_mode_x

| | |
|---|---|
| Functions | `fn_09A10` `0x09A10`, named `copy_wide_to_mode_x` |
| File | `src/recomp/copy_wide_to_mode_x.c` |
| Status | `named` |
| Test | `fn_09A10_test`, 406 cases, in `make test` |
| Docs | `docs/examples/fn_09A10.md` |

Copies rows from window 2 into a destination window. Source rows step
by cs:[0x2C]. The high half of source y times that stride is added to
the source segment, and a carry on a later row add bumps DS by 0x1000.
Destination rows step by the fixed 0x50. The height stored at
cs:[0x1E] is replaced with 0xC8 minus dest y when the signed sum of
height and dest y is greater than 0xC8. Width >> 2 is stored at
cs:[0x1C]. A height of 0 does not terminate. DF is honored. 0xC8,
0x50, 0x1000, and the stride were not changed. The image has one copy
of these 187 bytes. fn_10176 is the one caller. It sets the stride
from 0x280 first, drops the seven argument words, and does not read a
register.

Deviations: none. The opening mov ds/es, 0x3020 is omitted because both
segments are overwritten before any load or store, and the full memory
compare matched.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`,
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`, `decomp/fn_0A379`,
  `decomp/fn_0995A`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On
  this branch the ledger still lists those functions first. The first
  Next-40 row with no branch is `0x09570` (order 26).
