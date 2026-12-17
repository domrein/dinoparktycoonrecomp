# fn_10AE8 (linear 0x10AE8)

Loads font n: it allocates and locks a buffer, loads the glyph sheet into it, and measures each 8x8 glyph's width into the 0x92-byte font record at ds:0xA2EE + n*0x92. Proposed name `load_font` (inferred from behavior). fn_10AE8 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 58 (ledger order 732), depth 12, 193 instructions. The survey puts it in category C for `mov word ds:[0xA2DE], 0xC8`, but that line is in fn_10C86, the routine after this one's retf. This body has no screen constant.

## Behavior

Far, entry 10AE:0008. One word argument, n, at [bp+6]. 0x22 bytes of locals; SI and DI are saved.

1. The record is at ds:(0xA2EE + n*0x92), computed with IMUL and ADD. Its far pointer is kept at [bp-4].
2. Set +8 = 0x2008. The handle +0 = fn_2EF2B(+8, 0, 0x20, 0, 0); the pointer +4 = fn_2F498(handle).
3. Call fn_0E7F5(0x42CA, ds, pointer, AX with AL=0, AX with AL=1, n). The two AX words keep whatever AH was.
4. The sheet starts with W and H. Set +0xA = W*H (low word of IMUL). The rows are (H>>3) glyph rows; the columns are (W>>3) glyphs per row. The comparisons are unsigned.
5. Each glyph's width starts at 0. For each of its 8 lines, columns 7 down to the current width are scanned; the first nonzero pixel at column c sets width = c + 1. The pixel is at pointer + 4 + cell + line*W + c. Widths go to +0x12 + glyph, one byte each; the widest is tracked with a signed comparison.
6. Then:
   - +0x32 = widest/2 (cwd / sub / sar), as a byte
   - +0xC = 1
   - fn_2F5A7(handle)

The lifted body runs past its retf into fn_10C86, which has its own dispatch entry (playbook section 4, case b). Ghidra (20ae:0008, ok) agrees.

## Callers checked

fn_10C86 calls it four times (push cs, near call; recomp_008.c:1173/1180/1238/1245), and it is in the dispatch table. The test compares everything.

## Plan

Test first, with these stubs:
- fn_2EF2B: scripted handle
- fn_2F498: a pointer into test memory
- fn_0E7F5: writes a random glyph sheet, mostly multiples of 8, sometimes odd sizes, with sparse pixels
- fn_2F5A7: records the call

## Results

src/recomp/fn_10AE8_test.c: 1500 cases pass. Full CPU, full memory and the event log match.

Four mutations each fail the test:
- width = c instead of c + 1
- 7 lines instead of 8
- loaded flag = 2
- the AL=1 argument changed to 2

## Widescreen

None in this body. The survey's 0xC8 belongs to fn_10C86 (next in the slice). There, ds:[0xA2DE] = 200 is the width of a 200x10 text scratch bitmap (0x7D4 = 2004 bytes), which matches wrap_text_lines' default width of 200. It is not the screen height.

## Deviations from original

None.

## Name

`load_font`, inferred. No symbol.

## Open questions

- fn_0E7F5's arguments 0x42CA (a resource file name in DGROUP?), AL 0 / AL 1 and n are not traced.
- Record field +0x8 (0x2008) is the allocation size: a 2004-byte sheet plus a header?
