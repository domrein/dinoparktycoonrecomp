# fn_2F0C3 — compact_heap_far (inferred)

Linear address 0x2F0C3.

## Behavior

Far (retf), entry 2EE1:02B3. No arguments, no frame. ES, SI and DI
saved. No stack check.

Far wrapper: calls the near compact_heap (fn_2F0CD) and returns.

## Callers checked

load_view_level (fn_0D885), far call at linear 0xD8AD.

## Test

src/recomp/fn_2F0C3_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. compact_heap is a near recording stub that clobbers registers.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2F0C3 shim, which the test does not call.

## Deviations from original

None.

## Name

compact_heap_far, inferred from behavior. fn_2F0C3 stays as a one-line shim in compact_heap_far.c.
