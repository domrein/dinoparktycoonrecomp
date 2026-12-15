# fn_0A4C0 (linear 0x0A4C0)

Cleaned body of the linear vertical line. The name `linear_vline` is inferred
from the caller and the stosb column. `fn_0A4C0` stays as a one-line shim.

## Why this function

Widescreen survey rank 9. One caller, `fn_0F7E9`, on the mode-0 path (the
Mode X path of that caller goes through `ds:[0xA254]` instead). It pushes
six words and drops them with `add sp, 0xC`: a far pointer, X, two Y words,
and a color word. At that call the color is a zero-extended byte. This
function loads the whole word and stosb uses AL.

## Image

`DINOPARK.EXE` at file offset 0xECC0 (linear 0x0A4C0 plus 0x4800). 161 bytes,
last byte `retf`. The next function, `fn_0A561`, starts at linear 0x0A561
with `push bp`. No Ghidra export is on this machine. The bytes were read
from the local image. `mov cx, 0x140` and `mov bx, 0x13F` each occur once
in the function. The `je` at 0xA4E1 lands at 0xA53C, the screen path.

Far frame after `push bp`: bp+6 offset, bp+8 segment, bp+0xA X, bp+0xC Y
anchor, bp+0xE the other Y, bp+0x10 color.

The two Y words are ordered with `cmp` / `jb` (unsigned). The length is
`hi - lo + 1`. When that sum wraps to 0, `loop` runs 65536 times. The screen
path and the bitmap path share that length and then diverge.

## Screen, segment word 0

Start Y is the unsigned minimum. `DX:AX = Y * 0x140`, then AX adds X and a
carry from that add is not added into DX. ES is `cs:[0x2E]`. Each row is
`stosb` plus `add di, 0x13F`, so the net step is 0x140 when DF is clear and
0x13E when DF is set. DF is not changed here. Exit BX is 0x13F. Exit DX is
the high word of `Y * 0x140`. `cs:[0x1C]` is not written.

0x140 and 0x13F stay as they are in the image. This path does not read
`cs:[0x2C]`.

## Bitmap, segment word nonzero

The far pointer's word is the row width. The start Y is bp+0xC, the anchor,
including when that anchor is the higher of the two Y words. The length
still runs forward from there. `Y * width` is a 32-bit product. A nonzero
high word adds 0x1000 to ES once; a high word of 2 or more does not add
0x1000 again. The low 16 bits are then normalized (`and 0xFFF0`, four `shr`,
add to ES, keep the low nibble). The row step after stosb is `width - 1`.
The length is stored at `cs:[0x1C]` and loaded back into CX, so a wrapped
length of 0 is what `loop` sees.

Exit BX is `X + offset + 4`. Exit DX is `width - 1`. The `push bx` around
the normalize leaves that sum in the stack slot.

## Both paths

Exit AX is the color word. Exit CX is 0. DS, ES, SI, DI, and BP are popped
back to the caller's values. CS stays `SEG_091D` because retf does not write
`cpu->cs`. Exit flags are the last `add di, step`. The image's `mov ax,0x3020`
/ `mov ds,ax` / `mov es,ax` are omitted: nothing reads DS afterward, and both
paths overwrite ES before stosb. The fidelity test's full memory compare
covers that.

## Test

`src/recomp/fn_0A4C0_test.c`, 1761 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, and the retf dispatch. The
independent checks cover the 0x140 screen step, the bitmap width step, the
anchor-Y versus minimum-Y split, the single 0x1000 bump, the wrapped
65536-iteration length, and the exit registers.

## Deviations from original

None.
