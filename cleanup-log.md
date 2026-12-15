# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_09283 copy_vga_to_window

| | |
|---|---|
| Functions | `fn_09283` `0x09283`, named `copy_vga_to_window` |
| File | `src/recomp/copy_vga_to_window.c` |
| Status | `named` |
| Test | `fn_09283_test`, 1737 cases, in `make test` |
| Docs | `docs/examples/fn_09283.md` |

Copies packed bytes from segment 0xA000 into a window. The destination
segment is cs:[(window index << 1) + 0x2E]. The destination offset is the
low 16 bits of y * cs:[0x2C] plus x >> 2. Each row copies the width, plus
4 when the low two bits are set, then shifted right by 2. Source rows at
0xA000 are packed. Sequencer port 0x3C4 is written with 0x0F02. The
graphics controller byte is masked with 0xFC and then ORed with 1.
0xA000, the stride, 0x0F02, and that mask were not changed. The image has
one copy of these 117 bytes, immediately after fn_0920E's retf. Cursor
save calls slot ds:[0xA2C2].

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
  `decomp/fn_0FD31`, `decomp/fn_0920E`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first. The
  first Next-40 row with no branch is `0x0A2D2` (order 21).
