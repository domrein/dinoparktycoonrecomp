# fn_1F6A5 — `food_purchase_affordability` (inferred)

Linear address `0x1F6A5` (`1D0A:2605`). Far. One argument: `ss:[bp+0x6]`, a byte passed on to `fn_0C392` as the picture map (AH is whatever the caller left). No frame. Reached by fall-through from the data after `fn_1F5FF` and through dispatch entry `0x1F6A5`.

## Behavior

- Food page `ds:0x5EE1`, item `ds:0x5EDF` (0xFFFF = none). Slot k = page * 3 + item.
- Food prices `ds:0x5EB9[k]`; food stock `ds:0x6F94[k]`; saved copy of the stock `ds:0xB9E4[k]`; working cash int32 `ds:0xBAD4` / `ds:0xBAD6`; x / y `ds:0xBA4C` / `ds:0xBA4E`.
- When an item is selected:
  - if saved count > stock (signed 16-bit): `fn_0C392(0, arg, 0x3E, y + 9, 0)`;
  - if price (sign-extended) <= working cash (signed 32-bit): `fn_0C392(1, arg, 0x6D, y + 9, 0)`;
  - always: `fn_0C392(2, arg, x, y, 0)`.
- Always ends with `fn_1FFA3` (update_flyby_critter) and `fn_1E440` (push cs / near calls).

## Callers checked

- Fall-through from the bytes after `fn_1F5FF` (`recomp_011.c`) and dispatch entry `0x1F6A5`.

## Test

`src/recomp/fn_1F6A5_test.c`, 4000 cases. `fn_031FF`, `fn_0C392`, `fn_1FFA3` and `fn_1E440` stubbed. Item none / selected, page and item 0..2 plus out-of-range values, saved/stock/price/cash swept around each other, negatives and random values. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`food_purchase_affordability`, inferred from behavior. `fn_1F6A5` stays as a one-line shim.
