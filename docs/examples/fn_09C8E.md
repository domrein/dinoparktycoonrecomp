# fn_09C8E — draw_brush_mode_x (inferred)

Linear address 0x09C8E.

## Behavior

Far, entry 091D:0ABE, driver slot ds:[0xA25C] (Mode X). Arguments:
  ss:[bp+0x6]:[bp+0x8]  far pointer to the brush / sprite
  ss:[bp+0xA]           window index (segment cs:[0x2E + 2*index])
  ss:[bp+0xC]           x
  ss:[bp+0xE]           y
  ss:[bp+0x14]          rows to skip at the top
  ss:[bp+0x16]          rows to draw (last row = y + this)
  ss:[bp+0x18]          mirror flag (nonzero: mirrored)
ES, SI, DI and DS are saved. DS and ES start as DGROUP 0x3020.

Draws a brush stored as a byte stream (pointer at +9 of the brush)
with planar pixel data (pointer at +0xD). Command bytes:
  0x00        end of brush
  bit 0x80    end of row
  bit 0x40    literal run of (b & 0x3F) pixels, drawn by fn_09DC7
              (BL = length, CX = x); AX returns the advance
  otherwise   transparent skip of (b & 0x3F) pixels
Skips and runs advance x to the right, or to the left when mirrored;
mirrored drawing starts at x + width - 1 (width word at +0 of the
brush). The first ss:[bp+0x14] rows are skipped without drawing; the
rest are drawn until the last row y + ss:[bp+0x16].

Graphics controller mode register: bits 0, 1 and 3 cleared. Row offset
cs:[0xA] = y * plane stride cs:[0x2C].

The lifted body is followed by unreachable code past its retf: a copy
of fn_09DC7 (the run drawer) and its unrolled compiled-blit tables.

The name draw_brush_mode_x is inferred from behavior. fn_09C8E is a
one-line shim.

## Test

src/recomp/fn_09C8E_test.c, 4000 cases. Arguments: brush far pointer, window index, x, y, skip rows, rows, mirror flag. The brush header is at 3800:0100: width word +0, command stream far pointer +9, pixel data far pointer +0xD. The command stream (3900:0200) holds random command bytes with row ends and ends with 0 within 120 bytes. Window segments cs:[0x2E + 2*i] point at 0x5000 + 0x100*i and the plane stride cs:[0x2C] is 20..100. fn_09DC7 (run drawer) is a recording stub returning a small advance in AX. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs (port I/O included) compared against a verbatim lifted copy.

## Deviations from original

The lifted body is followed by unreachable code past its retf (a copy of fn_09DC7 and its compiled-blit tables). The cleaned body ends at the retf.

## Name

draw_brush_mode_x, inferred from behavior. fn_09C8E stays as a one-line shim in draw_brush_mode_x.c.
