# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_0A379 draw_hline

| | |
|---|---|
| Functions | `fn_0A379` `0x0A379`, named `draw_hline` |
| File | `src/recomp/draw_hline.c` |
| Status | `named` |
| Test | `fn_0A379_test`, 302 cases, in `make test` |
| Docs | `docs/examples/fn_0A379.md` |

Paints a horizontal span. The two x endpoints are ordered unsigned, and
the inclusive span is (higher - lower) + 1 in 16 bits, so 0 and 0xFFFF
draw nothing. A segment argument of 0 selects the screen: ES is the
first window segment at cs:[0x2E], and the offset is the lower x plus
the low 16 bits of y * 0x140. The span is rep stosb of the color's low
byte. A nonzero segment selects a bitmap. The word at the far pointer
is the stride. If y * stride has a nonzero high word, ES gains 0x1000
once. The low word is paragraph-normalized, then the lower x plus the
pointer offset is added to the nibble without a second normalize. An
odd span writes one leading byte, then the remaining pairs are rep
stosw. stosb and stosw honor DF. 0x140 was not widened. The image has
one copy of these 165 bytes. fn_0F7A8 and fn_0F905 are the two callers.
Each drops the six argument words and does not read a register.

Deviations: none. The opening mov ds/es, 0x3020 is omitted because both
segments are overwritten before any load or store, and the full memory
compare matched. An unreachable nop between the high-word test and the
ES bump is omitted; both branches jump over it.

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
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
  The first Next-40 row with no branch is `0x0995A` (order 24).
