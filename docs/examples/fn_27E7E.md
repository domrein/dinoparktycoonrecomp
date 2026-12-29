# fn_27E7E — auction_bidding_continues (inferred)

Linear address 0x27E7E.

## Behavior

auction_bidding_continues.c - cleaned body of fn_27E7E (linear 0x27E7E, 27B0:037E).

Near call (push cs / call), no arguments, no frame. Stack check.
Called from animate_auction_scene (fn_28063) in the bidding phase when the
timer is 5; the caller picks a bidding pen when ds:[0xBE64] != 0 or the
current bid equals the final bid.

  ds:[0xBE64] = 1
  if ds:[0x6C42] (lots taken) == 7:
    r = rand() (fn_01B4D); if r % 100 >= ds:[0xBE66] (signed):
      ds:[0xBE64] = 0; return r / 100
  if current bid ds:[0xBE68/0xBE6A] > start bid ds:[0xBE60/0xBE62]
  (unsigned 32-bit): ds:[0xBE64] = 0
  return ds:[0xBE6A]

The name auction_bidding_continues is inferred from behavior. fn_27E7E is
a one-line shim.

src/recomp/fn_27E7E_test.c runs a verbatim lifted copy beside this body.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- animate_auction_scene (fn_28063) calls it near and tests ds:[0xBE64] afterwards, not AX. Dispatch table entry 0x27E7E, so the test compares the full exit state.

## Test

src/recomp/fn_27E7E_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; lots taken == 7 and != 7; rand % 100 < price and >= price (early return); positive and negative rand; 32-bit compare: high word below, above, equal with low word above and not above. Unreachable: the idiv divide-error arms (divisor 100 is never 0 and the quotient always fits). The address shim is not called by the test.

## Deviations from original

none

## Name

auction_bidding_continues, inferred from behavior. fn_27E7E stays as a one-line shim in auction_bidding_continues.c.
