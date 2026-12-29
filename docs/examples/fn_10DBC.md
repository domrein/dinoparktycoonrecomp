# fn_10DBC — render_text_buffer (inferred)

Linear address 0x10DBC.

## Behavior

Far call. Argument: far string [bp+6]:[bp+8]. fill_bitmap_rect fn_0F7A8(ds:[0xA2E8]:[0xA2EA], 0, 0, ds:[0xA2DE], ds:[0xA2E2], 0xF5); y = word ds:[0xA2FA + ds:[0xA2EC] * 0x92] (font record field +0xC); AX = draw_string fn_1101A(string, 2, y, 0xFFFF, 0xF9); ds:[0xA2E0] = AX.

## Callers checked

blit_buffer_clamped_to_screen (fn_10E25) calls it with ds:[0x91D5..0x91D7] when the cached caption changes; dispatch table.

## Test

`src/recomp/fn_10DBC_test.c`, 4000 cases: DS 0x2000; callees and fn_031FF recording stubs. Font index 0, 1, 2 and random words; both stack-check paths. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Screen constants

None in this function.

## Deviations from original

none

## Name

`render_text_buffer`, inferred from behavior. `fn_10DBC` stays as a one-line shim in `render_text_buffer.c`.
