# fn_2F87F — swap_out_heap_blocks (inferred)

Linear address 0x2F87F.

## Behavior

Near (ret), entry 2EE1:0A6F. Register argument AX = paragraphs
needed. BP saved (only once a loader exists). Called by the heap
search fn_2F041 as a last resort. Returns CF clear on success, CF set
on failure.

  - no active loader (ds:[0x7442] == 0): fail;
  - scan the heap from the rover ds:[0x742C], wrapping at ds:[0x742E]
    to ds:[0x742A], until back at the start. Candidates are in use and
    not locked (bits 0x80 set, 0x20 clear). BX = size, plus the next
    block's size if the next block exists and is free, plus... the
    previous block: the code checks prev != 0 and then tests this
    block's own flags bit 0x80, which is set for a candidate, so the
    previous block is never added (original quirk);
    if AX <= BX: choose this block, SI = 0 (done after this one);
    else remember the largest BX and its block;
  - scan finished: no candidate: fail; else AX -= largest, choose the
    largest;
  - units = size >> 5 (arithmetic), +1 if size & 0x1F;
  - find the first active loader whose capacity (+0xC) >= units
    (signed compare); none: fail;
  - call the loader's store routine (+2); the block's handle gets
    flags |= 8, &= 0xF8, |= loader index, offset = BP, segment = size;
    free_heap_block (fn_2F40B) frees the block;
  - if SI != 0 repeat with the remaining AX, else succeed.

The name swap_out_heap_blocks is inferred from behavior. fn_2F87F is
a one-line shim.


Widescreen: none.

## Test

Fidelity test for swap_out_heap_blocks (fn_2F87F).
Near routine. Register argument AX = paragraphs needed (0..0x40).
The active loader list ds:0x7442 is empty (0) on 1/6 of cases, else
1..3 descriptors (ds:0x746E, 0x7486, 0x74B2) followed by 0, with
capacities (+0xC) 0..3.
Heap setup: DS 0x2000; 2..7 blocks from segment 0x3100 chained by
segment, 1..0x30 paragraphs each (never 0), flags in use / free /
locked / purgeable. prev links are the previous block, or 0 for the
first. Each block's handle offset +4 is k * 5 + 5 (never 0). The
handle table is segment 0x2800; rover ds:[0x742C] is a random block.
Stub quirks:
 - dispatch_near (the loader store routine) records (seg, target),
   pops the near frame and keeps ES, AX, BX, CX, DX, SI, DI, BP.
 - free_heap_block (fn_2F40B) is a near recording stub that marks the
   block at ES free (clears flags bit 0x80), as a real free does, so
   a retry does not pick the same block forever; it keeps ES and the
   other registers except AX.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: all four exits and every branch are taken both ways, except the add of the previous block size: candidates are in use (bit 0x80 set) and the code tests the candidate block's own flags instead of the previous block's, so that add never runs (original quirk).

## Deviations from original

none

## Name

swap_out_heap_blocks, inferred from behavior. fn_2F87F stays as a one-line shim in swap_out_heap_blocks.c.
