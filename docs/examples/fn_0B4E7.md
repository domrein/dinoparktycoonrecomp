# fn_0B4E7 — handle_ctrl_hotkeys (inferred)

Linear address 0x0B4E7.

## Behavior

Ctrl shortcuts while Ctrl is held (ctrl_key_down): scan code ds:[0x9AB3] 0x1F Ctrl-S toggles music and sound effects, 0x2D Ctrl-X exits with the farewell screen, 0x2F Ctrl-V shows the message at ds:0x3D1B, 0x32 Ctrl-M reinitialises the mouse.

## Test

src/recomp/fn_0B4E7_test.c, 4000 cases. Ctrl state, scan codes and the music/sound flags vary. Callees are recording stubs; every stub returns, including exit_with_farewell. ds:[0x3DE4] is 0 on a quarter of the
cases (stack check fires) else 0xFFFF, except where the function has no stack
check. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

handle_ctrl_hotkeys, inferred from behavior. fn_0B4E7 stays as a one-line shim in handle_ctrl_hotkeys.c.
