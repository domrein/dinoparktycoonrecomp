# fn_0D6FD — is_dos_task_switcher (inferred)

Linear address 0x0D6FD.

## Behavior

Far routine (`0C6A:105D`), no arguments. Calls `get_windows_mode` (`fn_0D75A`); if nonzero, returns `AX = 0`. Otherwise calls `INT 2Fh` `AX=0x4B02` (`BX=0`, `DI=0`, `ES=0`) via `int86x` (`fn_02A35`) to detect the DOS 5+ task switcher and returns `AX = 1` if `REGS.AL == 0`, else `AX = 0`.

## Test

src/recomp/fn_0D6FD_test.c, 4000 cases. No arguments. The `fn_0D75A` stub returns `0` on 2/3 of calls so the `int86x` path runs; the `fn_02A35` stub writes `outregs->ax` with `AL == 0` half the time. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

is_dos_task_switcher, inferred from behavior. fn_0D6FD stays as a one-line shim in is_dos_task_switcher.c.
