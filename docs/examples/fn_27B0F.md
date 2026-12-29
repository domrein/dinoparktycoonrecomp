# fn_27B0F — reset_auction_state (inferred)

Linear address 0x27B0F.

## Behavior

reset_auction_state.c - cleaned body of fn_27B0F (linear 0x27B0F, 27B0:000F).

Far (also reached by near calls that push cs first), no arguments, no frame.
Stack check. Called from run_auction_scene (fn_28DF1, near call) when the
auction ends with byte ds:[0x3E02] == 1, and from end_quarter (fn_2D817)
when the report flags have bit 1 and there are young pens.

  ds:[0x6BFA] = -1   (current bidder, inferred)
  ds:[0xBF30] = 1
  ds:[0x6C42] = -1   (previous bidder, inferred)
  ds:[0xBF32] = 0
  ds:[0x6BFE] = -1   (selection, inferred)

The name reset_auction_state is inferred from behavior. fn_27B0F is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- run_auction_scene (fn_28DF1) calls it near (push cs first) and end_quarter (fn_2D817) calls it far; neither reads registers afterwards. Dispatch table entry 0x27B0F, so the test compares the full exit state.

## Test

src/recomp/fn_27B0F_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; the single path. The address shim is not called by the test.

## Deviations from original

none

## Name

reset_auction_state, inferred from behavior. fn_27B0F stays as a one-line shim in reset_auction_state.c.
