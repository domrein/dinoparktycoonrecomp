# fn_2F3C6 — discard_purgeable_blocks (inferred)

Linear address 0x2F3C6.

## Behavior

Near (ret), entry 2EE1:05B6. No arguments, no stack check. SI is not
saved. Called by the heap search fn_2F041 after compaction fails.

Walks the heap from ds:[0x742A] (which also becomes the rover
ds:[0x742C]). A block with flags bit 0x40 set and bit 0x20 clear is
discarded: SI = 1, its handle (table ds:[0x7424], offset +4 of the
block) gets flags bit 0x10, and free_heap_block (fn_2F40B) frees it;
the walk then re-examines the same segment. Other blocks advance by
their size. Ends at ds:[0x742E]. Returns with ZF set by
"cmp si, 0": ZF clear if any block was discarded.

The name discard_purgeable_blocks is inferred from behavior.
fn_2F3C6 is a one-line shim.


Widescreen: none.

## Test

Fidelity test for discard_purgeable_blocks (fn_2F3C6).
Near routine, no arguments. Heap setup: DS 0x2000; blocks start at
segment 0x3000, chained by segment (next = segment + size), 1..8
blocks of 1..6 paragraphs (never 0, which would loop the chain on
itself). Block flags are drawn from 0x00, 0x40, 0x60, 0x80, 0xC0,
0xE0, 0x20 so purgeable, locked and plain blocks all occur. The handle
table is segment 0x2800 (ds:[0x7424]); each block's +4 is a handle
offset.
Stub quirks: free_heap_block (fn_2F40B) is a near recording stub that
models a free that may merge neighbours: it keeps ES, AX, SI and DI;
on about 1/3 of calls it leaves the block purgeable (so the walk
discards it again), otherwise it clears bit 0x40 or sets bit 0x20 of
the block at ES, and sometimes changes the block size to another
later block boundary inside the heap so the walk continues from a
merged block. It never makes a size 0.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: every branch is taken both ways, including the re-discard of a block the free_heap_block stub leaves purgeable.

## Deviations from original

none

## Name

discard_purgeable_blocks, inferred from behavior. fn_2F3C6 stays as a one-line shim in discard_purgeable_blocks.c.
