# fn_2ECCD — show_demo_expired_error (inferred)

Linear address 0x2ECCD.

## Behavior

Far (retf), entry 2E79:053D; also reached by near calls that push CS and
0xFFFF. No arguments, no BP frame. Stack check.

Clears the text screen (fn_02378), prints the four-line "This is a MECC
Demo product whose ... has run out..." message via fn_0527D (ds:0x7284,
ds:0x72AE, ds:0x72BC, ds:0x72D9), and exits via press_any_key_and_exit
(fn_2EDA3).

Name inferred from behavior. fn_2ECCD is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2ECCD_test.c, 4000 cases.
Far function, no arguments. fn_031FF, fn_02378, fn_0527D and fn_2EDA3 are
recording stubs.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

show_demo_expired_error, inferred from behavior. fn_2ECCD stays as a one-line shim in show_demo_expired_error.c.
