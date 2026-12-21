# fn_1AAAE — set_act_anim_mode (inferred)

Linear address 0x1AAAE.

## Behavior

Far, entry 1A4E:05CE. One word argument: ss:[bp+6] (uint8_t animation mode:
5 = forward, 6 = reverse, 7 = ping-pong). Computes a far pointer to the current
ACT object ds:0xA8F8[ds:0x580E], zeroes its 32-byte frame sequence at +0xAD via
fn_05000, fills ascending indices 0..frame_count-1 (+0x99), and for mode 7
appends descending frames frame_count-2..1 followed by a 0xFF terminator.
Stores mode at +0xAB, resets sequence position +0xAC to 0, and initializes
current frame +0x9A to frame_count-1 for mode 6 or 0 otherwise. Returns AX = 0.

Widescreen: none.

## Test

src/recomp/fn_1AAAE_test.c, 4000 cases. fn_031FF and fn_05000 are recording
stubs; mode covers 5, 6, 7 and random values, and object frame count (+0x99)
covers negative, 0, 1, 2, 3 and multi-frame counts. The stack is at 8000:F000.
Full CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_act_anim_mode, inferred from behavior. fn_1AAAE stays as a one-line shim in set_act_anim_mode.c.
