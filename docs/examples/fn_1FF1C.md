# fn_1FF1C — update_flyby_sound (inferred)

Linear address 0x1FF1C.

## Behavior

Far (SEG_1D0A), no arguments, no frame. Called from update_flyby_critter,
setup_critter_screen and recomp_011.c.

- ds:[0x5EE9] == -1 -> ds:[0x5EE9] = ds:[0xBA92]
- ds:[0x5EE9] += rand() % 100 - rand() % 100
- clamp to ds:[0xBA92] - 1000 .. ds:[0xBA92] + 1000 (signed)
- fn_08CCD(ds:0xBA50 far, ds:[0x5EE9]); fn_08B64(ds:0xBA50 far)

## Test

`src/recomp/fn_1FF1C_test.c`, 4000 cases: base ds:[0xBA92] at 0, extremes and random; parameter -1, base, base +/- 1000, base +/- 1001 and random; stack-check limit, return address. fn_031FF, fn_01B4D, fn_08CCD and fn_08B64 are recording stubs; catz_div0 is recorded if hit. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

update_flyby_sound, inferred from behavior. fn_1FF1C stays as a one-line shim in update_flyby_sound.c.
