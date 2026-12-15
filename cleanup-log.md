# Cleanup log

One entry per merged slice. The newest entry is first. How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — longmath host re-check

| | |
|---|---|
| Functions | `fn_0163F` `0x0163F`, `fn_01AE8` `0x01AE8`, `fn_0172F` `0x0172F`, `fn_01736` `0x01736`, `fn_0173E` `0x0173E` |
| File | `src/recomp/longmath.c` |
| Status | `cleaned-verified` (still address-named) |
| Test | `longmath_fidelity_test`, 66000 cases, in `make test` |
| Docs | `docs/examples/longmath.md` |

Proved against the lifted multiply (removed in `e370d81`) and the common
divide body at `0x1749` (still in `recomp_001.c` after `fn_0171B`'s
`retf`): callers' DX:AX and SP match, and SI, DI, BP stay. 187 direct
callers. The addresses are not literals anywhere except the dispatch
table.

Deviations, each in the docs page: multiply CX and flags; divide BX and
flags; a zero divisor returns 0; the signed quotient `0x80000000 / -1`
returns 0.

### Open questions

- The unsigned remainder at `0x1743` (selector 3) still has no caller.
- Ten `host-recheck` rows remain: `fn_00419`, `fn_005E0`, `fn_02A04`,
  `fn_02A35`, `fn_02FA6`, `fn_05BE8` in `dino_impl.c`; `fn_09626` in
  `vline.c`; `checkbox`, `run_dialog`, `set_control` in `dialog.c`.
