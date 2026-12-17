# fn_0EC68 (linear 0x0EC68)

Cleaned body of the routine that loads picture n from a picture library file into the end of the offscreen buffer, unpacks it and draws it at (x, y) in the 640-wide buffer. The name `draw_library_picture` is inferred from behavior. `fn_0EC68` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 53 (survey categories A and C: `set_plane_stride(0x280 / 0x140)` and the 0xFA00 = 320 * 200 buffer end), depth 7.

## Behavior

Far, entry `0D88:13E8`. Arguments: `[bp+6]/[bp+8]` far file name, `[bp+0xA]` picture index n, `[bp+0xC]` x, `[bp+0xE]` y. The 195E helpers look like the C runtime: fn_196CF fopen, fn_19767 fread, fn_19801 fseek, fn_1972E fclose; fn_05E49 strcmp, fn_05BE8 sprintf; fn_017DD shifts DX:AX left by CL.

1. `f = fopen(name, ds:0x3FBD)`; read a 4-byte tag (`[bp-0x16]`, NUL at `[bp-0x12]`) and a 4-byte count; count = (count << 2) - 1.
2. If (long)n is not below count (unsigned 32-bit compare), it returns at once; the file is left open, as in the lift.
3. `fseek(f, n * 4 + 4, 0)`, read the 4-byte offset, `fseek(f, offset, 0)`.
4. If the tag equals `ds:0x4112`: read the 4-byte size and `fread` size bytes to `ds:[0xA242]:(ds:[0xA240] + 0xFA00 + 4 - size)`, the end of the 64000-byte buffer. Otherwise `sprintf(msg, ds:0x4256, tag, name)` and `fn_0F4FE(msg)`.
5. `fclose(f)`. Then the picture header at that address (on the error path the pointer `[bp-8]/[bp-6]` is never set and the lift reads whatever the stack holds; kept): width (rounded up to even in SI, raw in `[bp-0xE]`), height (DI), a 0x300-byte palette, then a word `[bp-0x10]`.
6. `fn_0EA3E(data, buf + 4, [bp-0x10], 0, w)` and `fn_0E7C8(buf, w, h)` (both near calls in segment 0D88).
7. `set_plane_stride(0x280)`; when `ds:[0xA27E]` is nonzero `blit_transparent_to_mode_x(buf, 0, 0, x, y, raw w, h, 2)`, else the clipped transparent bitmap blit `fn_0B198(buf, 0, 0, far ds:[0xA0BF], x, y, w, h)`; `set_plane_stride(0x140)`.

The dead stores `[bp-0x28] = 0xA410` / `0xFA00` and `[bp-0x26] = 0` are kept: they land in stack memory, which the test compares.

## Callers checked

- 19 direct callers (recomp_009.c 6895..7306, recomp_011.c 8549 and 8741, recomp_012.c 7115, 12238, 12279, recomp_013.c 2649 and 2919), each followed by `add sp, 0xA`; the test compares the whole state anyway.
- Dispatch entry 0x0EC68.

## Test

`src/recomp/fn_0EC68_test.c`, 3000 cases. All thirteen callees and the stack check are recorded stubs (order, SP and pushed words compared). The fread stub stores the long 1 in a quarter of the cases (so n is out of range in about half of those) and the strcmp stub returns 0 in half, so both the early return, the tag-match and the error path run; random stack contents drive the width parity; n is 0..7 in half the cases and ds:[0xA27E] is zeroed in a quarter. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- The picture is read to the end of a **0xFA00 (64000 = 320 x 200)** byte buffer at ds:[0xA240]: a larger screen buffer needs this offset to grow too.
- `set_plane_stride(0x280)` for the draw, then `set_plane_stride(0x140)`: the stride is reset to **320**, not to its previous value (same pattern as fn_10176 / fn_1CA93).

## Deviations from original

None.

## Name

`draw_library_picture`, inferred from behavior (tagged library file, an offset table indexed by n, picture header with a 0x300-byte palette, unpack, blit).

## Open questions

- On a tag mismatch the lift still unpacks from an uninitialised pointer. Is that path ever taken in practice?
- The range check compares n with (count << 2) - 1, not count - 1. Is the count field in quarters, or is this a bug in the original?
