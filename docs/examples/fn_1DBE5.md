# fn_1DBE5 — animate_land_screen (inferred)

Linear address 0x1DBE5. Far, entry 1D0A:0B45. No arguments. Frame of 0x12 bytes; SI and DI saved. Animation handler of the land (real estate) screen.

## Behavior

- DG_SCROLL (ds:0x3DEE) == 0 (land selection view): fn_1D786(); fn_1D8F3(); fn_1DAC2(); draw the three land sprite records ds:0xBA58 + di*0xA whose frame (+6) != -1.
- Otherwise (pen slot view): fn_24D83(); for each of the ten pens, if slot frame ds:0xBA76[di] != -1, draw the frame shape (DG_FONT + frame * 0x19) over the pen button, centred for later frames; frame 0x32 plays sound ds:0xBAA0; frames < 0x34 advance.
- DG_SCROLL == 0: fn_1E440(); return. DG_SCROLL == SCROLL_MAX: fn_1D11F().

Widescreen: the SCROLL_MAX macro is kept as in the lift. The unreachable tail after the retf (copies of tally_table_changes and setup_view_hotspots) is kept verbatim.

## Test

src/recomp/fn_1DBE5_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

animate_land_screen, inferred from behavior. fn_1DBE5 stays as a one-line shim. Cleaned body in src/recomp/animate_land_screen.c.
