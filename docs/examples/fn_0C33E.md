# fn_0C33E — mark_dirty_rect_both (inferred)

Linear address 0x0C33E.

## Behavior

Far, entry 0B29:10AE. Arguments: x1 [bp+6], y1 [bp+8], x2 [bp+0xA], y2 [bp+0xC]. SI, DI saved.

Marks a rectangle dirty in both 40-by-13 dirty-tile maps: fn_0C434(x1, y1, x2, y2) for the map selected by byte ds:[0x4292], flips the select byte (neg / sbb ax, ax / inc ax), calls fn_0C434 again for the other map, and flips the select byte back.

Widescreen: no screen constant in this body.

## Test

src/recomp/fn_0C33E_test.c, 4000 cases. fn_031FF (stack check) and fn_0C434 are recording stubs. Byte ds:[0x4292] is 0, 1 or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

mark_dirty_rect_both, inferred from behavior. fn_0C33E stays as a one-line shim in mark_dirty_rect_both.c.
