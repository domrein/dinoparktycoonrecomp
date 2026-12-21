# fn_2C1BE — `concession_stock_decay` (inferred)

Linear address `0x2C1BE` (`28FF:2B2E`). Near call. No arguments, no frame. Saves SI (kind k = 0..2) and DI (amount moved).

## Behavior

VARS.DAT is the far buffer at `ds:0xBFC7` (segment `ds:0xBFC9`); vars[i] is the int32 at byte offset 4 * i.

- `ds:0x6F94` int16[3] food stock by kind (balance survey 2c, inferred); `ds:0x6F9A`, `ds:0x6FA0` int16[3] concession counts by kind (survey: concession code); `ds:0xB9E4`, `ds:0xB9EA`, `ds:0xB9F0` saved copies; `ds:0x6FAE` land type 0..2.
- for k = 0 .. 2:
  - d = ds:0x6F94[k] * vars[47 + k] / 100; ds:0x6F94[k] -= d; ds:0xB9E4[k] -= d
  - a = ds:0x6FA0[k] * vars[59 + 3k + land] / 100; ds:0x6F9A[k] += a; if ds:0x6F9A[k] > 999: a = ds:0x6F9A[k] - 999; ds:0x6F9A[k] = 999; ds:0xB9EA[k] += a; if ds:0xB9EA[k] > 999: ds:0xB9EA[k] = 999
  - d = ds:0x6F9A[k] * vars[50 + 3k + land] / 100; ds:0x6F9A[k] -= d; ds:0xB9EA[k] -= d
  - d = ds:0x6FA0[k] * vars[81] / 100; ds:0x6FA0[k] -= d; ds:0xB9F0[k] -= d
- Products use `fn_0163F` (32-bit multiply), quotients `fn_0172F` (signed 32-bit divide). What the three arrays hold exactly is not decoded (balance survey open question 3).

## Callers checked

- `fn_2DC93` (simulation step, `recomp_014.c`).

## Test

`src/recomp/fn_2C1BE_test.c`, 4000 cases. `fn_031FF` stubbed; `fn_0163F` and `fn_0172F` are recording stubs doing the `longmath.c` arithmetic. VARS at 0x2800:0x0100; slots 47..49, 50..58, 59..67, 81 zero, small, 100, negative or random; arrays and saved copies zero, small, around 999, negative or random; land 0..2 or random. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`concession_stock_decay`, inferred from behavior. `fn_2C1BE` stays as a one-line shim.
