# fn_0E7C8 — set_picture_header_size (inferred)

Linear address 0x0E7C8.

## Behavior

Far, entry 0D88:0F48; reached by near calls that push CS and 0xFFFF. Arguments: far pointer to a picture header ss:[bp+6]:[bp+8], width ss:[bp+0xA], height ss:[bp+0xC]. BP saved. Stack check. Width and height are loaded into DX and CX before the stack check.

Writes the 4-byte picture header (width word, height word):
- width != 0xFFFF: header[0] = width;
- height != 0xFFFF: header[1] = height.

A value of 0xFFFF leaves that header word unchanged (load_picture passes 0xFFFF for the width when its keep-width byte is set).

The name set_picture_header_size is inferred from behavior. fn_0E7C8 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- load_picture.c (fn_0E7F5): near calls at linear 0x0E9A9, 0x0E9BF and 0x0EA05.
- draw_library_picture.c (fn_0EC68): near call at linear 0x0EE68.
- No caller reads registers after the call; the writes to the header are the result.
- Dispatch table entry 0x0E7C8.

## Test

Fidelity test for set_picture_header_size (fn_0E7C8). Header at 3000:0100; width and height 0xFFFF or random, including both 0xFFFF. fn_031FF recording stub. Stack check both ways. Return IP 0xFFFF, 0 and a real IP.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: width written and skipped; height written and skipped; stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

set_picture_header_size, inferred from behavior. fn_0E7C8 stays as a one-line shim in set_picture_header_size.c.
