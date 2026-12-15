# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_0995A copy_mode_x_rect

| | |
|---|---|
| Functions | `fn_0995A` `0x0995A`, named `copy_mode_x_rect` |
| File | `src/recomp/copy_mode_x_rect.c` |
| Status | `named` |
| Test | `fn_0995A_test`, 806 cases, in `make test` |
| Docs | `docs/examples/fn_0995A.md` |

Copies a rectangle between two Mode X window segments. Both segments
come from cs:[(window << 1) + 0x2E]. Each offset is the low 16 bits of
y * cs:[0x2C] plus x shifted right twice. The stride is copied to
cs:[0x2A], width >> 2 to cs:[0x1C], and the row count to cs:[0x1E].
Before the copy, port 0x3C4 is written with 0x0F02 and graphics
controller index 5 is read, masked with 0xFC, and ORed with 1. Bit 0
of the mode word selects one packed rep movsb of row_count * stride.
Clear, which is what fn_0FDC1 pushes, copies width >> 2 bytes per row
and then skips the stride gap. A row count of 0 on that path does not
terminate. DF is honored. The stride was not rewritten. The image has
one copy of these 182 bytes. fn_0F033 and fn_0F0C5 install 091D:078A
at ds:[0xA29E] when ds:[0x3C4A] is 4. fn_0FDC1 is the slot caller. It
drops the nine argument words and does not read a register.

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
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`, `decomp/fn_0A379`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists
  those functions first. The first Next-40 row with no branch is
  `0x09A10` (order 25).
