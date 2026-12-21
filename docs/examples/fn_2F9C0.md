# fn_2F9C0 — find_free_table_slot (inferred)

Linear address 0x2F9C0.

## Behavior

Near (ret), entry 2EE1:0CB0. Argument: BX = descriptor in DS. ES and SI saved. No stack check.

Descriptor: +0xA limit offset, +0xC free-slot count, +0xE segment of a word slot table. Scans words from offset 0 by 2 until a 0xFFFF (free) slot or SI reaches the limit; DX = SI; decrements the free-slot count. Callers fn_2FA5B, fn_2FB9B and neighbours store into the slot.

Widescreen: none.

## Test

src/recomp/fn_2F9C0_test.c, 4000 cases. No callees. Limit 0, 2, small even, odd or random; free slots placed at random positions or absent. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

find_free_table_slot, inferred from behavior. fn_2F9C0 stays as a one-line shim in find_free_table_slot.c.
