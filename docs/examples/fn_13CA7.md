# fn_13CA7 — build_pen_ground_tables (inferred)

Linear address 0x13CA7.

## Behavior

Far, entry 13C5:0057. No arguments. BP, SI, DI saved; 0x1A bytes of locals. Stack check. Called by init_graphics_driver (fn_0F0C5).

For each of the 10 pen records of 0x10 bytes at ds:0x42E2 (x_left +0, y_left +2, x_right +4, y_right +6): DI = x_right - x_left + 1; allocate DI * 2 bytes (fn_2EF2B, 32-bit size by shl/rcl) and lock it (fn_2F498), stored as handle +8 and pointer +0xC. Computes step = (y_right * 100 - y_left * 100) / (x_right - x_left) and base = (y_left * 100 - step * x_left) / 100 with the 32-bit multiply fn_0163F and signed divide fn_0172F. For SI = x_left while x_right >= SI (signed): store (step * SI) / 100 + base as a word in the table, advance the pointer by 2, SI++. Then ds:[0x4382] = 10 and ds:[0xA5F8] = rand() % 1000 (signed idiv).

The name build_pen_ground_tables is inferred from behavior. fn_13CA7 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- init_graphics_driver calls it and does not use its return registers (the AX left by the idiv is the quotient, not consumed). Also in the dispatch table, so the test compares the full exit state.

## Test

Pen x_left 0..299, x_right = x_left - 1 + 0..12 (x_right = x_left - 1 gives a zero count and skips the inner loop; x_right = x_left makes the divisor x_right - x_left zero, and the divide stub then returns 0). y values -60..199. Alloc/lock stubs return fixed handles and one buffer at 4000:0100. Multiply and divide stubs compute real results; rand returns scripted values.
The stack is at 8000:F000. ds:[0x3DE4] is 0xFFFF or 0x0100 (below SP, so the stack check fires). Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov gcov -b): Stack check both ways; outer loop 10 times; inner loop entered and skipped (x_right < x_left); both return forms. Untaken edges are only inside the shl/rcl/idiv expansions (constant counts, constant divisor 1000) and the retf check for return IP 0.

## Deviations from original

none

## Name

build_pen_ground_tables, inferred from behavior. fn_13CA7 stays as a one-line shim in build_pen_ground_tables.c.
