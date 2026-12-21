# fn_2F40B — free_heap_block (inferred)

Linear address 0x2F40B.

## Behavior

Near, entry 2EE1:05FB. Block header segment in ES.

Clears byte es:[8]; ds:[0x742C] = block. If the next block (segment + size)
is not the end marker ds:[0x742E] and is free, absorbs it and fixes the next
block's previous link. If the block is not the first (ds:[0x742A]) and the
previous block is free, the previous absorbs it, ds:[0x742C] = previous, and
the following block's previous link is fixed.

## Test

src/recomp/fn_2F40B_test.c, 4000 cases. Near frame. Three heap blocks with random sizes and flags; the block to free is each of the three; some cases use random size words. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

free_heap_block, inferred from behavior. fn_2F40B stays as a one-line shim in free_heap_block.c.
