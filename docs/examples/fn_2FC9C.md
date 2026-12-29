# fn_2FC9C — open_swap_file (inferred)

Linear address 0x2FC9C.

## Behavior

Near, entry 2EE1:0E8C. No register arguments; DS saved.

Swap-file loader probe: INT 21h AX=3D02h opens the file named by the far
pointer ds:[0x747E] read/write; ds:[0x7482] = AX (handle or error code).
CF is left as DOS returned it.

Name inferred from behavior. fn_2FC9C is a one-line shim.

src/recomp/fn_2FC9C_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x746E (the swap-file loader) slot +8, the probe routine, called by init_memory_manager (fn_2EE1A), which continues on CF clear.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FC9C_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Straight-line body; every line ran. The address shim is not called by the test.

## Deviations from original

none

## Name

open_swap_file, inferred from behavior. fn_2FC9C stays as a one-line shim in open_swap_file.c.
