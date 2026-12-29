# fn_0AC38 — copy_linear_block (inferred)

Linear address 0x0AC38.

## Behavior

Far, 091D:1A68. Normalizes two far pointers and copies A * B bytes as words (rep movsw), in 0x4000-word blocks when the product exceeds 64K. Slot ds:[0xA2BA].

## Test

`src/recomp/fn_0AC38_test.c`, 4000 cases: source in 0x2000, destination in 0x3000; products below and above 64K, zero, and 0xFFFF * 0x8001; unnormalized pointers; both DF values. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`copy_linear_block`, inferred from behavior. `fn_0AC38` stays as a one-line shim in `copy_linear_block.c`.
