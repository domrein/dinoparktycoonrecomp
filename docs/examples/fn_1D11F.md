# fn_1D11F — draw_right_cash_caption (inferred)

Linear address 0x1D11F.

## Behavior

Far, entry 1D0A:007F. No arguments, no frame.

draw_centered_caption(3, 0xFA, 0xBB, 0x35, 9, 0xFA), the cash caption for a view scrolled fully right.

## Test

src/recomp/fn_1D11F_test.c, 4000 cases. No arguments. fn_031FF and fn_1E47D are recording stubs. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

draw_right_cash_caption, inferred from behavior. fn_1D11F stays as a one-line shim in draw_right_cash_caption.c.
