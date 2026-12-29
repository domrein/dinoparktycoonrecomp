# fn_2D34A — plural_suffix_for_name (inferred)

Linear address 0x2D34A.

## Behavior

Far (retf), entry 28FF:435A. check_dino_escapes (fn_2D380) calls it
three times with push cs / near call when the dino count > 1. Argument:
species name far pointer [bp+6]:[bp+8]. Stack check.

len = far_strlen_or_zero(name) (fn_05EE3). If name[len - 1] == 's',
DX:AX = ds:0x709B ("es"), otherwise ds:0x708F ("s"). The caller appends
the suffix to the species name.

Original quirk, kept: for an empty name len is 0, dec ax gives 0xFFFF,
and the byte before the name is tested.

## Callers checked

check_dino_escapes, near calls at linear 0x2D40B, 0x2D571 and 0x2D6C0 (each preceded by push cs).

## Test

src/recomp/fn_2D34A_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. far_strlen_or_zero is a stub returning a scripted length: usually the real length, sometimes 0 (empty-name quirk) or a small random value. The last character is 's' in half the cases. Both suffix paths covered.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2D34A shim, which the test does not call.

## Deviations from original

None.

## Name

plural_suffix_for_name, inferred from behavior. fn_2D34A stays as a one-line shim in plural_suffix_for_name.c.
