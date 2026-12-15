# fn_0FD31 (linear 0x0FD31)

Cleaned body of the full-frame clear. The name `clear_fullscreen` is
inferred from the row-clear calls of rows 0 through 0xC7. `fn_0FD31` stays
as a one-line shim.

## Why this function

Widescreen survey, category C. Depth 0, two direct callers (`fn_0CCD7` and
`fn_0CDDB`). Both call it with no arguments and then call `fn_0B299`
without reading AX. The entry is `0F0B:0C81`. The image contains one
`call far 0F0B:0C81`.

## Image

`DINOPARK.EXE` at file offset 0x14531 (linear 0x0FD31 plus 0x4800). 144
bytes, last byte `retf`. The byte before it is the `retf` of the previous
function. The next function, `fn_0FDC1`, starts with `push bp`. The 144-byte
sequence occurs once. No Ghidra export is on this machine.

There is no `push bp`. The bottom row in every push is `0xC7`. That word
was not widened.

## Behavior

The prologue compares `ds:[0x3DE4]` with SP and calls `fn_031FF` when that
word is at or below SP. The far call's sentinel stays on the stack until
`retf`, so SP ends where it entered. When the check is skipped, `retf`
pops the caller's return and SP is entry + 4.

`ds:[0xA27E] != 0` stores 0 at `ds:[0x4292]`, then calls slot `ds:[0xA296]`
three times. The words pushed, last first, are the window (0, then 1, then
2), the row 0, and the row `0xC7`. AX ends as 2.

`ds:[0xA27E] == 0` calls `ds:[0xA296]` once, for window 0 and the same
rows. It then calls slot `ds:[0xA292]` with the far pointer at
`ds:[0xA0C3]` / `ds:[0xA0C5]` and the words 0 and `0xC7`. When
`ds:[0xA0BF]` and `ds:[0xA0C1]` are not both zero, it calls `ds:[0xA292]`
again with that pointer and the same two words. AX ends as 0. `ds:[0x4292]`
is left alone. What `ds:[0xA292]` does is not named here.

BX, CX, DX, SI, DI, BP, ES, and DS are left alone. CS stays `SEG_0F0B`
because `retf` does not write `cpu->cs`.

## Test

`src/recomp/fn_0FD31_test.c`, 245 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, the slot-call log, and the
retf dispatch. The independent checks cover the window words, the rows 0
and `0xC7`, the `ds:[0x4292]` store, which slot is called, AX, SP, and the
preserved registers.

## Deviations from original

None.
