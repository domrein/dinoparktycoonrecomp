# fn_196CF — open_file (inferred)

Linear address 0x196CF.

## Behavior

Far. Four arguments: far file name, far mode string. Locals: FILE pointer, 0x50-byte message buffer.

fopen via fn_04468. If the result is 0:0, formats "%s: file not Found" (ds:0x57D9)
with the name into the local buffer (fn_05BE8) and calls fatal_exit (fn_0F4FE).
Returns DX:AX = FILE pointer.

## Test

src/recomp/fn_196CF_test.c, 4000 cases. fn_031FF, fn_04468, fn_05BE8 and fn_0F4FE are recording stubs; fn_04468 returns 0:0 every other call. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

open_file, inferred from behavior. fn_196CF stays as a one-line shim in open_file.c.
