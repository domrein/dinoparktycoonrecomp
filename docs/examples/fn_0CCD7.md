# fn_0CCD7 — check_save_path (inferred)

Linear address 0x0CCD7 (0C6A:0637). Far call. Argument: which at ss:[bp+6] selects the path buffer (0 ds:0x9A0A, 1 ds:0x99BA, 2 ds:0x996A). SI is saved.

## Behavior

- Returns 1 when no path is selected or the path is empty.
- fn_04266 splits the path into drive, directory, name and extension; a trailing backslash is removed from the directory.
- SI = fn_012C1(toupper(drive) - 0x40); if the directory is not empty, SI = chdir (fn_012A9).
- Returns 0 when SI != 0, otherwise 1.
- No screen constant in the reachable body; the row is tagged widescreen because of the unreachable tail.

## Test

src/recomp/fn_0CCD7_test.c, 4000 cases. Argument which 0, 1, 2 or other; path buffers sometimes 0:0; the split-path stub writes random directories, sometimes empty or ending in a backslash, and random drive letters. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared.

## Deviations from original

The lifted body is followed by unreachable code past its second retf (a duplicate of run_game_state_machine fn_0CDDB and data). The cleaned body ends at the retf.

## Name

check_save_path, inferred from behavior. fn_0CCD7 stays as a one-line shim.
