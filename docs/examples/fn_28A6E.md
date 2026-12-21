# fn_28A6E — setup_auction_hotspots (inferred)

Linear address 0x28A6E. Far, entry 27B0:0F6E. No arguments. No frame; SI is saved. Installed in the auction handler slot ds:0x97EF by run_auction_scene. Returns 0.

## Behavior

- ds:0x3C69 = 2; ds:0x685E = 0; fn_0BB0B().
- Register the ten pen buttons (ds:0x5B04 + si*0x10); pens under construction (ds:0x438E[si*0x14] == -2) are disabled with fn_0BA53(5000 + si, -1, -1, 0).
- Register the seven auction lot buttons from ds:0x6C02/0x6C04.
- layout_bottom_icon_bar(1, 5, 8, 2, -1); disable icon 8 with fn_0BF31(8, 0) if ds:0x6C42 == 7 or the unsigned bid ds:0xBE68 exceeds working cash ds:0xBAD4.
- Random values for ds:0x6C2E[0..2] and ds:0xBF26; set auction state flags; fn_27B39(0xB6); if no auction species (ds:0x6BFE == -1) reset and call fn_2873B().

## Test

src/recomp/fn_28A6E_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

setup_auction_hotspots, inferred from behavior. fn_28A6E stays as a one-line shim.
