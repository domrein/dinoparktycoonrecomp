# fn_1ABAC — set_act_object_y (inferred)

Linear address 0x1ABAC.

## Behavior

Far, entry 1A4E:06CC. One word argument: ss:[bp+6] (int16_t Y coordinate).
Writes Y into the current ACT object record ds:0xA8F8[ds:0x580E] at +0x8B
(ds:[bx - 0x567D]). Returns AX = 1.

Widescreen: none.

## Test

src/recomp/fn_1ABAC_test.c, 4000 cases. fn_031FF is a recording stub; Y covers
0, -1 and random words, and ds:[0x3DE4] triggers the stack check on a quarter
of cases. The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_object_y, inferred from behavior. fn_1ABAC stays as a one-line shim in set_act_object_y.c.
