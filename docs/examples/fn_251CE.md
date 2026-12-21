# fn_251CE — `refund_vegasaurus_selection` (inferred)

Linear address `0x251CE` (`234B:211E`). Far. No arguments, no frame.

## Behavior

1. `ds:0xBB14` = DG_SCROLL (`ds:0x3DEE`) + `SCREEN_W` + 1; `ds:0xBB18` = that minus 1. `SCREEN_W` is the widescreen viewport width macro (original constant `0x141`), kept as in the lifted code.
2. Call `fn_08C17`.
3. If selected species `ds:0x68A5` == `0x13` (19, Vegasaurus): near-call `fn_24781`; add the species price (int32 at `ds:0x4550` + index * `0x1A`, field +0x16 of the species table at `ds:0x453A`; index re-read after `fn_24781`) to working cash `ds:0xBAD4` / `ds:0xBAD6`; call `fn_0C2EF`.

## Callers checked

- `fn_25216` (dino shop), when `ds:0xBB1A` != 0xFFFF. The balance survey lists it among the refund/sell readers of the species price. Plus dispatch entry `0x251CE`.

## Test

`src/recomp/fn_251CE_test.c`, 4000 cases. `fn_031FF`, `fn_08C17`, `fn_24781` and `fn_0C2EF` stubbed and recorded. Selection is 0x13 in about half the cases, neighbours and random otherwise. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`refund_vegasaurus_selection`, inferred from behavior. `fn_251CE` stays as a one-line shim.
