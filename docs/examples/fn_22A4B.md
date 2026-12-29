# fn_22A4B — plural_suffix (inferred)

Linear address 0x22A4B.

## Behavior

Near-called. One word argument ss:[bp+6]: a count. BP saved, no locals.
Stack check. Called four times from office_report_handler (fn_22A6D),
for the food stands count ds:[0x6FA6] and the gift shops count ds:[0x6FAA],
each count passed twice; the returned DX:AX far pointer is a sprintf argument.

  count == 1: DX:AX = ds:0x6355, the empty string (the NUL after "Looks hungry...")
  otherwise:  DX:AX = ds:0x6382, "s"

The name plural_suffix is inferred from behavior. fn_22A4B is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- office_report_handler (fn_22A6D) calls it near four times, for the food stands count ds:[0x6FA6] and gift shops count ds:[0x6FAA], and uses the returned DX:AX far string in sprintf. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_22A4B_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov show --show-branches=count): Stack check both ways; count 1 and other counts; both return paths. The address shim is not called by the test.

## Deviations from original

none

## Name

plural_suffix, inferred from behavior. fn_22A4B stays as a one-line shim in plural_suffix.c.
