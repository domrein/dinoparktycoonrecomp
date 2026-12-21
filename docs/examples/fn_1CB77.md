# fn_1CB77 — advance_day_night_palette (inferred)

Linear address 0x1CB77.

## Behavior

Far (SEG_1B5D:15A7), no arguments. Frame of 8 bytes: time_t from fn_01D09(0, 0)
at [bp-4], struct tm * from fn_037A4(&[bp-4]) at [bp-8]. SI and DI saved.
Called from start_day_report (fn_1BA8F) and recomp_011.c.

Advances the day/night palette fade hour by hour from byte ds:[0x584D] until it
equals the current hour (tm+4):
- ds:[0x5848] != 0 (night): only while the hour is 6..9 (signed). For i = 0..2,
  ds:0x9B52[i] moves toward ds:0xB90B[i] (up by 2 when i == 0, else 1; down by 1)
  and ds:0x9B4F[i] moves toward ds:0xB90B[i] by 1; DI counts changes. No change:
  ds:[0x5848] = 0, and if sound_effect_playing() == 0, fn_08AB8(ds:0xBA9C far).
- ds:[0x5848] == 0 (day): only while the hour is 18..20 (signed). ds:0x9B52[i]
  moves toward ds:0xB911[i] and ds:0x9B4F[i] toward ds:0xB90E[i] by 1. No change:
  ds:[0x5848] = 1, ds:[0xA8BA] = 1.
- Outside those hours it returns at once. After each step ds:[0x584D]++, wrapping
  0x18 -> 0.
When the hours are equal and ds:[0x3DF2] (faded) is 0, set_palette_range
(fn_101F0) uploads ds:0x9ABF entries 0x31 and 0x30.

The unreachable duplicate epilogue after the dawn sound call is omitted.

## Test

`src/recomp/fn_1CB77_test.c`, 4000 cases: day/night word ds:[0x5848] 0/1/random, palette hour byte 0..23 and random, faded byte, hour words around 6..9 and 18..20 plus random words, palette bytes random or 0..7 (so equal/unequal neighbours occur), stack-check limit, return address. The fn_037A4 stub returns a DGROUP pointer and writes the case hour. fn_031FF, fn_01D09, fn_09054, fn_08AB8 and fn_101F0 are recording stubs. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

advance_day_night_palette, inferred from behavior. fn_1CB77 stays as a one-line shim in advance_day_night_palette.c.
