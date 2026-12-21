# fn_28DF1 — run_auction_scene (inferred)

Linear address 0x28DF1. Far, entry 27B0:12F1. No arguments. Frame of 2 bytes: saved game state at ss:[bp-0x2]. Game state 10 handler. Returns 0.

## Behavior

- Save ds:0x3C5C; ds:0xBE5C = 0; remember the entry state in ds:0x6C00 if unset.
- Load "auction.act", "blueprnt.pic", "auction.pic" and the brushes chainrtl, auctiona, auctionb, mallet2, sold (.abt); install the scene handlers.
- Run the scene with fn_0B73A(10, ds:0x3F60 - 1).
- fn_0172F(scroll, working cash <= 0 ? cash : 1); save the scroll position if the result is > 0.
- If ds:0xBE5C == 0 and the state is not 5: auction_removed_proceeds(); if byte ds:0x3E02 == 1 return to ds:0x6C00 and call fn_27B0F(); ds:0x6C00 = -1.
- fn_08F75(); fn_0E659(ds:0x3F60 - 1).

## Test

src/recomp/fn_28DF1_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

run_auction_scene, inferred from behavior. fn_28DF1 stays as a one-line shim.
