# fn_2C75E — remove_pen_dino (inferred)

Linear address 0x2C75E.

## Behavior

Far, entry 28FF:376E. One word argument ss:[bp+6] pen slot. Decrements the
dino count +0x10 of the pen record ds:0x4384 + slot*0x14 and of its saved copy
ds:0xB91C + slot*0x14; a record whose count reaches 0 gets +0x12 = 0 and
species +0xE = -1. If word ds:[0x685E] != 0, draw_land_slot fn_1D253(slot).

Widescreen: none.

## Test

src/recomp/fn_2C75E_test.c, 4000 cases. draw_land_slot fn_1D253 and fn_031FF are recording stubs; the slot is 0..9 or -1 and ds:[0x685E] is 0 or nonzero. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

remove_pen_dino, inferred from behavior. fn_2C75E stays as a one-line shim in remove_pen_dino.c.
