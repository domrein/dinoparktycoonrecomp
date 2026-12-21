# fn_1D14B — draw_bottom_cash_caption (inferred)

Linear address 0x1D14B.

## Behavior

Far (SEG_1D0A:00AB), no arguments, no frame. Called from fn_1BDA2 (mall
animation loop), update_pen_dinos and update_title_intro_frame.

- push_font(ds:[0x9AAB])
- draw_shape_and_mark_dirty(8, 3, ds:[0x3DEE] + 2, 0xB4, 0)
- pop_font()
- draw_centered_caption(3, 5, 0xB8, 0x46, 0xC, 0) (push cs / near call)

draw_centered_caption formats ds:[0xBAD4] (working cash); the name is inferred.

## Test

`src/recomp/fn_1D14B_test.c`, 4000 cases: scroll ds:[0x3DEE] 0..0x140 and random, font id, stack-check limit, return address. fn_031FF, fn_0DC3F, fn_0C392, fn_0DC76 and fn_1E47D are recording stubs. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

draw_bottom_cash_caption, inferred from behavior. fn_1D14B stays as a one-line shim in draw_bottom_cash_caption.c.
