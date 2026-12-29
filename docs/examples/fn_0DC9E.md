# fn_0DC9E — reload_view_level (inferred)

Linear address 0x0DC9E.

## Behavior

Far, entry 0D88:041E. Arguments: far file name [bp+6]:[bp+8], word [bp+0xA]. BP, SI, DI saved; 4 bytes of locals (saved DG_FONT). Stack check.

Saves DG_FONT (ds:[0x97FB]:ds:[0x97F9]). If the word is -1, ds:[0xA0E2] = ds:[0xA16C]; else ds:[0xA0E2] = ds:0xA202[ds:[0x3F60]] + word. For SI = ds:[0xA16C] while SI < ds:[0xA0E2] (signed), clears the handle dword +0x15 of entry SI. Calls load_view_level (fn_0D885) with the name, decrements the level count ds:[0x3F60], restores DG_FONT.

No direct call, jump or data pointer to this entry was found in DINOPARK.EXE. It may be unused code.

The name reload_view_level is inferred from behavior. fn_0DC9E is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- No caller found in the lifted sources or in DINOPARK.EXE. Reached only through its dispatch entry, so the test compares the full exit state.

## Test

Fidelity test for reload_view_level (fn_0DC9E). The fn_0D885 stub sometimes changes ds:[0x3F60] and DG_FONT. Word -1, small, and negative values; loop length bounded to a few entries.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: word == -1 and not, loop entered and skipped (including negative limit), callee writes, stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

reload_view_level, inferred from behavior. fn_0DC9E stays as a one-line shim in reload_view_level.c.
