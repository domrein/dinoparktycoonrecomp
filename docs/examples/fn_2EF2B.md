# fn_2EF2B — alloc_handle (inferred)

Linear address 0x2EF2B.

## Behavior

Far, entry 2EE1:011B. Arguments: 32-bit size at ss:[bp+6], flags byte at
ss:[bp+0xA], far pointer for the error handler at ss:[bp+0xC]. ES, SI, DI
saved.

Resource memory manager allocator. Handle table in segment ds:[0x7424],
5-byte entries (offset, segment, flags; bit 0x80 = in use) up to ds:[0x7428].
  - scan from ds:[0x7426] for a free entry, wrapping at the end; full table:
    error 1 (ds:[0x7430]);
  - paragraphs = size / 16 rounded up, + 1 header paragraph; size >= 1 MB or
    overflow fails;
  - fn_2F041 finds the block (ZF = failed);
  - success: block header +4 = handle offset, +8 |= flags; handle = offset 0,
    segment block + 1, flags | 0x80; DX:AX = handle.
  - failure: error handler far ds:[0x7434] (if set) called with the argument
    far pointer; DX:AX = 0.

## Test

src/recomp/fn_2EF2B_test.c, 4000 cases. fn_2F041 is a near recording stub whose
ZF is scripted. Random table size, entries in use or free (sometimes all in
use), random scan start, error handler set or null, sizes small, multiples of
16, near 1 MB or random. The stack is at 8000:F000. Full CPU (including
flags), full memory image and event logs compared against a verbatim lifted
copy.

## Deviations from original

none

## Name

alloc_handle, inferred from behavior. fn_2EF2B stays as a one-line shim in alloc_handle.c.
