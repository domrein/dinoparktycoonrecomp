# fn_2FB90 — close_swap_file (inferred)

Linear address 0x2FB90.

## Behavior

Near, entry 2EE1:0D80. No register arguments; BX saved. 

Swap-file loader shutdown: INT 21h AH=3Eh closes the handle ds:[0x7482].
Flags are left as DOS returned them.

Name inferred from behavior. fn_2FB90 is a one-line shim.

src/recomp/fn_2FB90_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x746E (the swap-file loader) slot +6, the shutdown routine, called by shutdown_memory_manager, which reads nothing after it.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FB90_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Straight-line body; every line ran. The address shim is not called by the test.

## Deviations from original

none

## Name

close_swap_file, inferred from behavior. fn_2FB90 stays as a one-line shim in close_swap_file.c.
