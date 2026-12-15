# Decomp: fn_0A34C (linear 0x0A34C), named `linear_getpixel`

Widescreen rank 6. No direct caller in the lift. The cleaned body is
`src/recomp/linear_getpixel.c`. `fn_0A34C` stays as a one-line shim. The
dispatch entry for 0x0A34C points at `linear_getpixel`.

The address is `A000:(y * 0x140 + x)`. The stride is the immediate 0x140,
not `cs:[0x2C]`. That formula is unchanged.

## Why this function

It is the next unstarted row after the cursor rectangle and the screen
clip. 25 instructions, zero direct callers. It returns one VGA byte.

## (a) Original assembly

`DINOPARK.EXE` is local only. File offset of linear 0x0A34C is 0xEB4C.
The function is 45 bytes and ends at `retf`. The next image function is
`fn_0A379` (`55 8B EC`). No tail runs past the return. No far-pointer
immediate names this function.

```
A34C:  55              push   bp
A34D:  8B EC           mov    bp, sp
A34F:  06              push   es
A350:  56              push   si
A351:  57              push   di
A352:  1E              push   ds
A353:  B8 20 30        mov    ax, 0x3020
A356:  8E D8           mov    ds, ax
A358:  8E C0           mov    es, ax
A35A:  8B 5E 06        mov    bx, [bp+0x6]
A35D:  8B 46 08        mov    ax, [bp+0x8]
A360:  B9 40 01        mov    cx, 0x140
A363:  F7 E1           mul    cx
A365:  03 D8           add    bx, ax
A367:  8B FB           mov    di, bx
A369:  BB 00 A0        mov    bx, 0xA000
A36C:  8E C3           mov    es, bx
A36E:  26 8A 05        mov    al, es:[di]
A371:  32 E4           xor    ah, ah
A373:  1F              pop    ds
A374:  5F              pop    di
A375:  5E              pop    si
A376:  07              pop    es
A377:  5D              pop    bp
A378:  CB              retf
```

The Ghidra export path is not on this machine. The lifted body, checked
against these bytes, is the spec.

## Arguments

Far call, two words. After `push bp` the frame is return IP, return CS,
then x at `bp+6` and y at `bp+8`. `retf` adds 4 to SP and leaves the two
argument words for the caller. Nothing in the lift calls it directly, so
the test compares the whole CPU, the whole memory, and the `retf`
dispatch.

## Behavior

`mul cx` is 16 by 16. DX keeps the high half. Only the low 16 bits are
added to x, so the offset wraps. ES becomes 0xA000 and AL is the byte at
that offset. `xor ah, ah` zero-extends it and leaves the flags: CF and OF
clear, ZF and PF set, AF from the `add bx, ax`, DF unchanged.

The image loads DS and ES with 0x3020 and then replaces both before any
read. Those two moves are omitted. The pops still restore the caller's
DS and ES, and AX is the pixel. The fidelity test's exit state matches
the lift, which still does the loads.

`retf` dispatches the stacked CS:IP when IP is neither 0 nor 0xFFFF. It
does not write `cpu->cs`. Exit CS stays SEG_091D.

## Test

`src/recomp/fn_0A34C_test.c`, in `make test`. 2504 cases: a grid of x, y,
incoming flags, and return IPs (504) plus 2000 random frames. A verbatim
lifted copy runs beside the cleaned body.

Compared: full CPU, full memory, dispatch seg:off, and an independent
contract (AX is the planted byte, DX is the high half of `y * 0x140`,
CX is 0x140, BX is 0xA000, SI/DI/BP/DS/ES restored, SP is entry+4).

## Deviations from original

None.

## Name

`linear_getpixel` is inferred from the byte read at `A000:(y * 0x140 + x)`.
There is no symbol. `fn_0A34C` stays the shim.
