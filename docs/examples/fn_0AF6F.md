# fn_0AF6F (linear 0x0AF6F)

Cleaned body of the Mode X sprite blit at 091D:1D9F. It draws a bitmap into a Mode X window one plane at a time, with optional transparency (zero bytes skipped) and recolor (non-zero bytes replaced by one color). The name blit_sprite_mode_x is inferred from behavior. fn_0AF6F stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 3: survey category A (it reads the global plane stride cs:[0x2C]). Depth 0, a leaf with no callees.

## Behavior

Far. Arguments from [bp+6]: bitmap far pointer (offset, segment), source x [bp+0xA], window index [bp+0xC] into the segment table cs:[0x2E], [bp+0xE] unused, destination x [bp+0x10], destination y [bp+0x12], flags [bp+0x14], color byte [bp+0x16], mode [bp+0x18].

- Graphics Controller index 5 (mode register) gets its two write-mode bits cleared (out 0x3CE,5; in 0x3CF; and 0xFC; out 0x3CF).
- cs:[0x2A] = cs:[0x2C] (the global plane stride). cs:[0x1C] = the bitmap's first word (its row pitch).
- Source offset = ((x & cs:[m+0x1B57]) << (cs:[m+0x1B5B] & 31)) + ((x & cs:[m+0x1B5F]) << 3, or << 4 when mode != 0) + 4, with m = mode*2. The far pointer plus that offset is normalized so SI is 0..15.
- Destination = dest_x >> 2 + dest_y * cs:[0x2A] in the window segment cs:[0x2E + 2*window].
- Row count cs:[m+0x1B63] goes to cs:[0x1D9D] and is decremented per row (a count of 0 would run 65536 rows, as in the lift).
- Each row: four planes, starting at mask 1 << (dest_x & 3). For each plane, Map Mask (out 0x3C4, mask<<8|2), then every fourth source byte until the row end (row start + cs:[m+0x1B63]). A zero byte with flags bit 1 set is skipped (INC DI); otherwise it is stored. A non-zero byte with flags bit 0 set is replaced by the color byte. When the mask wraps from 8 to 1 the destination moves one byte right. After the row, destination += cs:[0x2A], source += cs:[0x1C].
- lodsb/stosb follow DF, as in the lift. Arguments, tables and cs:[0x2A]/cs:[0x1C] are re-read where the lift re-reads them.
- Exit: AL = last source byte (or color), AH = plane mask, BX = last row end, CX = (start mask << 8) | (dest_x & 3), DX = 0x3C4. SI, DI, DS, ES, BP popped. Flags: CF from add si, cs:[0x1C]; the rest from dec word cs:[0x1D9D].

## Callers checked

- `grep -n "fn_0AF6F" src/recomp/gen/*.c`: the only direct reference is the unreachable fallthrough after fn_0AE54's retf (recomp_006.c), plus the dispatch entry 0x0AF6F. It is reached through the driver table (ds:0xA240..0xA2C8) or dispatch, which cannot be enumerated, so the test compares everything.

## Test

src/recomp/fn_0AF6F_test.c, 600 cases on src/recomp/test/harness.h: every CPU field, the whole memory image, and the port and dispatch logs (the GC mode register read and write, every Map Mask write in order). Cases keep the row count 1..6 and the source x small, fill 16 KB at the bitmap with about half zero bytes, cycle the four flag combinations and both modes, and use random DF.

## Deviations from original

None.

## Name

blit_sprite_mode_x, inferred: it copies a bitmap into Mode X planes with transparency and recolor options. No symbol or caller proves it.

Widescreen: no screen-size constant. The row step is the global plane stride cs:[0x2C] (copied to cs:[0x2A]); dest_x >> 2 is the Mode X plane split. Nothing was changed.
