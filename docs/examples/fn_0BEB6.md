# fn_0BEB6 — get_icon_state (inferred)

Linear address 0x0BEB6.

## Behavior

Far, one word icon id. AX = find_park_item_index fn_0BBB0(id); if -1, AX = -1, else AX = the state word (+4) of that icon record, ds:[0x913D + index*10]. Called from park_frame, store_screen_handler and dinomart_screen_handler.

## Test

`src/recomp/fn_0BEB6_test.c`, 4000 cases: DS 0x2000; fn_0BBB0 and fn_031FF recording stubs; fn_0BBB0 returns -1 in 1 of 4 calls, else index 0..14, and sometimes writes the state word read afterwards; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`get_icon_state`, inferred from behavior. `fn_0BEB6` stays as a one-line shim in `get_icon_state.c`.
