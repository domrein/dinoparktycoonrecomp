# fn_1DE25 (linear 0x1DE25)

Cleaned body of the routine that sets the screen stride, registers two hotspot tables, picks a button page from the scroll position and refreshes the per-slot state. The name setup_view_hotspots is inferred from behavior. fn_1DE25 stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 64 (ledger order 783, depth 14, categories A and C): set_plane_stride(0x140) (320) and the page choice on DG_SCROLL == 0; ds:[0x3C58] = DG_SCROLL at the end. 0xC8 here is a byte count, not the screen height.

## Behavior

Far, no arguments, only SI saved (no BP frame). Stack check through fn_031FF. Returns AX = 0. See the header comment in setup_view_hotspots.c for the order of calls; every condition and constant is kept as in the image.

## Callers checked

- Two near calls in recomp_011.c (5578, 5603), both after push cs. The test compares every register, flag and memory byte.
- Dispatch table entry 0x1DE25.

## Test

src/recomp/fn_1DE25_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and ten callees stubbed. Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

setup_view_hotspots, inferred from behavior: registers 16-byte hotspot records through fn_0B977 and button ids 0x1388 + i through fn_0BA53, then a page through fn_0BCB4. DG_SCROLL_MIRROR (0x3C58) matches the GLOBALS note that 0x3C58 mirrors DG_SCROLL.

## Open questions

- Which views the pages 9 (scroll 0) and 2 belong to is not traced; the scroll-0 test means "at the left edge of the park", which stays meaningful with a wider world.
