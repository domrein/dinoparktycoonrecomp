# fn_2EC83 — show_bad_duplication_error (inferred)

Linear address 0x2EC83.

## Behavior

Far (retf), entry 2E79:04F3; also reached by near calls that push CS and
0xFFFF. No arguments, no BP frame. Stack check.

Clears the text screen (fn_02378), prints the four-line "This is a MECC
Membership product ... has not been properly duplicated..." message via
fn_0527D (ds:0x71DE, ds:0x720E, ds:0x7241, ds:0x726A), and exits via
press_any_key_and_exit (fn_2EDA3).

Name inferred from behavior. fn_2EC83 is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2EC83_test.c, 4000 cases.
Far function, no arguments. fn_031FF, fn_02378, fn_0527D and fn_2EDA3 are
recording stubs.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

show_bad_duplication_error, inferred from behavior. fn_2EC83 stays as a one-line shim in show_bad_duplication_error.c.
