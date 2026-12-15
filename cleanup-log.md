# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — fn_0A172 mode_x_getpixel

| | |
|---|---|
| Functions | `fn_0A172` `0x0A172`, named `mode_x_getpixel` |
| File | `src/recomp/mode_x_getpixel.c` |
| Status | `named` |
| Test | `fn_0A172_test`, 2540 cases, in `make test` |
| Docs | `docs/examples/fn_0A172.md` |

Reads one Mode X pixel. The offset is the low 16 bits of (x >> 2) plus
y times cs:[0x2C]. The window segment is cs:[(index << 1) + 0x2E]. The
read-map select is x & 3. Graphics-controller index 5 is read from port
0x3CF and written back with mask 0xF4. 0x3CE, the mask, the shift, and
the stride were not changed. fn_0F033 stores 091D:0FA2 at ds:[0xA28A].
The image has one copy of these 83 bytes.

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
  `decomp/fn_0933A`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On this
  branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_096C6`
  (order 17, 52 insns, 0 callers, widescreen A, not top 10, port or
  interrupt). It is a separate slice, branched from main. A widescreen
  behavior change still stops for Paul.
