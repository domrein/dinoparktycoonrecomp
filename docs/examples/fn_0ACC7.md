# fn_0ACC7 — copy_far_bytes (inferred)

Linear address 0x0ACC7.

## Behavior

Far, 091D:1AF7. Copies ss:[bp+0x12] bytes from the source far pointer to the destination far pointer (rep movsb). Quirk: AX is loaded from ss:[bp+0x12] after BP is restored, so it is the caller's ss:[bp+0x12]; DX = 0. No reference to this entry found in the executable.

## Test

`src/recomp/fn_0ACC7_test.c`, 4000 cases: source in 0x2000, destination in 0x3000; counts 0..599; random caller BP (sometimes near the frame); both DF values. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`copy_far_bytes`, inferred from behavior. `fn_0ACC7` stays as a one-line shim in `copy_far_bytes.c`.
