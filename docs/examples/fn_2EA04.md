# fn_2EA04 — default_drive_is_remote (inferred)

Linear address 0x2EA04.

## Behavior

Far, entry 2E79:0274 (called with push cs / near calls). No arguments.
0x10 bytes of locals: a REGS block at [bp-0x10]. Stack check.

  if DOS version (major ds:[0x7D], minor ds:[0x7E], stored by the
  startup from INT 21h AH=30h) is 3.00 or below 3.00: return 0
  regs.ax = 0x4409; regs.bx low byte = 0 (default drive)
  fn_02ACE(&regs, &regs)  (intdos: INT 21h AX=4409h, IOCTL check
                          block device remote)
  return 1 if regs.dx & 0x1000 (remote bit), else 0
Called from fn_2E79A's neighbours in the file library.

Widescreen: none.

## Test

src/recomp/fn_2EA04_test.c, 4000 cases. No arguments. fn_02ACE (intdos) and fn_031FF are recording stubs. DOS version major ds:[0x7D] is 0..5 and minor ds:[0x7E] 0..3, so 3.00, below 3 and 3.1+ all occur. The REGS DX word is random, so the remote bit is set and clear. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

default_drive_is_remote, inferred from behavior. fn_2EA04 stays as a one-line shim in default_drive_is_remote.c.
