# fn_13E5D — place_dino_hotspot (inferred)

Linear address 0x13E5D.

## Behavior

Near call (push cs / call near), entry 13C5:020D. Arguments: far dino [bp+6]:[bp+8] and far pen record [bp+0xA]:[bp+0xC]. BP and SI saved; local [bp-2]. Stack check. Called by create_dino_instance (fn_13F47).

[bp-2] = (dino offset - 0xA5FA) / 0x40 (signed 32-bit divide fn_0172F), the dino index. dino +0x32 = ds:[0x3C54] (hotspot count). ground = far pointer at pen +0x0C; dino +0x0A = ground[dino +0x08 - pen +0x00] - dino +0x18. If dino +0x2C (pen) == 5, dino +0x0A -= 10. Then add_hotspot (fn_0B977)(x0 = dino+8 + dino+0x12, y0 = dino+0xA + dino+0x14, x1 = x0 + dino+0x16, y1 = y0 + dino+0x18, 1000 + index, far pointer ds:0x453A[species * 0x1A]).

The name place_dino_hotspot is inferred from behavior. fn_13E5D is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- create_dino_instance calls it and does not read registers after. Also in the dispatch table, so the test compares the full exit state.

## Test

Dino at 3000:0xA5FA + k*0x40 (k 0..9), pen record at 3000:0500, ground table at 4800:0100. dino x = pen x_left - 2..+40. dino +0x2C is 5 on a quarter of the cases. Divide stub computes the real quotient; add_hotspot stub records its seven words.
The stack is at 8000:F000. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov gcov -b): Stack check both ways; pen == 5 both ways; both return forms. Untaken edges: shl internals and the retf check for return IP 0. The lifted body continues after the retf with clear_dino_slots (fn_13F21, linear 0x13F21, cleaned separately, called from 0x1DD55 and 0x17790); nothing here jumps to it, and it is kept only in the commented copy.

## Deviations from original

none

## Name

place_dino_hotspot, inferred from behavior. fn_13E5D stays as a one-line shim in place_dino_hotspot.c.
