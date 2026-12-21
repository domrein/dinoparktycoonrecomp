# fn_0EA3E — unpack_rle_bytes (inferred)

Linear address 0x0EA3E.

## Behavior

Far routine (`0D88:11BE`), arguments `src` (`ss:[bp+6]:[bp+8]`), `dst` (`ss:[bp+0xA]:[bp+0xC]`), 32-bit `remaining_len` (`ss:[bp+0xE]:[bp+0x10]`), and `width` (`ss:[bp+0x12]`). If `(int16_t)width <= 0x40`, copies `remaining_len.lo` bytes via `memcpy` (`fn_04FB8`). Otherwise decodes PackBits RLE runs from `src` to `dst` while `(int32_t)remaining_len > 0`.

## Test

src/recomp/fn_0EA3E_test.c, 4000 cases. Exercises `width <= 0x40` (memcpy stub), zero/negative 32-bit lengths, literal runs, RLE repeat runs (including `0x80` control bytes), and random buffer offsets in disjoint segments `0x3000` and `0x4000`. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

unpack_rle_bytes, inferred from behavior. fn_0EA3E stays as a one-line shim in unpack_rle_bytes.c.
