# fn_2EFE1 — alloc_mem (inferred)

Linear address 0x2EFE1.

## Behavior

Far, entry 2EE1:01D1. Argument: size in bytes at ss:[bp+6]. ES, SI, DI saved.

Size 0 returns 0:0. paragraphs = ceil(size / 16) + 1.
- ds:[0x7424] == 0: INT 21h AH=48h with BX = paragraphs - 1; CF set -> error 2
  (ds:[0x7430]) and 0:0, else DX:AX = segment:0.
- otherwise fn_2F041 finds the block; ZF -> error 2 and 0:0; else block +4 = 0,
  block +8 |= 0x20, DX:AX = (block + 1):0.

## Test

src/recomp/fn_2EFE1_test.c, 4000 cases. fn_031FF is the harness stub; fn_2F041 a near recording stub with scripted ZF; INT 21h via the harness int_handler. ds:[0x7424] 0 or nonzero; sizes 0, small, multiples of 16 or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

fn_2F041 appended after the retf kept only in the commented lifted copy

## Name

alloc_mem, inferred from behavior. fn_2EFE1 stays as a one-line shim in alloc_mem.c.
