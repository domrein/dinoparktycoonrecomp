# fn_0D6C3 — is_windows_enhanced_mode (inferred)

Linear address 0x0D6C3.

## Behavior

Far routine (`0C6A:1023`), no arguments. Queries the Windows enhanced mode installation check (`INT 2Fh` `AX=0x1600`) via `int86` (`fn_02A04`). Returns `AX = 1` if `REGS.AL != 0`, else `AX = 0`.

## Test

src/recomp/fn_0D6C3_test.c, 4000 cases. No arguments. The `fn_02A04` (`int86`) stub writes `outregs->ax` with `AL == 0` half the time and nonzero otherwise so both return paths are exercised. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

is_windows_enhanced_mode, inferred from behavior. fn_0D6C3 stays as a one-line shim in is_windows_enhanced_mode.c.
