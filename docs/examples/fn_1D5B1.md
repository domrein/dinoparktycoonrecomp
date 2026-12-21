# fn_1D5B1 — `warn_cart_overspent` (inferred)

Linear address `0x1D5B1` (`1D0A:0511`). Far. No arguments, no frame. Returns AX: 1 = OK, 0 = the cart is overspent.

## Behavior

- Working cash: int32 at `ds:0xBAD4` / `ds:0xBAD6` (balance while shopping).
- Committed cash: int32 at `ds:0x5C3A` / `ds:0x5C3C` (balance before shopping).
- If working cash < 0 and committed cash >= 0 (both signed 32-bit), show STRINGS.DAT `0x99` ("Hey there! Where do ya think you're going? You don't have enough cash for all this! Return some items or cancel your order.") via `fn_195ED(0x99, 0, 0, 0)` and the message box `fn_13336`, and return 0.
- Otherwise return 1.
- Quirk kept: the low-word tests `cmp low, 0; jae` / `jb` can never take the negative side (an unsigned word is never below 0). Harmless, since a value with high word 0 is never negative.

## Callers checked

- `fn_1DFF3` (land purchases), `fn_1F773` (food shop), `fn_23B05` (store): each calls it on the done button and skips the commit when it returns 0. Plus dispatch entry `0x1D5B1`.

## Test

`src/recomp/fn_1D5B1_test.c`, 4000 cases. `fn_031FF`, `fn_195ED` and `fn_13336` stubbed and recorded. Working and committed cash swept through negative, zero, positive and boundary values. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`warn_cart_overspent`, inferred from behavior. `fn_1D5B1` stays as a one-line shim.
