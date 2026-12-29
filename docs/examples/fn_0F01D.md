# fn_0F01D — set_palette_slot (inferred)

Linear address 0x0F01D.

## Behavior

Far, entry 0D88:179D. Argument: slot byte ss:[bp+6]. BP saved. Stack check.

Stores the argument byte in ds:[0x3FAF], the picture slot whose picture supplies the palette: load_picture_slot (fn_0F033) loads the palette only when byte ds:[0x3FAF] equals its slot argument.

The name set_palette_slot is inferred from behavior. fn_0F01D is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- Far calls at linear 0x26FFD, 0x27025, 0x27296 and 0x273A5 in DINOPARK.EXE, from run_picker_screen, draw_text_lines_panel, enter_theories_screen and related screens, with 0, 1 or 2.
- Dispatch table entry 0x0F01D.

## Test

Fidelity test for set_palette_slot (fn_0F01D). Argument random, sometimes 0, 1 or 2; ds:[0x3FAF] random. fn_031FF recording stub. Stack check both ways. Return IP 0xFFFF, 0 and a real IP.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: stack check both ways; the single path. Every branch and exit reached.

## Deviations from original

none

## Name

set_palette_slot, inferred from behavior. fn_0F01D stays as a one-line shim in set_palette_slot.c.
