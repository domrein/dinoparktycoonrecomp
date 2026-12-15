# fn_18E2B (linear 0x18E2B)

Cleaned body of the centered-text placement. The name `place_centered_text`
is inferred from the store of `(0x140 - font width) >> 1` to the
centered-text x word. `fn_18E2B` stays as a one-line shim.

## Why this function

Widescreen survey, category D, not in the top 10. Depth 0, 0 direct
callers. The entry is `17E5:0FDB`. `fn_19224` stores that far pointer at
`ds:[0x97F1]:ds:[0x97EF]`. No `call far 17E5:0FDB` appears in
`DINOPARK.EXE`.

## Image

`DINOPARK.EXE` at file offset 0x1D62B (linear 0x18E2B plus 0x4800). 62
bytes, last byte `retf`. The byte before it is the `retf` of `fn_18D26`.
The next function, `fn_18E69`, starts with `push bp`. The 62-byte sequence
occurs once. No Ghidra export is on this machine.

The immediates are `0x140` for the centering width, `0x168` for
`ds:0xBB42`, `0x32` for `ds:0xBE52`, and `0xFFFF` for `ds:0xBE58`. None of
those was changed. `0x140` was not widened.

The lift of `fn_18D26` pasted these bytes again after its real `retf`.
That paste is not a second image copy, and it is dropped. This slice does
not rewrite `fn_18E69` or `fn_19224`.

## Behavior

Far, no arguments, no `push bp`. The prologue compares `ds:[DG_STACK_LIM]`
with SP and calls `fn_031FF` when SP is not above that word. There is no
`mov sp, bp`, so on that path `retf` pops the sentinel instead of the
caller's return and SP ends where it started. The skip path leaves SP at
entry plus 4.

Then `ds:0xBB42` becomes `0x168` and `ds:0xBA92` becomes 0. The font far
pointer at `DG_FONT` is loaded, and the word at that address is the width.
AX becomes `0x140` minus that width, shifted right by one. That value is
stored to `ds:0xBE54` and copied to the slide word `ds:0x5850`.
`ds:0xBE52` becomes `0x32`, `ds:0xBE58` becomes `0xFFFF`, and `ds:0xBE4E`
becomes 0.

AX is then cleared with `xor ax, ax`. Exit flags are that xor, so AF is
still the subtract of the width from `0x140`. BX and ES are the font
pointer. DX is left as the caller had it. CS stays `SEG_17E5` because
`retf` does not write `cpu->cs`.

## Test

`src/recomp/fn_18E2B_test.c`, 195 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, and the retf dispatch. The
independent checks cover `(0x140 - font width) >> 1` at both `ds:0xBE54`
and `ds:0x5850`, the constant stores, DX left alone, and both stack-check
paths.

## Deviations from original

None.
