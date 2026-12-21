# fn_1A4EA — step_object_script (inferred)

Linear address 0x1A4EA.

## Behavior

Far, entry 1A4E:000A. One word argument ss:[bp+6] (execute flag). Decodes
the next command of the current object ds:[0x580E] with fn_1B2AC (command byte,
two operands, returns the length). If the argument != 0, runs it with
fn_1A649(command, op1, op2); otherwise the result is 0. If the result is 0 the
object's script pointer offset (+0) advances by the length. AX = result.

Widescreen: none.

## Test

src/recomp/fn_1A4EA_test.c, 4000 cases. fn_1B2AC, fn_1A649 (near, CS pushed) and fn_031FF are recording stubs; the argument is 0, 1 or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

step_object_script, inferred from behavior. fn_1A4EA stays as a one-line shim in step_object_script.c.
