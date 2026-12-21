# fn_0C2C3 — clear_dirty_map (inferred)

Linear address 0x0C2C3.

## Behavior

Far, entry 0B29:1033. Argument: map number [bp+6].

Clears one 40-by-13 dirty-tile map to 0: fn_05000(ds:0x91DB + map * 0x208, 0, 0x208) (memset). Callers clear both maps when a view is entered.

The lifted body continues after the retf with mark_all_dirty_tiles (fn_0C2EF), a separate dispatch entry; it stays only in the commented lifted copy.

## Test

src/recomp/fn_0C2C3_test.c, 4000 cases. fn_031FF and fn_05000 are recording stubs. The map argument is 0, 1 or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none (unreachable fn_0C2EF copy after the retf kept only in the commented lifted copy)

## Name

clear_dirty_map, inferred from behavior. fn_0C2C3 stays as a one-line shim in clear_dirty_map.c.
