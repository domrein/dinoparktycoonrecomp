# fn_2F55B — lock_resident_handle (inferred)

Linear address 0x2F55B.

## Behavior

Far (retf), entry 2EE1:074B. Argument: far pointer to a handle entry
[bp+6]:[bp+8]. SI, DI and ES saved. No stack check.

DX:AX = 0. If handle flags (+4) & 0x18 is nonzero, return 0:0.
Otherwise jump to 0x2F50C, inside lock_handle (fn_2F498): the handle
table check (segment ds:[0x7424], offset below ds:[0x7428]; otherwise
error 4 and the error handler), then setting bit 0x20 on the handle and
its block header, returning segment:0000. This function's frame is the
same as lock_handle's, so lock_handle's epilogue returns to this
function's caller. The cleaned body keeps the lift's
recomp_dispatch(0x3F50, 0x000C).

## Callers checked

None found in DINOPARK.EXE: no near or far call and no relocated far pointer targets 0x2F55B. It is in the dispatch table.

## Test

src/recomp/fn_2F55B_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. Handle flags have bits 0x18 set in half the cases (return 0:0) and clear otherwise (tail jump, recorded by the recomp_dispatch stub). The tail itself is not executed by the test, as in the lifted run.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_2F55B shim, which the test does not call.

## Deviations from original

None.

## Name

lock_resident_handle, inferred from behavior. fn_2F55B stays as a one-line shim in lock_resident_handle.c.
