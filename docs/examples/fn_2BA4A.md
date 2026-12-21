# fn_2BA4A — allocate_concession_staff (inferred)

Linear address 0x2BA4A.

## Behavior

Far call (also reached via near push-cs / call from `concession_staff_share`),
entry 28FF:2A5A. Arguments:
- `ss:[bp+0x6]` kind (0 or non-zero)
- `ss:[bp+0x8]` own concession count
- `ss:[bp+0xA]` other concession count
- `ss:[bp+0xC]` total staff to distribute (kept in BX)

SI and DI are saved; frame of 6 bytes (`[bp-2]` weight_b, `[bp-4]` weight_a,
`[bp-6]` result). If `own == 0`, returns `0`; if `other == 0`, returns `staff`.
Otherwise orders `(weight_a, weight_b)` by `kind`, subtracts full rounds of
`weight_a + weight_b` while `(int16_t)staff > 0`, splits any final partial
remainder with `half = staff / 2` (truncating toward zero) going to SI and
`staff - half` to CX, and returns `kind ? SI : CX` in AX.

## Test

`src/recomp/fn_2BA4A_test.c`, 4000 cases: `fn_031FF` is a recording stub.
Covers `own == 0`, `other == 0`, `kind == 0` and non-zero, `staff <= 0`,
exact multiples, and odd/even partial remainders with positive `own + other`
so the loop terminates. Stack at `8000:F000`. Full CPU (including flags),
full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

`allocate_concession_staff`, inferred from behavior and caller
`concession_staff_share`. `fn_2BA4A` stays as a one-line shim in
`allocate_concession_staff.c`.
