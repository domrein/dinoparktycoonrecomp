# fn_2FCF9 — free_xms_block (inferred)

Linear address 0x2FCF9.

## Behavior

Near, entry 2EE1:0EE9. No register arguments.

XMS loader shutdown: DX = ds:[0x7498] (XMS handle), AH = 0Ah (free), call
the XMS driver far ds:[0x749C].

Name inferred from behavior. fn_2FCF9 is a one-line shim.

src/recomp/fn_2FCF9_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x7486 (the XMS loader) slot +6, the shutdown routine, called by shutdown_memory_manager, which reads nothing after it.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FCF9_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Straight-line body; every line ran. The address shim is not called by the test.

## Deviations from original

none

## Name

free_xms_block, inferred from behavior. fn_2FCF9 stays as a one-line shim in free_xms_block.c.
