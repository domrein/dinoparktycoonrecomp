# fn_2EDA3 — press_any_key_and_exit (inferred)

Linear address 0x2EDA3.

## Behavior

Far (retf), entry 2E79:0123; also reached by near calls that push CS and 0xFFFF. No arguments. Stack check.

Exit path of the startup / error messages: fn_0527D prints "-- Press any key --" (ds:0x740A), fn_027A6 reads a key (called once more if it returns 0), then fatal_exit (fn_0F4FE) shuts down with "Aloha" (ds:0x741E).

Widescreen: none.

## Test

src/recomp/fn_2EDA3_test.c, 4000 cases. fn_031FF, fn_0527D, fn_027A6 (returns 0 about half the time) and fn_0F4FE are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none (the lifted body continues past its retf into the next routine at 0x2EDD8, which this entry cannot reach; kept only in the commented lifted copy)

## Name

press_any_key_and_exit, inferred from behavior. fn_2EDA3 stays as a one-line shim in press_any_key_and_exit.c.
