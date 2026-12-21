# fn_0D75A — get_windows_mode (inferred)

Linear address 0x0D75A.

## Behavior

Far, entry 0C6A:10BA. No arguments. 0x10-byte REGS local.

REGS.AX = 0x160A; int86(0x2F, &regs, &regs). AL == 0: AX = CX (Windows mode); else AX = 0.

## Test

src/recomp/fn_0D75A_test.c, 4000 cases. No arguments. The int86 stub writes a scripted AL (0, 0x0A or random) and CX into the REGS local. fn_031FF and fn_02A04 are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

get_windows_mode, inferred from behavior. fn_0D75A stays as a one-line shim in get_windows_mode.c.
