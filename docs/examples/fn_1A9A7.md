# fn_1A9A7 — clear_act_flag (inferred)

Linear address 0x1A9A7.

## Behavior

Far, entry 1A4E:04C7. One word argument: ss:[bp+6] (int16_t flag index).
Clears the 16-bit flag word ds:0xA8B8[flag_idx] (addressed as ds:[bx - 0x5748])
to 0. Returns AX = 0.

Note: the lifted body in recomp_010.c contains an unreachable tail past retf
(L_fn_1A9A7_000028, an unreferenced helper that zeroes all 0x40 bytes of
ds:0xA8B8 via fn_05000); it is kept only in the commented lifted copy.

Widescreen: none.

## Test

src/recomp/fn_1A9A7_test.c, 4000 cases. fn_031FF and fn_05000 (referenced only
by the unreachable tail in the lifted copy) are recording stubs; flag index
covers 0..31 and random words. The stack is at 8000:F000. Full CPU (including
flags), full memory image and event logs compared against a verbatim lifted
copy.

## Deviations from original

none (unreachable tail after retf kept only in the commented lifted copy)

## Name

clear_act_flag, inferred from behavior. fn_1A9A7 stays as a one-line shim in clear_act_flag.c.
