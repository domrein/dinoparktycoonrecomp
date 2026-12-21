# fn_0DC76 — pop_font (inferred)

Linear address 0x0DC76.

## Behavior

Far, entry 0D88:03F6. No arguments, no frame.

If depth ds:[0x3F68] != 0: decrement it and fn_0DBF1(ds:0xA0CC[depth]).

## Test

src/recomp/fn_0DC76_test.c, 4000 cases. fn_031FF and fn_0DBF1 are recording stubs. Depth 0, 1..10 or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

pop_font, inferred from behavior. fn_0DC76 stays as a one-line shim in pop_font.c.
