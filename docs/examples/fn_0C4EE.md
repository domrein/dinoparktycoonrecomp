# fn_0C4EE (linear 0x0C4EE)

Draws image 3 of the image table at ds:0x57C centred on the 320x200 screen (unless ds:[0x3C5E] == 0xFFFF) and marks the rectangle dirty. Proposed name `draw_centred_image3` (inferred from behavior). fn_0C4EE stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 35, depth 3. Categories A and D: argument 320 to the stride setter and centring on 0xA0 / 0x64.

## Behavior

Far, entry 0B29:125E, no arguments, 6 bytes of locals, SI/DI saved.

1. SI = 3. Width = word ds:[0x57C + 3*0x19], height = byte ds:[0x57E + 3*0x19] (the index is formed with IMUL, so CF/OF come from it).
2. x (DI) = 0xA0 - width/2, y = 0x64 - height/2, signed halving (cwd / sub / sar 1).
3. If ds:[0x3C5E] != 0xFFFF: fn_0DC3F(DG_FONT_ID); set_plane_stride(0x140); fn_10224(3, 0, x, y, 0); fn_0C33E(DG_SCROLL + x, y, width, height) via push cs + near call; fn_0DC76().
4. Restore DI, SI, BP; retf.

The lifted body continues past the retf into fn_0C596, fn_0C5AC, fn_0C5D0 and fn_0C5DF. Each has its own dispatch entry and its own function in the gen file, so they stay as they are (playbook section 4, case b). Ghidra (1b29:125e, ok) agrees.

## Callers checked

recomp_007.c:3184 and :4881, recomp_009.c:6849, recomp_013.c:5650 and :7001 (far calls, from fn_0D885, fn_0E7F5, fn_17257, fn_28DF1, fn_29A05) and the dispatch table. The test compares everything.

## Plan

Test first with fn_031FF, fn_0DC3F, fn_0B099, fn_10224, fn_0C33E and fn_0DC76 stubbed (arguments, SP, scripted AX/DX). Random image sizes (including odd and negative widths), state word, scroll and stack-check outcome. Clean body: named locals, a centring helper and a far-call helper.

## Results

src/recomp/fn_0C4EE_test.c: 4000 cases pass. Full CPU, full memory and the event log match. A mutation check (0x64 changed to 0x65) fails the test as expected.

## Widescreen

The image is centred on the literal 0xA0 (x) and 0x64 (y), the 320x200 centre, and the stride is forced to the literal 0x140 before drawing. The dirty rect adds DG_SCROLL to x, so it is in park coordinates. All unchanged.

## Deviations from original

None.

## Name

`draw_centred_image3`, inferred. Image 3's meaning (a banner or a "paused" picture?) is not known. No symbol.

## Open questions

- What image 3 is, and what ds:[0x3C5E] == 0xFFFF means (it is also the state word that save_period_snapshot compares with 5).
- fn_0DC3F / fn_0DC76 bracket the drawing here and in checkbox. Maybe begin/end paint (hide/show cursor?). Not traced.
- fn_10224 arguments (id, 0, x, y, 0): the two zero words are unknown.
