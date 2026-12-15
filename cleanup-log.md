# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_09429 set_virtual_width

| | |
|---|---|
| Functions | `fn_09429` `0x09429`, named `set_virtual_width` |
| File | `src/recomp/set_virtual_width.c` |
| Status | `named` |
| Test | `fn_09429_test`, 5360 cases, in `make test` |
| Docs | `docs/examples/fn_09429.md` |

Leaf. Always stores width >> 2 at cs:[0x2C] and programs CRTC register
0x13 with the low byte of width >> 3. Height 0, which is what all four
callers pass, skips the line-compare and attribute-controller block.
Then it fills five words at cs:[0x2E]: four window segments and 0xA000.
The stride, CRTC offset, and window-table formula are unchanged.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows.
- On this branch the ledger still lists `fn_0B099` first, because that
  slice lives on `decomp/fn_0B099` and is not merged. The next unstarted
  widescreen leaf is `fn_0765B` (order 2 here, 15 insns, 5 callers). It
  is a separate slice. A widescreen behavior change still stops for Paul.
