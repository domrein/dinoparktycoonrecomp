# fn_2FDAF — load_block_from_xms (inferred)

Linear address 0x2FDAF.

## Behavior

Near, entry 2EE1:0F9F. Register arguments: DX = block size, BX = first
slot, SI = loader descriptor, ES = destination block segment.

XMS loader reload. Move block: length high word 0, destination handle 0
(conventional), source handle ds:[0x7498]. Remaining ds:[0x74B0] =
DX - 1; DX = BX (first slot); BX = SI; ES + 1 is pushed and stored as the
destination segment ds:[0x74AE]; destination offset 0. Loop:
  - source offset = slot DX << 8 in ds:[0x74A6]/ds:[0x74A8];
  - CX = min(0x20, remaining); length = CX * 16;
  - XMS AH=0Bh move through far ds:[0x749C];
  - destination segment += CX; remaining -= CX; flags saved;
  - CX = slot ds:[bx+0xE]:[DX]; that slot = 0xFFFF; ds:[bx+0xC]
    incremented; DX = CX; flags restored; repeat while remaining != 0.
ES = the saved ES + 1.

Name inferred from behavior. fn_2FDAF is a one-line shim.

src/recomp/fn_2FDAF_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x7486 (the XMS loader) slot +0, the reload routine, called by lock_handle, which uses ES after it (mov dx, es).
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FDAF_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Both sides of the min(0x20, remaining) choice ran, and the loop ran once and several times. Sizes 1..0x70. The address shim is not called by the test.

## Deviations from original

none

## Name

load_block_from_xms, inferred from behavior. fn_2FDAF stays as a one-line shim in load_block_from_xms.c.
