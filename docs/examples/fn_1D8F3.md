# fn_1D8F3 — step_land_sprite_1 (inferred)

Linear address 0x1D8F3.

## Behavior

Near (SEG_1D0A), called from animate_land_screen. Frame of 4 bytes: pointer
ds:0xBA62 at [bp-4]. Jump table cs:0xA14 by state +4 (0..6; above 6 unsigned:
nothing). Record ds:0xBA62 (second land sprite): +0 x, +2 y, +4 state,
+6 frame, +8 timer.

- 0: frame 0 -> 0x17, state 1; else frame 0x24, state 5; x = ds:[0x5C4A], y = ds:[0x5C4C]
- 1: frame 0x20 -> 0x21, state 5; else frame++
- 4: frame 0x29, state 2, timer 0xA
- 2: frame 0x2A -> fn_08AB8(ds:0xBA9C far); frame 0x2E -> frame 0x24, state 7; else timer != 0 -> timer--, else frame++
- 3: timer 0 -> state 5; else timer--
- 5: rand() % 5 == 1 -> frame = byte ds:[0x5C52], ds:[0x5C5D] = 0, state 6; else frame = 0x21 + rand() % 2, timer = rand() % 50, state 3
- 6: frame = byte ds:0x5C52[ds:0x5C5D]; ds:0x5C5D++; frame == 0xFF -> state 5, frame = byte ds:[ds:0x5C5D + 0x5C50]

The unreachable tail after the retf is kept verbatim (after a return).

## Test

`src/recomp/fn_1D8F3_test.c`, 4000 cases: jump table cs:0xA14 poked with image values except every 11th case (random -> default dispatch), all states 0..8 and extremes, key frames, timers 0/small/random, sequence index small/random, stack-check limit, return address. fn_031FF, fn_01B4D and fn_08AB8 are recording stubs; fn_1DAC2 (tail only) and catz_div0 are stubs. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

step_land_sprite_1, inferred from behavior. fn_1D8F3 stays as a one-line shim in step_land_sprite_1.c.
