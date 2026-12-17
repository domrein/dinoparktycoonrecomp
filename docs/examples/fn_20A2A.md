# fn_20A2A (linear 0x20A2A)

Cleaned body of the routine that registers a list of hotspot records: for each 16-byte record in a far array it passes the first seven words to fn_0B977. The name add_hotspot_list is inferred from behavior and its caller. fn_20A2A stays as a one-line shim.

## Why this function

Widescreen slice 0 (listed with 0x140 / 0xC8). Cleanup shows those constants are not in fn_20A2A: they sit after its retf in the lifted text and belong to the tail of fn_20A85 (setup_screen_hotspots, already cleaned and named there).

## Behavior

Far; args far list pointer (bp+6 offset, bp+8 segment) and a signed count (bp+0xA). SI, DI and a 4-byte frame local (the walking pointer) as in the image. Stack check through fn_031FF. Loop: while (i < count, signed) push words 6..0 of the record, call fn_0B977, drop 0xE, i++, pointer += 0x10.

## Callers checked

- setup_screen_hotspots (fn_20A85) calls it with (ds:0x617E, 0xB) through push cs + near call. The test compares every register, flag and memory byte.
- Dispatch table entry 0x20A2A.

## Test

src/recomp/fn_20A2A_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and fn_0B977 stubbed. Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

add_hotspot_list, inferred: fn_20A85 sets up screen hotspots and hands this the 11-record table at ds:0x617E; each record is forwarded to fn_0B977.

## Open questions

- fn_0B977 itself (seven-word record: likely x, y, w, h, id...) is not traced; field meanings unconfirmed.
