# fn_0CF9D — write_be16 (inferred)

Linear address 0x0CF9D.

## Behavior

Far, entry 0C6A:08FD. Arguments: far pointer [bp+6]:[bp+8], value [bp+0xA]. BP saved. Stack check.

Writes the value big-endian: ptr[0] = high byte, increments the offset word ss:[bp+6], ptr[1] = low byte. Companion of read_be16 (fn_0CF75).

No direct call, jump or data pointer to this entry was found in DINOPARK.EXE (relocation-aware scan of near and far calls and jumps, and of relocated far pointers). It may be unused code; it is a real function body, not data.

The name write_be16 is inferred from behavior. fn_0CF9D is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- No caller found in the lifted sources or in DINOPARK.EXE. Reached only through its dispatch entry, so the test compares the full exit state.

## Test

Fidelity test for write_be16 (fn_0CF9D). No callees besides the stack check. Pointer offset 0xFFFF on some cases (wraps to 0); stack check fires on some cases.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: pointer increment wrap, stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

write_be16, inferred from behavior. fn_0CF9D stays as a one-line shim in write_be16.c.
