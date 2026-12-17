# fn_1E47D (linear 0x1E47D)

Cleaned body of the routine that copies a caption string into a local buffer, draws it centred in a span of the given width and marks the drawn span. The name draw_centered_caption is inferred from behavior. fn_1E47D stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 40 (ledger order 607, depth 6, categories B and C): it sets the clip rectangle to (0, 0, 0xC7, 0x27F) and then (0, 0, 0xC7, 0x13F), hardcoded screen bottom, world right and screen right edges, and adds DG_SCROLL to the marked x.

## Behavior

Far, C convention, five words: [bp+6] mode for fn_1101A, [bp+8] left x, [bp+0xA] y, [bp+0xC] span width, [bp+0xE] for fn_0C434. Locals: [bp-0x1A] 0x14-byte string buffer, [bp-6] end x, [bp-4] text x, [bp-2] colour. Stack check through fn_031FF.

colour = fn_0C5D0() ? 0xFD : 0xF5; fn_10032(0, 0, 0xC7, 0x27F); fn_10032(0, 0, 0xC7, 0x13F); fn_10F17(0); fn_05E79(buffer, fn_21D62(ds:[0xBAD4] far)) (far DX:AX source); text x = x + (width - fn_10FD9(buffer)) / 2, signed, toward zero; end = fn_1101A(buffer, text x, y, mode, colour in AL with AH left from the division); fn_0C434(text x + DG_SCROLL, y, end - text x, [bp+0xE]).

## Callers checked

- Five near/far call sites in recomp_011.c (3611, 3654, 3683, 3732, 6428). None reads a register this routine leaves; the test compares everything anyway.
- Dispatch table entry 0x1E47D.

## Test

src/recomp/fn_1E47D_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and all eight callees stubbed. Compared: every CPU field, the whole memory image (locals, buffer address) and the event log.

## Deviations from original

None.

## Name

draw_centered_caption, inferred from behavior: copy, measure, centre in a span, draw, mark. The callees keep their fn_ names here (fn_1101A probably draws a string from a buffer, fn_10FD9 measures it, fn_0C434 marks a world-space span); not renamed in this PR.

## Open questions

- Is fn_10032 a clip-rectangle setter (its four arguments match ds:[0xA282..0xA288] top, left, bottom, right in fn_10224)? Not traced here.
- The first fn_10032 call (right edge 0x27F) is overwritten immediately by the second (0x13F) unless fn_10032 has side effects beyond storing the rectangle.
