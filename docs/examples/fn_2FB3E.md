# fn_2FB3E — probe_ems_driver (inferred)

Linear address 0x2FB3E.

## Behavior

Near, entry 2EE1:0D2E. No register arguments; BX saved. Result in CF.

EMS probe. INT 21h AX=3D00h opens the device name ds:0x745C ("EMMXXXX0").
If that fails, CF is set and it returns. Otherwise INT 21h AX=4400h gets
the device information, and bit 7 of DX must be set (a device, not a
file); INT 21h AX=4407h gets the output status, and AL must be nonzero;
then INT 21h AH=3Eh closes the handle. If any of those fails, the handle
is closed (again) and CF is set. Otherwise INT 67h AH=41h gets the EMS
page frame segment in BX; if AH is not 0, CF is set (the handle is
already closed). On success ds:[0x7469] = BX and CF is clear.

Name inferred from behavior. fn_2FB3E is a one-line shim.

src/recomp/fn_2FB3E_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x744C (the EMS loader, whose name field is "EMMXXXX0") slot +8, the probe routine, called by init_memory_manager (fn_2EE1A), which continues on CF clear.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FB3E_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Scripted outcomes reach: open fails; get info fails; not a device; output status fails; not ready; close fails (closed again); EMS error; all succeed. The address shim is not called by the test.

## Deviations from original

none

## Name

probe_ems_driver, inferred from behavior. fn_2FB3E stays as a one-line shim in probe_ems_driver.c.
