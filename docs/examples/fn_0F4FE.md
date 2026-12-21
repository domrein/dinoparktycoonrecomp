# fn_0F4FE — fatal_exit (inferred)

Linear address 0x0F4FE.

## Behavior

Far. Far message [bp+6]:[bp+8], may be 0:0.

Shuts down: fn_0772B if ds:[0x96] != 0; fn_13E1C, fn_07B7F if byte ds:[0x429B] != 0;
fn_08FF0; fn_07CDA if ds:[0x429B] != 0; fn_2EEFF; INT 33h AX=0; INT 10h AX=3; prints
the message with fn_05660 unless 0:0; drains keys (while fn_02B85() != 0: fn_027A6());
fn_01604(0).

## Test

src/recomp/fn_0F4FE_test.c, 4000 cases. fn_031FF and the callees are recording stubs; fn_02B85 returns 0 after 0..3 nonzero results; INT 33h/10h recorded by the harness. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

unreachable second jmp after the message print kept only in the commented lifted copy

## Name

fatal_exit, inferred from behavior. fn_0F4FE stays as a one-line shim in fatal_exit.c.
