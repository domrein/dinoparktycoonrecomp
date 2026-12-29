# fn_27B4F — clear_auction_removed_flags (inferred)

Linear address 0x27B4F.

## Behavior

clear_auction_removed_flags.c - cleaned body of fn_27B4F (linear 0x27B4F, 27B0:004F).

Far (also reached by near calls that push cs first), no arguments, no frame.
Stack check. Called from auction_removed_proceeds (fn_27B6F, near call)
after it sums the removed species, and from end_quarter (fn_2D817) after
the dinos put up for auction are removed.

  fn_05000(ds:0xBF10, 0, 0x14): zero the 0x14 bytes of removed-species flags

The name clear_auction_removed_flags is inferred from behavior. fn_27B4F is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- auction_removed_proceeds (fn_27B6F) calls it near (push cs first) and end_quarter (fn_2D817) calls it far; neither uses its registers. Dispatch table entry 0x27B4F, so the test compares the full exit state.

## Test

src/recomp/fn_27B4F_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; the single path. The address shim is not called by the test.

## Deviations from original

none

## Name

clear_auction_removed_flags, inferred from behavior. fn_27B4F stays as a one-line shim in clear_auction_removed_flags.c.
