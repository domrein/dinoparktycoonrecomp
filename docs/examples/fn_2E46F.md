# fn_2E46F — `sell_park_value` (inferred)

Linear address `0x2E46F` (`28FF:547F`). Far. No arguments, no frame. SI saved.

## Behavior

- Pen records: 10 x 0x14 bytes at `ds:0x4384`; +0x0A (`ds:0x438E`) pen field, +0x0E (`ds:0x4392`) species (0xFFFF none), +0x10 (`ds:0x4394`) dino count.
- Species price int32 at `ds:0x4550` (stride 0x1A). Land type `ds:0x6FAE`; pen prices `ds:0x5A3E`; year `ds:0xCCFC`. Building counts `ds:0x6FA6`, prices `ds:0x6875`. Loan `ds:0xBFBB`. Committed cash `ds:0x5C3A`, working cash `ds:0xBAD4`.
- committed cash += for each pen with field > -2 (signed): pen_price[land] * (year + 10) / 10;
- committed cash += for each pen with a species: species_price * count * (rand % 50 + 50) / 100;
- committed cash -= loan;
- committed cash += for building types 0..3: count[i] * price[i] * (year + 5) / 10;
- working cash = committed cash.

## Callers checked

- `fn_22A6D` (office status report, `recomp_012.c`) and dispatch entry `0x2E46F`.

## Test

`src/recomp/fn_2E46F_test.c`, 4000 cases. `fn_031FF` and `fn_01B4D` stubbed; `fn_0172F` and `fn_0163F` are recording stubs doing the `longmath.c` arithmetic; `catz_div0` fails the test if reached. Pen fields, species, counts, land, year, buildings, loan and cash swept through edge and random values. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`sell_park_value`, inferred from behavior. `fn_2E46F` stays as a one-line shim.
