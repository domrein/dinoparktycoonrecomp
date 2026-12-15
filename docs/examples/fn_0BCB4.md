# fn_0BCB4 (linear 0x0BCB4)

Cleaned body of 0B29:0A24. It draws the panel for the icon bar at the bottom of the screen, processes a 0xFFFF-terminated list of words, then places ds:[0x3C56] icons (plus an optional leading one) side by side, centered on x 160 in the scrolled space. The name layout_bottom_icon_bar is inferred from behavior. fn_0BCB4 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 23: survey category D (UI layout: 0xC8 screen height and 0xA0 center). Depth 2; callees fn_031FF, fn_0B977, fn_0BBF0 and fn_0BA53. 32 callers.

## Behavior

Far, variable arguments: words from [bp+6] ending with 0xFFFF.

- slot = ds:[0x95F7] + 1; bar y = 0xC8 - ds:[0x95F5] - 1 (stored at ds:[0x95F9]); icon y = bar y, or the word at +2 of object record ds:[0x95F3] (16-byte records at ds:0x95FD; ds:[0x95F3] = 0xFFFF means none).
- ds:[0x95EB] = bar y - 3, then fn_0B977(0, ds:[0x95EB], ds:[0x95F7], ds:[0x95EB] + ds:[0x95F5], 0xF, far ds:0x3DD7): the panel.
- Each listed word w: fn_0BBF0(0, 0, w). The walk goes through a far pointer at [bp-4]/[bp-2] and leaves 0xFFFF in [bp+6].
- n = ds:[0x3C56], plus 1 when byte ds:[0x3C68] != 0. x = 0xA0 - (n * slot) / 2, halved toward zero (IMUL, CWD, SUB, SAR).
- Byte ds:[0x3C68] != 0: ds:[0x95ED] = x - 1 and fn_0BA53(0xF, DG_SCROLL + ds:[0x95ED], -1, -1); x += slot.
- For i in 0 .. ds:[0x3C56]-1 (signed compare): fn_0BA53(id at +8 of record ds:[0x95F3] + i, x + DG_SCROLL, icon y, 1); x += slot.
- ds:[0x3D11] = DG_SCROLL. Returns AX = DG_SCROLL; flags from the last cmp di, ds:[0x3C56].
- The three callees are reached by a near call with cs pushed (they return far).

## Callers checked

- 32 direct callers in recomp_009.c to recomp_013.c (`grep -n "fn_0BCB4(cpu)" src/recomp/gen/*.c`), plus the dispatch entry. With that many callers the test compares everything: registers, flags, memory and every callee call with its arguments.

## Test

src/recomp/fn_0BCB4_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for fn_0B977 (7 arguments), fn_0BBF0 (3) and fn_0BA53 (4), each returning scripted AX, BX, CX, DX, ES. Compared: every CPU field, the whole memory image and the event log. Cases vary the list length (0..5), ds:[0x3C56] in -1..6, ds:[0x95F3] = 0xFFFF or an index, and byte ds:[0x3C68].

## Deviations from original

None.

## Name

layout_bottom_icon_bar, inferred: a panel at 200 - height - 1, then icons placed slot by slot, centered on x 160, through fn_0BA53 with object ids from the 16-byte object records at ds:0x95FD. The ds:0x95EB..0x95F9 globals are recorded in GLOBALS.md as uncertain.

Widescreen: 0xC8 (screen height, SCREEN_H) and 0xA0 (center x, SCREEN_CENTER_X) are hardcoded; x is offset by DG_SCROLL. A wider screen needs the center from a config point. Unchanged.

## Open questions

- What fn_0BBF0 does with each listed word (likely enables or shows a button by id).
