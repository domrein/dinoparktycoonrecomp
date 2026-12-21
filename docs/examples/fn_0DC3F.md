# fn_0DC3F — push_font (inferred)

Linear address 0x0DC3F.

## Behavior

Far, entry 0D88:03BF. Argument: font id at ss:[bp+6]. SI saved.

SI = current font id ds:[0x3F62]. If depth ds:[0x3F68] < 10 (signed), store SI
at ds:0xA0CC[depth] and increment the depth. fn_0DBF1(font id). AX = SI.

## Test

src/recomp/fn_0DC3F_test.c, 4000 cases. fn_031FF and fn_0DBF1 are recording stubs. Depth 0..9, 10, above 10, negative or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

pop_font (fn_0DC76) appended after the retf kept only in the commented lifted copy

## Name

push_font, inferred from behavior. fn_0DC3F stays as a one-line shim in push_font.c.
