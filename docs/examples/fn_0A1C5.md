# fn_0A1C5 (linear 0x0A1C5)

Cleaned body of the VGA row clear. The name `clear_vga_rows` is inferred
from clearing a word span in segment 0xA000. `fn_0A1C5` stays as a one-line
shim.

## Why this function

Widescreen survey, category A, not in the top 10. Depth 0, 0 direct
callers. The entry is `091D:0FF5`. No `call far 091D:0FF5` appears in
`DINOPARK.EXE`. Dispatch on linear `0x0A1C5` is the way in.

## Image

`DINOPARK.EXE` at file offset 0xE9C5 (linear 0x0A1C5 plus 0x4800). 66
bytes, last byte `retf`. The byte before it is the `retf` of the previous
function. The next function, `fn_0A207`, starts with `push bp`. The 66-byte
sequence occurs once. No Ghidra export is on this machine.

`mov ax, 0xA000` occurs once, and `cs:[0x2C]` is read twice. Neither the
segment nor the stride was changed.

On the swap path the `jl` lands on a `nop` and then the `xchg`. The `nop`
changes no register or flag.

## Behavior

Far. `[bp+8]` and `[bp+0xA]` are the two row words. `[bp+6]` is not read.
The signed-lower row is the start. The inclusive span is (higher - lower)
+ 1. The plane stride at `cs:[0x2C]` is multiplied by that span; the low
16 bits, shifted right by one, are the number of words cleared. Destination
ES is 0xA000 and DI is the low 16 bits of stride times the start row.
`rep stosw` writes zeros, honoring DF.

AX is 0. CX is 0. BX is the signed-lower row. DX is the high half of
stride times the start row. Exit flags are the second multiply's CF and
OF, the shift's SZP, and the increment's AF. SI, DI, ES, DS, and BP are
popped back. CS stays `SEG_091D` because `retf` does not write `cpu->cs`.

## Test

`src/recomp/fn_0A1C5_test.c`, 347 cases. The cleaned body matches the lifted
copy on the full CPU, the full memory image, and the retf dispatch. The
independent checks cover the inclusive span, the stride left unchanged, and
the zeros at segment 0xA000, including DF set.

## Deviations from original

None.
