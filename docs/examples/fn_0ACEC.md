# fn_0ACEC (linear 0x0ACEC)

Loads a run of VGA palette entries during vertical retrace. `[bp+6]`
is the first DAC index. `[bp+8]` is the number of colours. The far
pointer at `[bp+0xA]` is the RGB bytes, three per colour. The name
`load_palette_retrace` is inferred from that. `fn_0ACEC` is a
one-line shim. Dispatch calls `load_palette_retrace`.

## Why this function

Next-40 order 3 on current main. `fn_09570` and `fn_0A207` already
have branches. Depth 0. The ledger counts 161 instructions because
the lifted body keeps going after `retf`. The image routine is 59
bytes and ends at that `retf`. Widescreen category A on the survey
row, from the bytes the lifter appended.

## Image

`DINOPARK.EXE` at file offset 0xF4EC (linear 0x0ACEC plus 0x4800).
The routine is `push bp` through `retf` (`CB`) at byte 0x3A. One far
call of `091D:1B1C`, from `fn_101F0`. No Ghidra export is on this
machine.

The byte after `retf` is the start of the word table at `cs:[0x1B57]`
(linear 0xAD27). At file offset 0x4F inside this span (linear
0xAD3B, `091D:1B6B`) another `push bp` routine begins and ends at the
byte before `fn_0AE54`. The lifter decoded the table and that routine
as instructions after `return`. They do not run as part of
`fn_0ACEC`.

## Callers checked

`fn_101F0` (`recomp_008.c`) far-calls `091D:1B1C` and then adds 8 to
SP. It does not read a register result. The four words it pushes,
last one first, are:

- `[bp+6]`, the DAC index (`fn_101F0`'s `[bp+0xA]`)
- `[bp+8]`, the colour count (`[bp+0xC] - index + 1`)
- `[bp+0xA]` / `[bp+0xC]`, the far pointer (`[bp+6] + index * 3`,
  and `[bp+8]`)

The test compares the full CPU, the full memory image, and the port
and dispatch log.

## Behavior

Far. Entry `091D:1B1C`. Pushes BP, ES, SI, DI, DS. The opening
`mov ax, 0x3020; mov ds, ax; mov es, ax` is overwritten by `lds`
before DS is used. ES is not used for a load or a store.

`lds si, [bp+0xA]`. CX becomes `[bp+8]`, then CX becomes CX * 3
(`shl ax, 1; add cx, ax`). DX is `0x3DA`. The first loop reads that
status port and repeats while bit 3 is set. The second loop reads it
and repeats while bit 3 is clear. `0x3DA` and bit 3 are the image's.

DX becomes `0x3C8`. AX is `[bp+6]`. `cli`. AL is written to `0x3C8`.
DX increments to `0x3C9`, keeping CF. Then `count * 3` times: `lodsb`,
write AL to `0x3C9`. `lodsb` steps SI by 1, or by -1 when DF is set.
`loop` does not change flags. A colour count of 0 makes CX 0, and
`loop` then runs 65536 times. That case is not in the grid.

`sti`. Pops DS, DI, SI, ES, BP, then `retf`. `retf` does not write
`cpu->cs` or `cpu->ip`. SP ends at entry plus 4. Exit IF is set.

## Test

`src/recomp/fn_0ACEC_test.c`, 113 cases. The cleaned body matches the
image routine on the full CPU, the full memory image, and the port
and dispatch log. The cases cover DF, a DAC index whose high byte is
not written, colour counts 1, 2, 3, and 8, entry IF set and clear,
and a return IP of 0, 0xFFFF, and 0x1234. Status reads are port
`0x3DA`. The index byte is written to `0x3C8`. Each following byte is
written to `0x3C9`.

## Deviations from original

None. The bytes after `retf` are not this routine.

## Naming

Inferred from the copy: a colour count and an RGB pointer are written
to the DAC, bracketed by the vertical-retrace bit. No caller supplies
a symbol.

## Open questions

`ds:[0xA28E]` is set to `0x1B6B` with segment `0x091D` at `ds:[0xA290]`
(`recomp_007.c`). `fn_11049` plants the same far pointer. That entry
is linear 0xAD3B. It has no dispatch key. The lifter left it after
`fn_0ACEC`'s `return`, so the recomp does not run it today either.
A colour count of 0 was not executed.
