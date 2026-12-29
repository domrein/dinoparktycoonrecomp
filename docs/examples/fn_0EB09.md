# fn_0EB09 — copy_bytes_return_zero (inferred)

Linear address 0x0EB09.

## Behavior

Far, entry 0D88:1289. Arguments: far source ss:[bp+6]:[bp+8], far destination ss:[bp+0xA]:[bp+0xC], byte count ss:[bp+0xE]. BP saved. Stack check.

Copies count bytes from the source to the destination with fn_04FB8(destination, source, count) and returns AX = 0.

The name copy_bytes_return_zero is inferred from behavior. fn_0EB09 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- No direct call or jump to 0D88:1289 in DINOPARK.EXE.
- init_graphics_driver (fn_0F0C5) stores 0D88:1289 in the driver slot ds:[0xA2BE] at linear 0x0F1A9 (Mode X table) and 0x0F34E (linear table). No instruction in DINOPARK.EXE reads ds:[0xA2BE] (only those two stores reference the word 0xA2BE), so the slot appears unused.
- Dispatch table entry 0x0EB09, so AX = 0 is compared as a possible result.

## Test

Fidelity test for copy_bytes_return_zero (fn_0EB09). Source 3000:0200, destination 3000:0400, count 0..63. fn_04FB8 stub copies the bytes and returns a random AX. Stack check both ways. Return IP 0xFFFF, 0 and a real IP.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: stack check both ways; the single path. Every branch and exit reached.

## Deviations from original

none

## Name

copy_bytes_return_zero, inferred from behavior. fn_0EB09 stays as a one-line shim in copy_bytes_return_zero.c.
