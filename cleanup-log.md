# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_096C6 clear_mode_x_rows

| | |
|---|---|
| Functions | `fn_096C6` `0x096C6`, named `clear_mode_x_rows` |
| File | `src/recomp/clear_mode_x_rows.c` |
| Status | `named` |
| Test | `fn_096C6_test`, 740 cases, in `make test` |
| Docs | `docs/examples/fn_096C6.md` |

Clears an inclusive row span in the window segment. The byte count is the
low 16 bits of cs:[0x2C] times the span. The start offset is the low 16
bits of the stride times the signed-lower row. Graphics-controller index 5
is read from port 0x3CF and written back with mask 0xFC. The map mask is
0x0F02 and the bit mask is 0xFF08. Those words and the stride were not
changed. The image's jl lands on a nop before the xchg; the nop changes
nothing, so the cleaned body swaps directly. fn_0F033 stores 091D:04F6 at
ds:[0xA296]. The image has one copy of these 99 bytes.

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
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_0FD31`
  (order 18, 57 insns, 2 callers, widescreen C, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
