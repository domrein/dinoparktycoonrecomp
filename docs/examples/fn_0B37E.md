# fn_0B37E — draw_month_widget (inferred)

Linear address 0x0B37E.

## Behavior

Far, entry 0B29:00EE. No arguments. If byte ds:[0x3C68] (month widget
shown) != 0: sprite = month ds:[0xCCFE] + 0x27, or 0x27 if > 0x32 (signed);
push_font(ds:[0x9AAB]); draw_shape_and_mark_dirty(sprite, 3, DG_SCROLL +
ds:[0x95ED], ds:[0x95EB], 0); if word ds:[0x3C6F] != -1, draw sprite
ds:[0x3C6F] + 0x21 the same way, increment ds:[0x3C6F], and set it to -1 when
it reaches 6; pop_font().

Widescreen: the x position is DG_SCROLL + ds:[0x95ED]; no hardcoded width.

## Test

src/recomp/fn_0B37E_test.c, 4000 cases. push_font, pop_font, draw_shape_and_mark_dirty and fn_031FF are recording stubs; ds:[0x3C68], the month and ds:[0x3C6F] vary over all paths. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

draw_month_widget, inferred from behavior. fn_0B37E stays as a one-line shim in draw_month_widget.c.
