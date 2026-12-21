# fn_0EEDB — rotate_palette_ranges (inferred)

Linear address 0x0EEDB.

## Behavior

Far, entry 0D88:165B. Arguments: direction, first, last, then more (first, last) pairs ended by 0xFFFF. SI and DI saved.

Unless byte ds:[0x3DF2] (palette faded out) is set, rotates each palette range of ds:0x9DBF by one entry: direction 1 moves entries up and wraps last to first; otherwise moves entries down and wraps first to last. Each range is uploaded with set_palette_range(ds:0x9DBF, first, last).

## Test

src/recomp/fn_0EEDB_test.c, 4000 cases. Direction 1 or not; 1..4 ranges, small or reversed; sometimes the first index is 0xFFFF. fn_031FF, fn_04FB8 and fn_101F0 stubbed. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

rotate_palette_ranges, inferred from behavior. fn_0EEDB stays as a one-line shim in rotate_palette_ranges.c.
