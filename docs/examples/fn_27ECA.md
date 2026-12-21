# fn_27ECA — `auction_bid_step` (inferred)

Linear address `0x27ECA` (`27B0:031A`). Near call. No arguments. Frame of 0x64 bytes: char text[0x64] at `ss:[bp-0x64]`.

## Behavior

- ds:0xBEF4 = 0; ds:0xBEF6 = 0x19.
- previous bid ds:0xBE6C/0xBE6E = current bid ds:0xBE68/0xBE6A (int32).
- bid = bid * 105 / 100 / 50 * 50 (`fn_0163F` multiply, `fn_01736` unsigned 32-bit divide): +5 %, rounded down to a multiple of $50.
- if bid == previous bid: bid += 50.
- `sprintf(text, "%s $%ld from the %s.  %s $%ld?" (ds:0x6ED7), phrase ds:0x6CA4[rand % 3] ("We have a bid of" / "We've got" / "I see a bid for"), previous bid, fn_27E31(ds:0x6BFA, phrase ds:0x6CB0[rand % 3]), ...)`, then `fn_27C84(text)`.
- if bid > working cash ds:0xBAD4: `fn_0BF31(8, 0)` (bid button off, inferred); else if ds:0x6BFA != 7: `fn_0BF31(8, 1)` (bid button on, inferred).
- ds:0x6C42 = ds:0x6BFA.

## Tail after the retf

The lifted body continues after its retf into a second routine (stack check, `fn_0BF31(1, 0)`, `fn_0BF31(5, 0)`, `fn_0BF31(8, 0)`, `fn_1C27D`). No jump reaches it and it has no dispatch entry. It is kept verbatim after an explicit `return;` following `far_return(cpu);`, so the cleaned body matches the lift byte for byte in behavior even if the tail were ever entered.

## Callers checked

- `fn_28063` (auction, `recomp_013.c`), three sites.

## Test

`src/recomp/fn_27ECA_test.c`, 4000 cases. `fn_031FF`, `fn_01B4D`, `fn_05BE8`, `fn_0BF31`, near `fn_27E31`, `fn_27C84` and `fn_1C27D` (referenced by the kept tail) stubbed; `fn_0163F` and `fn_01736` are recording stubs doing the `longmath.c` arithmetic. Current bid zero, multiple of 50, small, large or random; working cash near, below, above the new bid or random; ds:0x6BFA 7 or other. Full CPU, full memory image, and event logs compared.

## Deviations from original

None.

## Name

`auction_bid_step`, inferred from behavior (balance survey: "Auction: 5% bid step"). `fn_27ECA` stays as a one-line shim.
