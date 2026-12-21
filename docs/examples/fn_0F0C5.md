# fn_0F0C5 — init_graphics_driver (inferred)

Linear address 0x0F0C5 (0F0B:0015). Far call, no arguments, no frame. Called from startup fn_0C6A6.

## Behavior

- Calls fn_090C9, fn_06F48, fn_07488 (init_mouse), fn_07AC8(0x52, 0x1C), fn_07CAC.
- Allocates 0x100 bytes (handle ds:[0xA26E], pointer ds:[0xA27A]) and 0x16E8 bytes (handle ds:[0xA276], work buffer ds:[0xA240]).
- If video mode byte ds:[0x3C4A] == 3: saves the work buffer pointer at ds:[0xA0C3] and advances ds:[0xA240] by 4.
- Mode 4 (Mode X): installs the Mode X driver table at ds:[0xA254..0xA2C8], fn_0F4E8(0x100), set_virtual_width(320, 200, 0), ds:[0xA27E] = 1, clears windows 0 and 1, allocates 0xFBF4 bytes to ds:[0xA272]/ds:[0xA0BF], calls slot ds:[0xA2AA].
- Mode 3 (linear): installs the linear driver table, fn_0F4E8(0x100), ds:[0xA27E] = 0, clears window 0, slot ds:[0xA2AE] on the saved buffer, allocates 0x1F7E8 and 1000 bytes, slot ds:[0xA2AE] on ds:[0xA0BF], slot ds:[0xA2AA].
- Other modes install no table.
- fn_0881A(); ds:[0x3DE6] = 1; fn_10C86(); fn_13CA7(); fn_28FF0(); ds:[0x429B] = 1.

## Test

src/recomp/fn_0F0C5_test.c, 4000 cases. Mode byte 3, 4 and other values. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared.

## Deviations from original

None. The two near calls to fn_0F4E8 push cs first, so they are modelled as far calls.

## Name

init_graphics_driver, inferred from behavior. fn_0F0C5 stays as a one-line shim.
