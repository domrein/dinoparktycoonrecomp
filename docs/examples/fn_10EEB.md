# fn_10EEB — unlock_font_handles (inferred)

Linear address 0x10EEB.

## Behavior

Far call, no arguments, no frame. unlock_handle fn_2F5A7(ds:[0xA2EE]:[0xA2F0]) (font 0 record handle) then fn_2F5A7(ds:[0xA380]:[0xA382]) (font 1 record handle, 0xA2EE + 0x92).

## Callers checked

run_game_state_machine calls it after its state loop; dispatch table.

## Test

`src/recomp/fn_10EEB_test.c`, 4000 cases: DS 0x2000; callees and fn_031FF recording stubs. First unlock stub rewriting the font 1 handle; both stack-check paths. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Screen constants

None in this function.

## Deviations from original

none

## Name

`unlock_font_handles`, inferred from behavior. `fn_10EEB` stays as a one-line shim in `unlock_font_handles.c`.
