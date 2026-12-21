# fn_2F0CD — compact_heap (inferred)

Linear address 0x2F0CD.

## Behavior

Compacts the game heap: walks blocks chained by segment, slides movable blocks down into free blocks, and when the next block is fixed moves the largest suitable movable block forward, freeing and splitting as needed; finally ds:[0x742C] = ds:[0x742A].

## Test

src/recomp/fn_2F0CD_test.c, 4000 cases. 2..9 blocks of 1..6 paragraphs (never zero size) with mixed in-use, fixed and free flags. Links the real copy_huge_words and free_heap_block. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

compact_heap, inferred from behavior. fn_2F0CD stays as a one-line shim in compact_heap.c.
