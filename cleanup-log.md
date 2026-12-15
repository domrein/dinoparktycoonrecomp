# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0A1C5 clear_vga_rows

| | |
|---|---|
| Functions | `fn_0A1C5` `0x0A1C5`, named `clear_vga_rows` |
| File | `src/recomp/clear_vga_rows.c` |
| Status | `named` |
| Test | `fn_0A1C5_test`, 347 cases, in `make test` |
| Docs | `docs/examples/fn_0A1C5.md` |

Clears an inclusive row span in segment 0xA000. The word count is the low
16 bits of cs:[0x2C] times the span, shifted right by one. The start offset
is the low 16 bits of the stride times the signed-lower row. 0xA000 and the
stride were not changed. The image's jl lands on a nop before the xchg;
the nop changes nothing, so the cleaned body swaps directly. The image has
one copy of these 66 bytes.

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
  `decomp/fn_18E2B`. Opening them needs `gh` auth. This slice is branched
  from main, so it does not contain those ledger rows. On this branch the
  ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_092F8`
  (order 14, 36 insns, 0 callers, widescreen A, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
