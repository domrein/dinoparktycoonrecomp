# fn_2F30B — free_mem (inferred)

Linear address 0x2F30B.

## Behavior

Far, entry 2EE1:04FB. One far pointer argument: ss:[bp+6]:[bp+8], a
block returned by alloc_mem. ES, SI and DI are saved. No stack check.

The companion of alloc_mem (fn_2EFE1), which returns block segment + 1 : 0
(the data after the 16-byte header paragraph):
  - if the handle table segment ds:[0x7424] == 0 (memory manager not set
    up), or the pointer's segment is below it, or the pointer is 0:0:
    do nothing;
  - otherwise ES = pointer segment - 1 and free_heap_block (fn_2F40B)
    frees the block with coalescing.
Called from the C runtime (fn_03F37, fn_03211, fn_05C2B) and fn_08671.

The lifted body runs past its retf into fn_2F33A (0x2F33A), fn_2F3C6 and
clear_block_header; that stays only in the commented lifted copy.

Widescreen: none.

## Test

src/recomp/fn_2F30B_test.c, 4000 cases. free_heap_block recording stubs (fn_2F40B for the lifted copy, free_heap_block for the cleaned body). ds:[0x7424] is 0 or 0x3000; the pointer segment is below, equal to or above 0x3000, or 0 with offset 0 or nonzero. ds:[0x3DE4] is 0 on a quarter
of the cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none (the lifted body runs past its retf into fn_2F33A and later routines; that tail stays only in the commented lifted copy)

## Name

free_mem, inferred from behavior. fn_2F30B stays as a one-line shim in free_mem.c.
