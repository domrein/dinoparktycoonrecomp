# fn_2FB80 — init_swap_file_loader (inferred)

Linear address 0x2FB80.

## Behavior

Near, entry 2EE1:0D70. Register arguments: DX = budget, BX = loader
descriptor. Result CF = 0.

Swap-file loader init: ds:[bx+0xC] = DX << 5 (capacity) and
ds:[bx+0xA] = DX << 6 (slot table limit, two bytes per unit), then CLC.

Name inferred from behavior. fn_2FB80 is a one-line shim.

src/recomp/fn_2FB80_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x746E (the swap-file loader) slot +4, the init routine, called by init_memory_manager (fn_2EE1A) with AX = 1 and DX = budget, which continues on CF clear.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FB80_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Straight-line body; every line ran. DX takes 0, 0xFFFF, 0x8000 and random values. The address shim is not called by the test.

## Deviations from original

none

## Name

init_swap_file_loader, inferred from behavior. fn_2FB80 stays as a one-line shim in init_swap_file_loader.c.
