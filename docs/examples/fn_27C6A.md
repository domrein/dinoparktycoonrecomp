# fn_27C6A — mark_auction_species_removed (inferred)

Linear address 0x27C6A.

## Behavior

mark_auction_species_removed.c - cleaned body of fn_27C6A (linear 0x27C6A, 27B0:016A).

Far, one word argument ss:[bp+6] (species). BP and SI saved. Stack check.
Called far from end_quarter (fn_2D817) for each pen put up for auction
whose species is not -1.

  byte ds:[0xBF10 + species] = 1

The name mark_auction_species_removed is inferred from behavior (the
flags are cleared by clear_auction_removed_flags, fn_27B4F).
fn_27C6A is a one-line shim.

src/recomp/fn_27C6A_test.c runs a verbatim lifted copy beside this body.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- end_quarter (fn_2D817) calls it far with the pen species and does not read registers afterwards. Dispatch table entry 0x27C6A, so the test compares the full exit state.

## Test

src/recomp/fn_27C6A_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; the single path, species 0..0x1F and random. The address shim is not called by the test.

## Deviations from original

none

## Name

mark_auction_species_removed, inferred from behavior. fn_27C6A stays as a one-line shim in mark_auction_species_removed.c.
