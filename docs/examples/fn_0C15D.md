# fn_0C15D — restore_screen_tables (inferred)

Linear address 0x0C15D.

## Behavior

Far, no arguments. The reverse of save_screen_tables: copies the backup area ds:0x8E98..0x8F57 back into the hotspot records, icon records, screen hook pointers and the related words and byte. Called from run_dialog before a dialog returns.

## Test

`src/recomp/fn_0C15D_test.c`, 4000 cases: DS 0x2000; fn_04FB8 and fn_031FF recording stubs; fn_04FB8 sometimes rewrites the words and bytes copied after it; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`restore_screen_tables`, inferred from behavior. `fn_0C15D` stays as a one-line shim in `restore_screen_tables.c`.
