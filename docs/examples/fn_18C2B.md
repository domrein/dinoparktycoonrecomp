# fn_18C2B (linear 0x18C2B)

Cleaned body of a title-logo placement that also stores the slide word.
The name `place_title_logo_slide` is inferred from the writes to the
title-logo x and y words and the following store to `ds:0x5850`.
`fn_18C2B` stays as a one-line shim.

## Why this function

Widescreen survey, category D, not in the top 10. Depth 0, 0 direct
callers. The entry is `17E5:0DDB`. No `call far 17E5:0DDB` appears in
`DINOPARK.EXE`. Dispatch on linear `0x18C2B` is the way in.

## Image

`DINOPARK.EXE` at file offset 0x1D42B (linear 0x18C2B plus 0x4800). 56
bytes, last byte `retf`. The byte before it is the `retf` of `fn_18B26`.
The next function, `fn_18C63`, starts with `push bp`. The 56-byte sequence
occurs once. No Ghidra export is on this machine.

The immediates are `0xA0` for the horizontal center, `0x34` for the logo y,
`0x1E` for `ds:0xBB42`, and `0x2` for `ds:0x5850`. None of those was
changed. Logo y is the constant `0x34`, not `0x64 - h/2`.

The lift of `fn_18B26` pasted these bytes again after its real `retf`.
That paste is not a second image copy, and it is dropped. `fn_18952` and
`fn_18E2B` are the same shape with different constants. This slice does
not rewrite them.

## Behavior

Far, no arguments, no `push bp`. The prologue compares `ds:[DG_STACK_LIM]`
with SP and calls `fn_031FF` when SP is not above that word. There is no
`mov sp, bp`, so on that path `retf` pops the sentinel instead of the
caller's return and SP ends where it started. The skip path leaves SP at
entry plus 4.

Then `ds:0xBB1A` becomes 0 and `ds:0xBB42` becomes `0x1E`. The font far
pointer at `DG_FONT` is loaded, and the word at that address is the width.
Logo x at `ds:0xBA4C` is `0xA0` minus that width shifted right by one.
Logo y at `ds:0xBA4E` is `0x34`. The slide word `ds:0x5850` is then set
to `0x2`.

AX is then cleared with `xor ax, ax`. Exit flags are that xor, so AF is
still the subtract of the half-width from `0xA0`. BX and ES are the font
pointer. CS stays `SEG_17E5` because `retf` does not write `cpu->cs`.

## Test

`src/recomp/fn_18C2B_test.c`, 179 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, and the retf dispatch. The
independent checks cover `0xA0` minus half the font width, the fixed y
`0x34`, the slide word `0x2`, and both stack-check paths.

## Deviations from original

None.
