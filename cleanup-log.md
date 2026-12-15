# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0765B set_cursor_rect

| | |
|---|---|
| Functions | `fn_0765B` `0x0765B`, named `set_cursor_rect` |
| File | `src/recomp/set_cursor_rect.c` |
| Status | `named` |
| Test | `fn_0765B_test`, 5888 cases, in `make test` |
| Docs | `docs/examples/fn_0765B.md` |

Leaf apart from the stack check. Stores four argument words as the cursor
rectangle at ds:0x7BC6, ds:0x7BC8, ds:0x7BCA, and ds:0x7BCC. The stack
check (`cmp ds:[0x3DE4], sp` / `ja` / far call `fn_031FF`) is unchanged.
The 320, 200, and 0x145 values stay at the five call sites.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`, `decomp/fn_09429`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists `fn_0B099` and `fn_09429`
  first for that reason.
- Next unstarted widescreen leaf is `fn_0FDC1` (order 3 here, 128 insns,
  rank 4, zero direct callers). It is a separate slice. A widescreen
  behavior change still stops for Paul.
