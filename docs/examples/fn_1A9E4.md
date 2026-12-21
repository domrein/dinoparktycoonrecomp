# fn_1A9E4 — set_act_wait_timer (inferred)

Linear address 0x1A9E4.

## Behavior

Far, entry 1A4E:0504. One word argument: ss:[bp+6] (int16_t tick delay).
Sign-extends delay to 32 bits, adds it to the 32-bit global tick timer at
ds:0x258/0x25A, and writes the resulting wake-up tick into the current ACT
object record ds:0xA8F8[ds:0x580E] at +0xD1/+0xD3 (ds:[bx - 0x5637] /
ds:[bx - 0x5635]). Returns AX = 0.

Widescreen: none.

## Test

src/recomp/fn_1A9E4_test.c, 4000 cases. fn_031FF is a recording stub; delay
covers 0, 1, -1, 0x7FFF, 0x8000 and random values, and ds:0x258/0x25A exercises
16-bit low-word carry into the high word. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

set_act_wait_timer, inferred from behavior. fn_1A9E4 stays as a one-line shim in set_act_wait_timer.c.
