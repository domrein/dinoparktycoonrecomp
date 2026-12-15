# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_09078 set_mode_x

| | |
|---|---|
| Functions | `fn_09078` `0x09078`, named `set_mode_x` |
| File | `src/recomp/set_mode_x.c` |
| Status | `named` |
| Test | `fn_09078_test`, 1020 cases, in `make test` |
| Docs | `docs/examples/fn_09078.md` |

Sets BIOS mode 13h, then masks the sequencer, graphics controller, and CRTC
in the image's order, then clears 64K at A000:0. The port masks were not
changed. `mov dx, 0x3C4` / `mov ah, 0x0F` / `mov al, 2` stay dead: `mov ax,
0xA000` overwrites them, and they were not turned into a map-mask write.
The image has one copy. The lifter pasted it after `fn_08FB5`'s `retf`;
that unreachable tail is deleted. `fn_090C9`'s paste of `fn_090E4` is a
different function and was left alone.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_0A4C0` (order 7 here, 78 insns, 1 caller, rank 9). It is a separate
  slice, branched from main. A widescreen behavior change still stops
  for Paul.
