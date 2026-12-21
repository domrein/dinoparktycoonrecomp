# fn_10F4A — font_height (inferred)

Linear address 0x10F4A.

## Behavior

Far, entry 10AE:046A. No arguments, no frame.

Returns AX = word +0x10 of the current font record (far ds:[0xA2DA]), the
line height used by wrap_text_lines, message_box and control handlers.
ES:BX is left at the font record.

## Test

src/recomp/fn_10F4A_test.c, 4000 cases. fn_031FF is the harness stub. The font record pointer is random in segment 0x3000 or ds:0xA2EE. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

font_height, inferred from behavior. fn_10F4A stays as a one-line shim in font_height.c.
