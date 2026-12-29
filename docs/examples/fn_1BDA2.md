# fn_1BDA2 — update_mall_scene (inferred)

Linear address 0x1BDA2.

## Behavior

Far (retf), entry 1B5D:07D2. No arguments. Frame of 0x18 bytes. SI and
DI saved. Stack check. Installed as the mall scene animation handler
ds:[0x97E3] = 1B5D:07D2 by the mall setup.

One animation step of the mall scene: draws the bottom cash caption,
ticks the script flag timers (0 and 1 at night, else 2, then 3, 4 and
ds:[0xB8E7]), animates the mall object and updates the mall sound. It
may call fn_08C17, plays a sound whose volume comes from an object word
(computed twice, as compiled), and disables or enables hotspot 0x6A from
ds:[0x6FB6]. If byte ds:[0x584C] is nonzero it decrements it and
returns. Otherwise it resets that byte to 0x48, advances the display
mode ds:[0x590F] modulo 3, reads the time, and formats either the clock
("%d:%02d", hour modulo 12 shown as 12 when 0) or a temperature or
Fahrenheit/Celsius value, catching the palette hour ds:[0x5910] up to
the current hour and calling advance_day_night_palette. It draws the
text in a box at 0xA4, 0x74, 0x19 by 7 and marks it dirty.

No timing busy-wait. Duplicate jmps in the original are unreachable as
separate paths and stay only in the commented lifted copy.

## Callers checked

Installed as handler 1B5D:07D2 at linear 0x1B828.

## Test

src/recomp/fn_1BDA2_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. Both exits run, all three display modes run, the mode wraps 3 to 0, both hotspot changes run, the clock hour 0 becomes 12, and the palette catch-up loop runs. The tm hour is kept in 0..23 so the catch-up loop ends. get_state_changed returns 0 in half the cases because its scripted AX is never 0 at that call site. Uncovered: the fn_1BDA2 shim only.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1BDA2 shim, which the test does not call.

## Deviations from original

None.

## Name

update_mall_scene, inferred from behavior. fn_1BDA2 stays as a one-line shim in update_mall_scene.c.
