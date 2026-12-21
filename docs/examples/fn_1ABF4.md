# fn_1ABF4 — set_act_anim_delay (inferred)

Linear address 0x1ABF4.

## Behavior

Far (SEG_1A4E:0714), ACT script command 0x17 handler called from fn_1A649.
Argument: uint16_t delay at ss:[bp+6].
Writes delay into the current object record ds:0xA8F8[ds:0x580E] at +0xA5
(ds:[bx - 0x5663]); animate_level_actors schedules the next frame at
timer + 2 * word +0xA5. Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x17.

## Test

`src/recomp/fn_1ABF4_test.c`, 4000 cases: randomized object index (small and full-range), argument words, stack-check limit 0 on a quarter of cases, real return address on every eighth case. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_anim_delay, inferred from behavior. fn_1ABF4 stays as a one-line shim in set_act_anim_delay.c.
