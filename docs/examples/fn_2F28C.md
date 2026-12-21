# fn_2F28C — free_handle (inferred)

Linear address 0x2F28C.

## Behavior

Far, entry 2EE1:047C. Argument: far pointer to a handle at ss:[bp+6]:[bp+8]. ES, SI, DI saved. No stack check.

Resource memory manager free. The handle must be in the handle table segment ds:[0x7424] (else error 4 in ds:[0x7430]), in use (bit 0x80) and below the table end ds:[0x7428] (else error 5). If bit 0x08 (moved) is set, AL = flags, DX = segment, BX = offset, the flags are cleared and near fn_2F9A6 is called with SI = ds:0x7442[(flags & 7) * 2]. Otherwise the flags are cleared, ES = segment - 1; if the block header's +4 word is not the handle offset, error 6, else near fn_2F40B frees the block.

Widescreen: none.

## Test

src/recomp/fn_2F28C_test.c, 4000 cases. fn_2F9A6 and fn_2F40B are near recording stubs. The handle table is segment 0x3000, end 60; the handle argument is 3000:entry, sometimes another segment or offset >= end. Flags vary in bits 0x80 and 0x08 and the loader index. The block header +4 word matches the handle offset or not. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

free_handle, inferred from behavior. fn_2F28C stays as a one-line shim in free_handle.c.
