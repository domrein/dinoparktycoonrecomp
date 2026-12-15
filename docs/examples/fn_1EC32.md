# fn_1EC32 (linear 0x1EC32)

Cleaned body of 1D0A:FF4E. It looks up objects 0xD and 0xE and moves each by one 320-pixel viewport: left when the flag is set and the object is right of x 320, right when the flag is clear and the object is less than 320 pixels past the park scroll. The name shift_objects_d_e_by_viewport is inferred from behavior. fn_1EC32 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 11: survey category B (12 hits: 0x140 compares and shifts against DG_SCROLL). Depth 1; callees fn_031FF (stack check) and fn_0BACC (object lookup).

## Behavior

Far: callers push cs and make a near call, and it ends with retf. One argument [bp+6], a direction flag.

For id 0xD, then 0xE:
- fn_0BACC(id) returns a far pointer in DX:AX. Ghidra shows fn_0BACC searching the 16-byte records at ds:0x95FD (id at +8) over ds:[0x3C54] entries and returning a pointer to the match, or 0. The pointer is stored at [bp-4]/[bp-2] and reloaded with les bx. There is no null check, as in the lift.
- The record's words at +0 and +4 are an x pair.
- Flag set: if (int16)x > 0x140, both words -= 0x140.
- Flag clear: if (int16)(x - DG_SCROLL) < 0x140, both words += 0x140.

Exit: AX, DX, ES:BX as the last path left them (AX = x - DG_SCROLL on the flag-clear path). Flags from the last compare, sub or add, as in the lift. SI and BP popped.

## Callers checked

- fn_1ECE4 (recomp_011.c, four sites: lines near 7889, 7902, 7972, 8032) pushes 0 or a flag, pushes cs, near-calls it, then add sp, 2. Plus the dispatch entry 0x1EC32. The test compares everything (registers, flags, memory, call log).

## Test

src/recomp/fn_1EC32_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF and a recording fn_0BACC stub that returns a scripted far pointer. Compared: every CPU field, the whole memory image and the event log (both fn_0BACC calls with their ids, the stack check, the retf dispatch). Half the cases pass flag 0. A mutation check (one compare flipped) fails the test.

## Deviations from original

None.

## Name

shift_objects_d_e_by_viewport, inferred: the two fixed ids and the +/-0x140 shift against the park scroll. What objects 0xD and 0xE are is not traced yet (open question).

Widescreen: 0x140 is the viewport width, used as the threshold and as the shift (VIEWPORT_W in the cleaned file); DG_SCROLL is the park scroll. A wider viewport needs both from a config point. Unchanged here.

## Open questions

- What objects 0xD and 0xE are (fn_1ECE4 calls this around a mode change; ds:0x5C2C is set to 0xFFFF right after).
