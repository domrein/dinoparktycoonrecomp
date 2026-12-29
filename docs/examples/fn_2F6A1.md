# fn_2F6A1 — resize_handle_block (inferred)

Linear address 0x2F6A1.

## Behavior

Far (retf), entry 2EE1:0891. Arguments:
  ss:[bp+6..bp+8]   far pointer to a handle entry
  ss:[bp+0xA..0xD]  new size in bytes (32-bit)
ES, SI and DI saved. No stack check. Called by fn_2F831.
Returns AX = 0xFFFF on success, 0 on failure.

  - lock_handle (fn_2F498) is called with the handle;
  - size 0: fail;
  - paragraphs = size >> 4; if the high word of the shifted size is
    not 0: fail; if size & 0xF: paragraphs++, fail on carry;
    paragraphs++, fail on carry;
  - block = handle segment - 1; compare its size with paragraphs:
  - equal: success;
  - smaller (grow): if the next block exists, is free, and together
    they are >= paragraphs: if together > paragraphs and the excess is
    not 1, split the remainder off as a free block (rover = block,
    clear_block_header); otherwise take all of it. Then, unless the
    block after the grown block is the end, its prev = the grown
    block. Success.
    Otherwise alloc_heap_block (fn_2F33A) with AX = paragraphs; ZF set:
    fail. Else rover = new block; copy_huge_words (fn_2F9E2) copies
    old size * 8 + 6 words from old:0004 to new:0004; free_heap_block
    (fn_2F40B) frees the old block; handle segment = new block + 1;
    success.
  - larger (shrink): if size - paragraphs == 1: success. Else
    rover = block; the block shrinks to paragraphs; the tail becomes a
    free block, merged with the next block if that is free; unless the
    block after the tail is the end, its prev = the tail. Success.

The name resize_handle_block is inferred from behavior. fn_2F6A1 is a
one-line shim.


Widescreen: none.

## Test

Fidelity test for resize_handle_block (fn_2F6A1).
Far function. Arguments: handle pointer (usually 2800:0010, the
handle table at segment 0x2800), new size as a 32-bit value: 0 on some
cases, high word nonzero on some (sometimes >= 1 MB), otherwise 0..0x400 with varying low
nibbles, and on some cases just under 1 MB so the paragraph rounding
carries out of 16 bits.
On every third case the blocks are large (0x2000..0x7FFF paragraphs) so
the copy count shift carries into DX.
Heap setup: DS 0x2000; 2..6 blocks from segment 0x3100 chained by
segment, 1..8 paragraphs each (never 0), flags in use / free /
locked. The handle's segment word (+2) is block k + 1 for a random
block k, so the block being resized is anywhere in the chain.
Stub quirks:
 - lock_handle (fn_2F498) is recorded as a near call (the caller
   pushes CS and 0xFFFF) and pops that 4-byte frame; it keeps the
   registers. On 1/8 of calls it rewrites the handle's segment word
   to another block + 1, as a reload of a moved block would.
 - alloc_heap_block (fn_2F33A) is a near recording stub: ZF set
   (failure) on 1/4 of calls; otherwise ES = 0x3800, a scratch block
   whose size word is the requested AX, and ZF clear.
 - clear_block_header (fn_2F48A), copy_huge_words (fn_2F9E2) and
   free_heap_block (fn_2F40B) are near recording stubs that keep AX,
   BX, CX, DX, SI, DI, ES and DS, except copy_huge_words leaves ES as
   the destination it was given.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: every reachable branch is taken both ways, including sizes >= 1 MB. Unreachable: "jb" after the first rounding "inc ax" and the failing side of "jae" after the second: the preceding "and cx, 0xF" clears CF and INC keeps CF, so the carry checks never fail (original quirk); also the carry-out / overflow results of "rcl dx, 1" in the copy count (DX starts at 0 and is rotated three times).

## Deviations from original

none

## Name

resize_handle_block, inferred from behavior. fn_2F6A1 stays as a one-line shim in resize_handle_block.c.
