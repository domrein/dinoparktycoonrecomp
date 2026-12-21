# fn_1CD27 — update_mall_sound (inferred)

Linear address 0x1CD27.

## Behavior

Far (SEG_1B5D:1757), no arguments. Frame of 6 bytes: object table far pointer
ds:0x91D1 at [bp-4], volume at [bp-6]. SI saved. Called from the mall animation
loop fn_1BDA2.

Nothing while ds:[0xA8B8] == 0. Otherwise, obj = ds:0x91D1 far:
- 1 time in 20 (rand() % 20 == 0): obj+0x8B == 2 -> obj+0x8B += 1 or -1 at
  random; otherwise obj+0x8B -= obj+0x8B - 2 (becomes 2).
- volume = 0x7F - obj+0x89 / 2 (signed, toward zero), clamped to 0..0x7F; the
  image evaluates the expression again for the upper-bound check and again for
  the value, kept as is.
- play_sound_effect(fn_08FB5)(volume).

## Test

`src/recomp/fn_1CD27_test.c`, 4000 cases: ds:[0xA8B8] 0/nonzero/random, object pointer usually 0x2000:0x3000, object y values 0,1,2,3, extremes and random, object x values around the volume clamps, extremes and random, stack-check limit, return address. fn_031FF, fn_01B4D and fn_08FB5 are recording stubs; catz_div0 is recorded if hit. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

update_mall_sound, inferred from behavior. fn_1CD27 stays as a one-line shim in update_mall_sound.c.
