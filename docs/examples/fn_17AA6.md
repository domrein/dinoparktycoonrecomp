# fn_17AA6 (linear 0x17AA6)

Cleaned body of 13C5:3DF6. Sets the row stride to 320 with fn_0B099, handles a type-3 event by id (ids from 1000 pass a 64-byte table entry at ds:0xABFA to fn_271F1; id 2 sets mode 1, id 100 mode 0xA), calls the scroll control update fn_17C46(id, type), and when a mode is requested frees two far buffers with fn_2F28C. Returns 1. The name handle_scroll_view_event is inferred. fn_17AA6 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 103: survey category A (argument 320 to the stride setter fn_0B099). Depth 2; callees fn_031FF, fn_0B099, fn_271F1, fn_17C46, fn_2F28C. No direct callers; reached through its dispatch entry.

## Behavior

Far, arguments [bp+6] id, [bp+8] event type.

- fn_0B099(0x140).
- type 3 (lift: type != 1 and type == 3): id >= 1000 signed: ds:[0x4530] = ds:[0x3DEE], fn_271F1(ds:[(id << 6) - 0x5406]), CL = 6. id 2: ds:[0x4530] = ds:[0x3DEE], ds:[0x3C5C] = 1. id 100: ds:[0x3C5C] = 0xA.
- fn_17C46(id, type) through push cs; near call.
- ds:[0x3C5C] != 0xFFFF: fn_2F28C(far ds:[0xA494]), fn_2F28C(far ds:[0xA5F2]).
- AX = 1; flags from add sp, 4 or the mode compare.
- The bytes after the retf are fn_17B50, with its own dispatch entry (case b), not repeated.

## Callers checked

- No direct callers (grep -n "fn_17AA6(cpu)" src/recomp/gen/*.c); reached only through its dispatch entry. The test compares everything.

## Test

src/recomp/fn_17AA6_test.c, 5000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for fn_0B099, fn_271F1, fn_17C46 and fn_2F28C (address and every argument word, scripted AX, BX, CX, DX, ES; fn_17C46 may also rewrite the mode word; flags untouched). Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

handle_scroll_view_event, inferred: an event handler keyed on type and id that feeds the scroll control and releases two buffers when it asks for a new screen mode.

Widescreen: 0x140 is the screen width (320) passed to fn_0B099 as the row stride. Named SCREEN_W_320. The survey's other 0x140 (width argument to fn_09429) is past the retf, in fn_17B50.
