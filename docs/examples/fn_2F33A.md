# fn_2F33A — alloc_heap_block (inferred)

Linear address 0x2F33A.

## Behavior

Near, entry 2EE1:052A. AX = size in paragraphs. Walks the game heap blocks
(chained by segment, size word +2, flags byte +8 with 0x80 = in use) from the
rover ds:[0x742C], wrapping from ds:[0x742E] to ds:[0x742A], until a free block
with size >= AX is found or the walk returns to the start (failure: returns
with the flags of the last compare). A found block larger than AX + 1 is split:
the remainder gets a cleared header, its size, prev links; the block is sized
AX. Then word +4 = 0, flags = 0x80, rover = block, AX = block segment, ZF from
"and ax, ax".

Widescreen: none.

## Test

src/recomp/fn_2F33A_test.c, 4000 cases. clear_block_header fn_2F48A is a recording stub; heaps of 2..9 blocks with sizes 1..6 and AX 0..8. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

alloc_heap_block, inferred from behavior. fn_2F33A stays as a one-line shim in alloc_heap_block.c.
