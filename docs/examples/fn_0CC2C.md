# fn_0CC2C — exit_with_farewell (inferred)

Linear address 0x0CC2C.

## Behavior

Far (retf), entry 0C6A:058C; also reached by near calls that push CS and 0xFFFF. No arguments. 0x96 bytes of locals (buffer at ss:[bp-0x96]). Stack check.

Picks string id 0xE1 + rand() % 4 (signed remainder; farewell strings such as "Hasta la dino, baby..."), copies get_string(id) into the local buffer with fn_05E79, calls check_save_path(0), then fatal_exit(buffer). Called at the end of step_credits_slide and from startup.

Widescreen: none.

## Test

src/recomp/fn_0CC2C_test.c, 4000 cases. fn_031FF, fn_01B4D (rand: small, negative or random), fn_195ED, fn_05E79, near fn_0CCD7 and fn_0F4FE are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

exit_with_farewell, inferred from behavior. fn_0CC2C stays as a one-line shim in exit_with_farewell.c.
