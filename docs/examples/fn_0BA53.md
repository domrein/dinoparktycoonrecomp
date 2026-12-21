# fn_0BA53 — update_hotspot (inferred)

Linear address 0x0BA53.

## Behavior

Far, entry 0B29:07C3. Arguments: id [bp+6], x [bp+8], y [bp+0xA], enabled [bp+0xC]; 0xFFFF = unchanged. Local far pointer at [bp-4]. SI, DI saved.

Finds the record with the id via fn_0BACC (find_object_by_id). If found: x != 0xFFFF moves it horizontally keeping the width (x2 += x - x1, x1 = x); y != 0xFFFF moves it vertically keeping the height; enabled != 0xFFFF sets +0xE.

## Test

src/recomp/fn_0BA53_test.c, 4000 cases. fn_031FF is a recording stub. fn_0BACC returns ds:0x1000, or 0:0 a quarter of the time. x, y and enabled are 0xFFFF a third of the time. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

update_hotspot, inferred from behavior. fn_0BA53 stays as a one-line shim in update_hotspot.c.
