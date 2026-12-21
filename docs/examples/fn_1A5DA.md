# fn_1A5DA — is_script_cond_cmd (inferred)

Linear address 0x1A5DA.

## Behavior

Far routine (`1A4E:00FA`), argument `cmd` (`uint8_t` at `ss:[bp+6]`). Returns `AX = 1` if `cmd` is one of the 17 conditional object script opcodes (`0xD0, 0xD1, 0x90, 0x66, 0x67, 0x5E, 0x5F, 0x60, 0x6C, 0x6E, 0x6B, 0x6D, 0xD4, 0xD3, 0xD6, 0xD5, 0x17`), or `AX = 0` otherwise.

## Test

`src/recomp/fn_1A5DA_test.c`, 4000 cases. Exhaustively tests all 256 byte values in the first 256 cases, followed by 3744 randomized cases. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

is_script_cond_cmd, inferred from behavior. fn_1A5DA stays as a one-line shim in is_script_cond_cmd.c.
