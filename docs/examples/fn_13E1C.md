# fn_13E1C — free_pen_ground_tables (inferred)

Linear address 0x13E1C.

## Behavior

Far, entry 13C5:01CC. No arguments. BP and SI saved; 4 bytes of locals (far pointer). Stack check. Called by fatal_exit (fn_0F4FE).

SI = 0; far pointer = ds:0x42E2. While SI < ds:[0x4382] (signed): free the handle at +8 of the record (fn_2F28C), SI++, pointer += 0x10.

The name free_pen_ground_tables is inferred from behavior. fn_13E1C is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- fatal_exit calls it and ignores registers afterwards. Also in the dispatch table, so the test compares the full exit state.

## Test

ds:[0x4382] is 0..10 mostly, sometimes negative (loop skipped) or 11..12. The free stub records the handle and sometimes changes ds:[0x4382], which the loop test re-reads.
The stack is at 8000:F000. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov gcov -b): Stack check both ways; loop entered, skipped and ended; both return forms. Untaken edges: the inc SI carry restore and the retf check for return IP 0.

## Deviations from original

none

## Name

free_pen_ground_tables, inferred from behavior. fn_13E1C stays as a one-line shim in free_pen_ground_tables.c.
