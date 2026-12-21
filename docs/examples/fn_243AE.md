# fn_243AE — blink_store_selection (inferred)

Linear address 0x243AE. Far, entry 234B:0EFE. One byte argument at ss:[bp+0x6]. Frame of 6 bytes: hotspot record pointer at ss:[bp-0x4], show flag at ss:[bp-0x6]. Part of the general store (fn_23B05).

## Behavior

- If the store is not busy (ds:0x685E == 0): fn_1E440(); for the current tab ds:0x685C (1 fences, 2 buildings, 3 advertising), if an item is selected (ds:0x6862 / 0x6860 / 0x6864, -1 = none) show its price with fn_234B8 and find its hotspot record with fn_0BACC(0xC9 / 0xCD / 0xD1 + selection).
- If a record was found and the blink counter ds:0xBA92 is even, draw it with fn_0C392(3, show, ...).
- If ds:0xBA92 != 0 and decrementing it reaches 0: fn_0BF31(9, 0); on tab 2 clear ds:0x6860 and call fn_235BF(); on tab 3 clear ds:0x6864 and call refresh_store_ad_flags().
- If the store is busy: fn_1D11F(); fn_24D83().
- The unreachable epilogue after the tab-3 return is kept verbatim.

## Test

src/recomp/fn_243AE_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

blink_store_selection, inferred from behavior. fn_243AE stays as a one-line shim.
