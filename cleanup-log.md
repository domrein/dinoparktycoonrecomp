# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0933A copy_rows_to_vga

| | |
|---|---|
| Functions | `fn_0933A` `0x0933A`, named `copy_rows_to_vga` |
| File | `src/recomp/copy_rows_to_vga.c` |
| Status | `named` |
| Test | `fn_0933A_test`, 1107 cases, in `make test` |
| Docs | `docs/examples/fn_0933A.md` |

Copies bytes-per-row spans into segment 0xA000. The destination starts at
the low 16 bits of cs:[0x2C] times the row, plus x, and advances by that
stride each row. The source far pointer is packed. 0xA000 and the stride
were not changed. A row count of 0 does not terminate: dec bx wraps and
jne is taken. The image has one copy of these 66 bytes.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_0A172`
  (order 16, 42 insns, 0 callers, widescreen A, not top 10, port or
  interrupt). It is a separate slice, branched from main. A widescreen
  behavior change still stops for Paul.
