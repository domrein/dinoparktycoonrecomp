# fn_1E74D — draw_staff_hire_summary (inferred)

Linear address 0x1E74D (1D0A:1A43). Far call, no arguments. Frame of 0x16 bytes: right_x at ss:[bp-0x2], text width at ss:[bp-0x4], text buffer at ss:[bp-0xE], int32 total at ss:[bp-0x12], int32 cost at ss:[bp-0x16].

## Behavior

- total = 0. Font 0; right_x = 0x165; y = 0x4D - font height + 3.
- for si = 0..5: draw_staff_tab(si); sprintf(text, "%d", saved staff ds:0xB9F6[si]); draw right-aligned at right_x; y += 0xE.
- Font 1; right_x = 0x1F0; y = 0x4D - font height + 2.
- for si = 0..5: cost = (int32)saved count * wage ds:0x5D49[si] (fn_0163F); format_money; draw right-aligned; total += cost; y += 0xE.
- format_money(total); clear the total box (fn_0FA1E); draw total; fn_0C33E; fn_1E6DB.
- if saved staff ds:0xB9F6 differs from current staff ds:0x6F88 (12 bytes, fn_04F90): fn_0BF31(2, 1); else fn_0BF31(2, 0).

## Callers checked

- handle_object_panel_control fn_1ECE4 and setup_staff_screen fn_1EFD9.

## Test

src/recomp/fn_1E74D_test.c, 4000 cases. Saved counts and wages small or random. The stack is at 8000:F000. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

draw_staff_hire_summary, inferred from behavior. fn_1E74D stays as a one-line shim.
