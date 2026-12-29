# fn_2FE4B — probe_xms_driver (inferred)

Linear address 0x2FE4B.

## Behavior

Near, entry 2EE1:103B. No register arguments; BX and ES saved. Result CF.

XMS probe: INT 2Fh AX=4300h; if AL != 80h, STC and return. Otherwise
INT 2Fh AX=4310h returns the driver entry in ES:BX, stored in
ds:[0x749C]/ds:[0x749E]; CLC.

Name inferred from behavior. fn_2FE4B is a one-line shim.

src/recomp/fn_2FE4B_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x7486 (the XMS loader) slot +8, the probe routine, called by init_memory_manager (fn_2EE1A), which continues on CF clear.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FE4B_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran; both outcomes of the AL == 80h check ran. The address shim is not called by the test.

## Deviations from original

none

## Name

probe_xms_driver, inferred from behavior. fn_2FE4B stays as a one-line shim in probe_xms_driver.c.
