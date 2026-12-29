# fn_2FE69 — misaligned_init_extmem_loader (inferred)

Linear address 0x2FE69.

## Behavior

Lifted entry 2EE1:1059 (linear 0x2FE69). The real routine starts one byte
later, at 2EE1:105A (linear 0x2FE6A): the extended-memory loader
descriptor ds:0x74B2 slot +4 (init) holds 0x105A. The byte at 0x2FE69 is
00 padding after the ret of probe_xms_driver, and 00 56 57 decodes as
`add ss:[bp+0x57], dl`, swallowing the real `push si` / `push di`. Kept
exactly as lifted.

After that the body is the extended-memory loader init: SI = BX, DI = AX;
INT 15h AH=88h (extended memory KB). If ds:[0x74E2] != 0, AX += 0x400,
AX -= ds:[0x74E0]. AX >>= 4 (arithmetic). If AX < DI (unsigned) fail.
If AX >= DX, AX = DX. ds:[si+0xC] = AX << 5; ds:[si+0xA] = AX << 6;
AX <<= 4 (KB); ds:[0x74E4] = AX.
If ds:[0x74E2] != 0: ds:[0x7516] = ds:[0x74E0]; ds:[0x74E0] += AX;
DX:AX = AX * 0x40; the 24-bit value at ds:[0x74E2]:0x2C is increased by
DX:AX; the GDT at ds:0x74E6 gets the move descriptor for ds:0x74C2;
INT 15h AH=87h moves CX=10h words; CLC.
Otherwise: DX = AX; INT 15h AH=88h again; AX -= DX; cs:[0x114F] = AX;
AX += 0x400; ds:[0x7516] = AX; INT 21h AX=3515h saves the INT 15h vector
in cs:[0x1151]/cs:[0x1153]; INT 21h AX=2515h sets it to cs:0x1155; CLC.
Fail: STC. Then flags saved, ds:[0x7516] rewritten as the middle 24 bits
of ds:[0x7516] * 0x400 (bytes ds:[0x7516] = AH, ds:[0x7517] = DL), flags
restored, BX = SI, pop DI, pop SI, ret.

Name inferred from behavior. fn_2FE69 is a one-line shim.

src/recomp/fn_2FE69_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- None at this address. The extended-memory loader descriptor ds:0x74B2 slot +4 (init) holds 0x105A, linear 0x2FE6A, one byte later. No direct call, jump or table word in DINOPARK.EXE targets 0x1059.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Reachability

The lifted entry is not a target in the image: the descriptor init slot points one byte later, and the port's dispatch table has no entry for the real start, so a call to the real init is a dispatch miss. This batch does not change that; it is reported as an open question.

## Test

src/recomp/fn_2FE69_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Both sides of the owner check (twice), the minimum check, the budget check ran, and both the fail and success exits. The address shim is not called by the test.

## Deviations from original

none

## Name

misaligned_init_extmem_loader, inferred from behavior. fn_2FE69 stays as a one-line shim in misaligned_init_extmem_loader.c.
