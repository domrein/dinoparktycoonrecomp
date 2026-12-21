# fn_1E5D8 — draw_staff_tab (inferred)

Linear address 0x1E5D8 (1D0A:1538). Far call. Argument: staff type at ss:[bp+0x6]. Frame of 0x22 bytes: width 0xA5 at ss:[bp-0x2], height 0xE at ss:[bp-0x4], name buffer at ss:[bp-0x22].

## Behavior

- y = 0x4D - font height + type * 0xE; left x = 0x151.
- type == ds:0x5C2C (selected staff type, inferred): fill the tab (2, 0x151, y, 0xA5, 0xE, colour 0xF5); otherwise draw_bevel_panel(2, 0x151, y, 0xA5, 0xE).
- buffer = staff name, far pointer ds:0x5D4B[type] (stride 0x36).
- if strlen(buffer) > 10 (unsigned): fn_0604E(buffer, ds:0x5FF8 " ").
- Draw the buffer centred in the tab: x = 0x151 + 0xA5 / 2 - text width / 2, at y + 3, colour 0xF9.
- fn_0C33E(0x151, y, 0xA5, 0xE).

## Callers checked

- fn_1E74D and fn_1EFD9 (recomp_011.c).

## Test

src/recomp/fn_1E5D8_test.c, 4000 cases. The strcpy stub writes a short or long name; the length stub's result is sometimes <= 10 and sometimes > 10. Type 0..5 or random; ds:0x5C2C equals it half the time. Stack at 8000:F000. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

draw_staff_tab, inferred from behavior. fn_1E5D8 stays as a one-line shim.
