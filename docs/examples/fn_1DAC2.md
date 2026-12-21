# fn_1DAC2 — step_land_sprite_2 (inferred)

Linear address 0x1DAC2.

## Behavior

Near (SEG_1D0A), called from animate_land_screen. Frame of 4 bytes: pointer
ds:0xBA6C at [bp-4]. Jump table cs:0xB3B by state +4 (0..4; above 4 unsigned:
nothing). Record ds:0xBA6C (third land sprite): +0 x, +2 y, +4 state,
+6 frame, +8 timer.

- 0: frame 0xE, state 1, x = ds:[0x5C4E], y = ds:[0x5C50]
- 1: frame 0x11 -> 0xE, else frame++; x--; x == 0xF2 -> frame 0xE, state 3, timer 0x64
- 4: frame 0x12, state 2, timer 0xA
- 2: frame 0x13 -> fn_08AB8(ds:0xBA9C far); frame 0x16 -> frame -1, state 7; else timer != 0 -> timer--, else frame++
- 3: timer != 0 -> timer--

The unreachable tail after the retf is kept verbatim (after a return).

## Test

`src/recomp/fn_1DAC2_test.c`, 4000 cases: jump table cs:0xB3B poked with image values except every 11th case (random -> default dispatch), states 0..5, 7 and extremes, key frames, x at 0xF3 (becomes 0xF2) and random, timers 0/small/random, stack-check limit, return address. fn_031FF and fn_08AB8 are recording stubs; fn_1DBE5 (tail only) is a stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

step_land_sprite_2, inferred from behavior. fn_1DAC2 stays as a one-line shim in step_land_sprite_2.c.
