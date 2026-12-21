# fn_28FF0 — load_vars_dat (inferred)

Linear address 0x28FF0. Far call, no arguments. Frame of 0x68 bytes: file handle at ss:[bp-0x4], message buffer at ss:[bp-0x68].

## Behavior

- Allocate 0x16C bytes (91 int32) with fn_2EF2B; keep the block in ds:0xBF5D, and the VARS far pointer (fn_2F498) in ds:0xBFC7.
- Open "vars.dat" (fn_196CF, mode "rb").
- Not opened: show "Can't find file vars.dat" (fn_0F4FE).
- Opened: read the table (fn_19767). If 0x16C bytes were read, call economy_loaded (rebalance hook; the file on disk is not written). Otherwise format and show "Invalid vars.dat file".
- Close the file (fn_1972E).
- The code after the final retf is the unreachable new-game initializer (fn_290BC); it is kept verbatim.

## Test

src/recomp/fn_28FF0_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

load_vars_dat, inferred from behavior. fn_28FF0 stays as a one-line shim.
