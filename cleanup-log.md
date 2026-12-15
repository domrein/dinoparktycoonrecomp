# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-15 — fn_0FD31 clear_fullscreen

| | |
|---|---|
| Functions | `fn_0FD31` `0x0FD31`, named `clear_fullscreen` |
| File | `src/recomp/clear_fullscreen.c` |
| Status | `named` |
| Test | `fn_0FD31_test`, 245 cases, in `make test` |
| Docs | `docs/examples/fn_0FD31.md` |

Clears rows 0 through 0xC7 through slot ds:[0xA296]. When ds:[0xA27E] is
nonzero it stores 0 at ds:[0x4292] and calls that slot for windows 0, 1,
and 2. When the mode word is zero it calls the slot once for window 0,
then calls slot ds:[0xA292] with the far pointer at ds:[0xA0C3]/ds:[0xA0C5]
and the words 0 and 0xC7, and again with ds:[0xA0BF]/ds:[0xA0C1] when those
two words are not both zero. 0xC7 was not widened. The image has one copy
of these 144 bytes. fn_0CCD7 and fn_0CDDB are the direct callers. What
ds:[0xA292] does is still unnamed.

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
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first. The first Next-40 row with no branch is `0x0920E`.
