# fn_0A2D2 (linear 0x0A2D2)

Cleaned body of the linear bitmap blit. The name `linear_blit` is inferred
from copying bitmap rows into segment 0xA000. `fn_0A2D2` stays as a
one-line shim once the name lands.

## Why this function

Widescreen survey, category A, not in the top 10. Depth 0. The entry is
`091D:1102`. No `call far 091D:1102` appears in `DINOPARK.EXE`, and nothing
stores that entry in the graphics driver table. The ledger counts no
direct callers.

## Image

`DINOPARK.EXE` at file offset 0xEAD2 (linear 0x0A2D2 plus 0x4800). 122
bytes, last byte `retf`. The byte before it is the `retf` of `fn_0A207`.
The next function, `fn_0A34C`, starts with `push bp`. The 122-byte sequence
occurs once. No Ghidra export is on this machine.

Destination segment `0xA000` is fixed. The next destination row advances
by `0x140` minus the copy width. Neither value was changed.

## Behavior

Far. `[bp+6]` and `[bp+8]` are the source offset and segment. The word at
that pointer is the source stride. The copy starts 4 bytes past the
pointer, plus `[bp+0xA]`, plus `[bp+0xC]` times the stride. That sum is a
16-bit add, so a carry out of it is dropped. The pointer is then
normalized: DS gains `(SI & 0xFFF0) >> 4` and SI keeps its low 4 bits.

`[bp+0xE]` is x. `[bp+0x10]` is y. The destination offset is y shifted
left six times, plus y with its bytes swapped, plus x. When y is below
256 that is `y * 0x140`. `[bp+0x12]` is the byte width. `[bp+0x14]` is the
row count. Each row copies that width shifted right by 1, as words, so an
odd width drops its last byte. The next source row advances by the stride
minus the width. `rep movsw` honors DF. A row count of 0 does not
terminate.

AX ends 0. BX is the source gap. CX ends 0. DX is `0x140` minus the width.
SI, DI, ES, DS, and BP are popped back. CS stays `SEG_091D` because `retf`
does not write `cpu->cs`.

The opening `mov ds` / `mov es` of 0x3020 is overwritten before either
segment is used for a load or a store.

## Test

`src/recomp/fn_0A2D2_test.c`, 780 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, and the retf dispatch. The
independent checks cover the stride word, the 4-byte skip, the paragraph
normalize, the shifted row offset, the odd-width drop, the `0x140` gap,
and the restored registers.

Deviations: none.
