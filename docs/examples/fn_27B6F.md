# fn_27B6F — `auction_removed_proceeds` (inferred)

Linear address `0x27B6F` (`27B0:006F`). Far. No arguments. Frame of 0x68 bytes: int32 total at `ss:[bp-0x4]`, text buffer at `ss:[bp-0x68]`. SI saved.

## Behavior

- Removed flags byte[`ds:0xBF10` + i]; species count `ds:0x4742`; species price int32 `ds:0x4550` (stride 0x1A); month `ds:0xCCFE`; ledger int32[`ds:0xC4EB` + month * 4] (inferred); working cash `ds:0xBAD4`; committed cash `ds:0x5C3A`.
- total = 0; for i = 0 .. count - 1 (signed): if flag[i] != 0, total += price[i] * (rand % 50 + 50) / 100.
- `fn_27B4F()` (clears the removed flags, per its Ghidra output).
- total -= total / 10.
- if total != 0: `sprintf(text, fn_195ED(0xA3), fn_21D62(total))`; `show_message_box(text, 0, 0, 0)`.
- ledger[month] += total; working cash += total; committed cash += total.

## Callers checked

- `fn_2DC93` (simulation step, `recomp_014.c`), `fn_28DF1` (auction scene, `recomp_013.c`), and dispatch entry `0x27B6F`.

## Test

`src/recomp/fn_27B6F_test.c`, 4000 cases. `fn_031FF`, `fn_01B4D`, `fn_27B4F`, `fn_21D62`, `fn_195ED`, `fn_05BE8` and `fn_13336` stubbed; `fn_0172F` and `fn_0163F` are recording stubs doing the `longmath.c` arithmetic; `catz_div0` fails the test if reached. Species count 0..20, negative or random; flags zero / mixed / random; prices, month and cash small, negative or random. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`auction_removed_proceeds`, inferred from behavior. `fn_27B6F` stays as a one-line shim.
