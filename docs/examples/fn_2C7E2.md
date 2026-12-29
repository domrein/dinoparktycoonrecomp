# fn_2C7E2 — shift_ledger_entries (inferred)

Linear address 0x2C7E2.

## Behavior

shift_ledger_entries.c - cleaned body of fn_2C7E2 (linear 0x2C7E2, 28FF:37F2).

Near call (push cs / call) from year_end_tax_and_ledger_shift (fn_2C849),
15 times. Arguments: far pointer ss:[bp+6]/ss:[bp+8], entry size
ss:[bp+0xA]. Frame of 4 bytes (moving pointer bp-4/bp-2). SI (size) and
DI (counter) saved. Stack check.

  p = base + 4 * size
  4 times: copy size bytes from p - size to p (fn_04FB8); p -= size
  zero size bytes at base (fn_05000)
  So entries 3..0 move to 4..1 and entry 0 is cleared.

The name shift_ledger_entries is inferred from behavior. fn_2C7E2 is a
one-line shim.

src/recomp/fn_2C7E2_test.c runs a verbatim lifted copy beside this body.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- year_end_tax_and_ledger_shift (fn_2C849) calls it near 15 times and does not use its registers. Dispatch table entry 0x2C7E2, so the test compares the full exit state.

## Test

src/recomp/fn_2C7E2_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; the loop runs 4 times and exits (counter > 0 fails after 4); sizes 1..0x30. The address shim is not called by the test.

## Deviations from original

none

## Name

shift_ledger_entries, inferred from behavior. fn_2C7E2 stays as a one-line shim in shift_ledger_entries.c.
