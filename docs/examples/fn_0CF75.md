# fn_0CF75 — read_be16 (inferred)

Linear address 0x0CF75.

## Behavior

Far routine (`0C6A:08D5`), argument `const uint8_t far *ptr` at `ss:[bp+6]:[bp+8]`. Reads a 16-bit big-endian unsigned integer `((uint16_t)ptr[0] << 8) + (ptr[1] & 0xFF)` and returns it in `AX`.

## Test

src/recomp/fn_0CF75_test.c, 4000 cases. Arguments `ptr` in segment `0x3000` with random offsets (including `0xFFFF` wrap-around) and random byte contents. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

read_be16, inferred from behavior. fn_0CF75 stays as a one-line shim in read_be16.c.
