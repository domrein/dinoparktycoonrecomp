# fn_2F5A7 — unlock_handle (inferred)

Linear address 0x2F5A7.

## Behavior

Far, entry 2EE1:0797. Argument: far pointer to a handle at ss:[bp+6]:[bp+8]. SI, DI saved; ES saved in CX.

Resource memory manager unlock. If the handle is not in the handle table (segment ds:[0x7424], offset below ds:[0x7428]), error 4 and the error handler far ds:[0x7434], if set, is called with 0:0. Otherwise, unless bit 0x08 is set, bit 0x20 (locked) is cleared on the block header (+8 of segment - 1) and on the handle flags.

## Test

src/recomp/fn_2F5A7_test.c, 4000 cases. No stack check. The error handler is recorded by dispatch_far and is set or null. Handle table segment 0x3000, end 60; handles sometimes invalid; bit 0x08 set a third of the time. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

unlock_handle, inferred from behavior. fn_2F5A7 stays as a one-line shim in unlock_handle.c.
