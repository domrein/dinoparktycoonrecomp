# fn_0BACC — find_object_by_id (inferred)

Linear address 0x0BACC.

## Behavior

Far. One word argument: object id.

Scans the 16-byte object records at ds:0x95FD (ds:[0x3C54] entries, signed) for an id
word at +8 equal to the argument; returns DX:AX = ds:record, or 0:0 if none.

## Test

src/recomp/fn_0BACC_test.c, 4000 cases. fn_031FF is the harness stub; counts 0..8, negative and random; ids random with a planted match on half the cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

unreachable reset_object_tables (fn_0BB0B) after the last retf kept only in the commented lifted copy

## Name

find_object_by_id, inferred from behavior. fn_0BACC stays as a one-line shim in find_object_by_id.c.
