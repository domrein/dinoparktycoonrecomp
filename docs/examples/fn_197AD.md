# fn_197AD — write_file (inferred)

Linear address 0x197AD.

## Behavior

Far routine (`195E:01CD`), arguments `fp` (`ss:[bp+6]:[bp+8]`), `buf` (`ss:[bp+0xA]:[bp+0xC]`), and `count` (`ss:[bp+0xE]`). Calls CRT `fwrite` (`fn_04A5F(buf, 1, count, fp)`), saves `AX` into local `ss:[bp-2]`, and returns.

## Test

`src/recomp/fn_197AD_test.c`, 4000 cases. Random far pointers and byte counts, stubbing `fn_031FF` and `fn_04A5F`. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

write_file, inferred from behavior. fn_197AD stays as a one-line shim in write_file.c.
