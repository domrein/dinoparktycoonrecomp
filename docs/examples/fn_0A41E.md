# fn_0A41E (linear 0x0A41E)

Cleaned body of the horizontal XOR. The name `xor_hline` is inferred
from XORing a horizontal span on the screen or in a bitmap. `fn_0A41E`
stays as a one-line shim.

## Why this function

Widescreen survey, category A, not in the top 10. Depth 0. The entry is
`091D:124E`. No `call far 091D:124E` appears in `DINOPARK.EXE`, and
nothing stores that entry in the graphics driver table. The ledger
counts no direct callers.

## Image

`DINOPARK.EXE` at file offset 0xEC1E (linear 0x0A41E plus 0x4800). 162
bytes, last byte `retf`. The byte before it is the `retf` of the
previous function. The next function, `fn_0A4C0`, starts with `push bp`.
The 162-byte sequence occurs once. No Ghidra export is on this machine.

The screen path multiplies y by `0x140` with a real `MUL`. That constant
was not changed. The screen path loads DS from `cs:[0x2E]` and does not
hardcode `0xA000`.

## Behavior

Far. `[bp+0xA]` and `[bp+0xC]` are the two x endpoints, ordered as
unsigned values. The inclusive span is `(higher - lower) + 1` in 16
bits. The pair 0 and 0xFFFF wraps to span 0 and draws nothing.
`[bp+0xE]` is y. `[bp+0x10]` is a pattern word. Only the low byte is
used, and it is copied into both bytes of BX, so a pattern of `0x12AB`
XORs with `0xABAB`.

`[bp+6]` and `[bp+8]` are a far pointer. When the segment is 0 this is
the screen path. DS becomes the first window segment at `cs:[0x2E]`.
SI is the lower x plus the low 16 bits of `y * 0x140`. `cs:[0x1C]` is
not written. For y = 0xFFFF and a lower x of 0, SI is 0xFEC0.

When the segment is not 0 this is the bitmap path. The word at the far
pointer is the stride. The address starts 4 bytes past that pointer. y
times the stride is a real `MUL`. If the high word is not 0, DS gains
`0x1000` once. A high word of 2 does not add `0x2000`. The low word is
normalized so SI is 0..15 and DS holds the paragraph. The lower x plus
the pointer offset is then added to that nibble with a 16-bit add, and
a carry out of that add is dropped. The span is stored at `cs:[0x1C]`.
AX and BX are pushed around the normalize; those words stay in memory
below the final SP.

The span is XORed at DS:SI. Each even pair is a word XOR. An odd span
XORs one more byte with the pattern's low byte. The pointer advances by
two `INC SI` steps, so DF does not reverse the walk. A span of 0 does
not terminate early; it simply has no bytes to XOR.

On the screen path AX ends as the window segment. On the bitmap path AX
is the low 16 bits of y times the stride. BX is the duplicated pattern
byte. CX is the odd bit of the span. DX is the span shifted right by 1.
SI, DI, ES, DS, and BP are popped back. CS stays `SEG_091D` because
`retf` does not write `cpu->cs`.

The opening `mov ds` / `mov es` of 0x3020 is overwritten before either
segment is used for a load or a store. An unreachable `nop` sits between
the high-word test and the DS bump. Both branches jump over it.

## Test

`src/recomp/fn_0A41E_test.c`, 300 cases. The cleaned body matches the
lifted copy on the full CPU, the full memory image, and the retf
dispatch. The independent checks cover the unsigned endpoint order, the
`0x140` multiply, the single `0x1000` bump, the paragraph normalize, the
duplicated pattern byte, the odd trailing byte, the scratch word at
`cs:[0x1C]`, and the two words the bitmap path pushes.

## Deviations from original

None.
