# fn_0C0D9 — save_screen_tables (inferred)

Linear address 0x0C0D9.

## Behavior

Far, no arguments. Copies the hotspot records (0x1E0 bytes ds:0x95FD), icon records (0x96 bytes ds:0x9139) and screen hook pointers (0x1A bytes ds:0x97DF) with fn_04FB8, and the words ds:[0x3C54], ds:[0x3C56], ds:[0x95F3], ds:[0x95ED], ds:[0x95EB], byte ds:[0x3C68], ds:[0x3D11], ds:[0x5919], ds:[0x5917] into the backup area ds:0x8E98..0x8F57. Called from run_dialog when a dialog opens.

## Test

`src/recomp/fn_0C0D9_test.c`, 4000 cases: DS 0x2000; fn_04FB8 and fn_031FF recording stubs; fn_04FB8 sometimes rewrites the words and bytes copied after it; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`save_screen_tables`, inferred from behavior. `fn_0C0D9` stays as a one-line shim in `save_screen_tables.c`.
