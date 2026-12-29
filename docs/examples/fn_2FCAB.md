# fn_2FCAB — misaligned_init_xms_loader (inferred)

Linear address 0x2FCAB.

## Behavior

Lifted entry 2EE1:0E9B (linear 0x2FCAB). The real routine starts one byte
later, at 2EE1:0E9C (linear 0x2FCAC): the XMS loader descriptor ds:0x7486
slot +4 (init) holds 0x0E9C. The byte at 0x2FCAB is 00 padding after the
ret of open_swap_file, and 00 56 57 decodes as `add ss:[bp+0x57], dl`,
which swallows the real entry's `push si` / `push di`. The lifted body
therefore never saves SI and DI but pops them at the end. It is kept
exactly as lifted.

After that first instruction the body is the XMS loader init: SI = BX,
DI = AX; XMS AH=08h (query free) through far ds:[0x749C]; AX >>= 4
(arithmetic); if AX < DI (unsigned) fail; if AX >= DX, AX = DX;
ds:[si+0xC] = AX << 5; ds:[si+0xA] = AX << 6; DX = AX << 4 (KB);
XMS AH=09h allocate; if AX == 0 fail; ds:[0x7498] = DX (handle), CLC.
Fail: STC. BX = SI, pop DI, pop SI, ret.

Name inferred from behavior. fn_2FCAB is a one-line shim.

src/recomp/fn_2FCAB_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- None at this address. The XMS loader descriptor ds:0x7486 slot +4 (init) holds 0x0E9C, linear 0x2FCAC, one byte later. No direct call, jump or table word in DINOPARK.EXE targets 0x0E9B.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Reachability

The lifted entry is not a target in the image: the descriptor init slot points one byte later, and the port's dispatch table has no entry for the real start, so a call to the real init is a dispatch miss. This batch does not change that; it is reported as an open question.

## Test

src/recomp/fn_2FCAB_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran, including the allocate-failure path (the driver stub returns AX = 0 on some calls). Both sides of the minimum and budget compares ran. The address shim is not called by the test.

## Deviations from original

none

## Name

misaligned_init_xms_loader, inferred from behavior. fn_2FCAB stays as a one-line shim in misaligned_init_xms_loader.c.
