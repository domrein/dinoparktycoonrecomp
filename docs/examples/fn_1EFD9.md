# fn_1EFD9 — setup_staff_screen (inferred)

Linear address 0x1EFD9 (1D0A:22CF). Far call, no arguments. Frame of 4 bytes: hotspot far pointer at ss:[bp-0x4]. Returns 0.

## Behavior

- ds:0x3C69 = 3; fn_0BB0B; register ds:0x5C28 hotspots from table ds:0x5A74 (stride 0x10).
- fn_0BA53(100, -1, -1, 0); fn_0BA53(0x65, -1, -1, 0).
- y = 0x4D - font height; for si = 0..5: hotspot (0x151, y, 0x1F6, y + 0xE, id si + 0x69) and draw_staff_tab(si); y += 0xE.
- layout_bottom_icon_bar(1, 4, 2, -1); hotspot 100 -> control 0xD; hotspot 0x65 -> control 0xE.
- for si = 0 .. ds:0x5E63 - 1: staff record +6 = 0, +0xA = 0, +8 = 0 if si == 2 else rand() % 50.
- for si = 0..7: ds:0xBA98[ds:0x5E65[si]] = fn_08DB7(far name at ds:0x5E67[si]).
- if current staff ds:0x6F88 equals saved ds:0xB9F6: fn_0BF31(2, 0). draw_staff_hire_summary fn_1E74D. Return 0.

## Callers checked

- handle_object_panel_control fn_1ECE4 (fallthrough entry).

## Test

src/recomp/fn_1EFD9_test.c, 4000 cases. Hotspot and staff type counts 0..6 or negative; picture indexes 0..7 or random. The stack is at 8000:F000. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

setup_staff_screen, inferred from behavior. fn_1EFD9 stays as a one-line shim.
