# fn_1ABD0 — set_act_object_priority (inferred)

Linear address 0x1ABD0.

## Behavior

Far, entry 1A4E:06F0. One word argument: ss:[bp+6] (uint8_t draw priority in
the low byte). Writes priority into the current ACT object record
ds:0xA8F8[ds:0x580E] at +0xCD (ds:[bx - 0x563B]). Returns AX = 1.

Widescreen: none.

## Test

src/recomp/fn_1ABD0_test.c, 4000 cases. fn_031FF is a recording stub; priority
covers 0, 0xFF and random values, and ds:[0x3DE4] triggers the stack check on a
quarter of cases. The stack is at 8000:F000. Full CPU (including flags), full
memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_object_priority, inferred from behavior. fn_1ABD0 stays as a one-line shim in set_act_object_priority.c.
