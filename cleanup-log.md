# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_0A2D2 linear_blit

| | |
|---|---|
| Functions | `fn_0A2D2` `0x0A2D2`, named `linear_blit` |
| File | `src/recomp/linear_blit.c` |
| Status | `named` |
| Test | `fn_0A2D2_test`, 780 cases, in `make test` |
| Docs | `docs/examples/fn_0A2D2.md` |

Copies bitmap rows into segment 0xA000. The word at the source far
pointer is the stride. The copy starts 4 bytes past that pointer, plus
the x byte offset, plus the source row times the stride. A carry out of
that 16-bit add is dropped, then the pointer is normalized to a paragraph.
The destination offset is y shifted left six times, plus y with its bytes
swapped, plus x. When y is below 256 that is y * 0x140. Each row copies
the width shifted right by 1 as words, so an odd width drops its last
byte. The next destination row advances by 0x140 minus the width. 0x140
and 0xA000 were not changed. The image has one copy of these 122 bytes.
No direct caller and no far call of 091D:1102 were found.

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
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first. The first Next-40 row with no branch is `0x0A41E`
  (order 22).
