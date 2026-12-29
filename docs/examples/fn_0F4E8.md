# fn_0F4E8 — set_palette_color_count (inferred)

Linear address 0x0F4E8.

## Behavior

Far, entry 0F0B:0438; reached by near calls that push CS and 0xFFFF. Argument: word ss:[bp+6]. BP saved. Stack check.

Stores the argument word in ds:[0xA280], the palette colour count. init_graphics_driver passes 0x100. fade_out_palette, fade_in_palette and restore_saved_palette upload the palette only when ds:[0xA280] is 0x100.

The lifted body sets cpu->cs to SEG_0D88 although the entry is in segment 0F0B; kept as lifted.

The name set_palette_color_count is inferred from behavior. fn_0F4E8 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants (0x100 is the colour count).

## Callers checked

- init_graphics_driver.c (fn_0F0C5): near calls at linear 0x0F275 and 0x0F40A, argument 0x100.
- load_picture_slot.c (fn_0F033): near calls 0x04B5 (two sites).
- Dispatch table entry 0x0F4E8.

## Test

Fidelity test for set_palette_color_count (fn_0F4E8). Argument random or 0x100; ds:[0xA280] random. fn_031FF recording stub. Stack check both ways. Return IP 0xFFFF, 0 and a real IP.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: stack check both ways; the single path. Every branch and exit reached.

## Deviations from original

none

## Name

set_palette_color_count, inferred from behavior. fn_0F4E8 stays as a one-line shim in set_palette_color_count.c.
