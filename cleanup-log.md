# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_06A12 restore_cursor

| | |
|---|---|
| Functions | `fn_06A12` `0x06A12`, named `restore_cursor` |
| File | `src/recomp/restore_cursor.c` |
| Status | `named` |
| Test | `fn_06A12_test`, 2320 cases, in `make test` |
| Docs | `docs/examples/fn_06A12.md` |

Clears ds:0xAF when a cursor background is waiting and blits the
rectangle fn_06939 saved at ds:0xA9, ds:0xAB, and ds:0xAD. The height
byte ds:0x7BC3 is clipped with `cmp ax, 0xC8` / `jle`; a signed sum
above 200 becomes `0xC8 - y`. That bound was not changed. Mode nonzero
calls ds:[0xA2C2] with width+3. Mode 0 calls ds:[0xA248].

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_09078` (order 6 here, 50 insns, 2 callers, rank 8, port I/O).
  It is a separate slice. A widescreen behavior change still stops
  for Paul.
