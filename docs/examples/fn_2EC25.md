# fn_2EC25 — show_disk_damaged_error (inferred)

Linear address 0x2EC25.

## Behavior

Far (retf), entry 2E79:0495; also reached by near calls that push CS and
0xFFFF. No arguments, no BP frame. Stack check.

Clears the text screen (fn_02378), prints the four-line "This disk appears
to be damaged or files are missing..." message via fn_0527D (ds:0x715E/
0x7164, ds:0x7160/0x718C, ds:0x715F/0x719F, ds:0x71C7/0x71CD), and exits
via press_any_key_and_exit (fn_2EDA3).

Name inferred from behavior. fn_2EC25 is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2EC25_test.c, 4000 cases.
Far function, no arguments. fn_031FF, fn_02378, fn_0527D and fn_2EDA3 are
recording stubs.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

show_disk_damaged_error, inferred from behavior. fn_2EC25 stays as a one-line shim in show_disk_damaged_error.c.
