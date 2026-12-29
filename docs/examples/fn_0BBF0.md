# fn_0BBF0 — add_bottom_bar_icon (inferred)

Linear address 0x0BBF0.

## Behavior

Far, arguments x, y, icon id. If ds:[0x95F3] == -1, ds:[0x95F3] = ds:[0x3C54]. Searches the ds:[0x3D0F] 8-byte icon definitions at ds:0x3C9F for the id; if found, add_hotspot fn_0B977(x, y, x + ds:[0x95F7] - 1, y + ds:[0x95F5] - 1, id, def[+4], def[+6]), appends icon record ds:0x9139[ds:[0x3C56]] (id, def[+2], state 1, def[+4], def[+6]), increments ds:[0x3C56] and clears ds:[0x3D11]. Called from layout_bottom_icon_bar, type6_control_handler and setup_staff_screen.

## Test

`src/recomp/fn_0BBF0_test.c`, 4000 cases: DS 0x2000; fn_0B977 and fn_031FF recording stubs; ds:[0x95F3] -1 or other; definition count 0..6 or 0xFFFF; ids from a small set; icon count 0..14; fn_0B977 sometimes changes ds:[0x3C56] and definition words +2/+4/+6 re-read after the call; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`add_bottom_bar_icon`, inferred from behavior. `fn_0BBF0` stays as a one-line shim in `add_bottom_bar_icon.c`.
