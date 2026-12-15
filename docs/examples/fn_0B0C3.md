# fn_0B0C3 (linear 0x0B0C3)

Transparent blit of a byte-per-pixel image into a bitmap whose row step is the global plane stride cs:[0x2C], optionally mirrored left-right. Proposed name `blit_transparent_to_bitmap` (inferred from behavior). fn_0B0C3 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 2 (ledger order 3), depth 0 (a leaf: no calls). Category A: it reads the plane stride cs:[0x2C] three times.

## Behavior

Far, entry SEG_091D, standard frame (push bp / es / si / di / ds).

| Arg | Meaning |
|---|---|
| [bp+6]/[bp+8] | source far pointer, one byte per pixel, read with lodsb (DF honored) |
| [bp+0xA]/[bp+0xC] | destination bitmap far pointer; its first word is copied to cs:[0x1C], pixels start 4 bytes in |
| [bp+0xE] | x |
| [bp+0x10] | y (times cs:[0x2C], a real MUL) |
| [bp+0x12] | rows (DX, 0 = 65536) |
| [bp+0x14] | columns per row (LOOP count, 0 = 65536), re-read every row |
| [bp+0x16] | width, used only when mirroring |
| [bp+0x18] | mirror flag: non-zero starts at x + width - 1 and walks DI down |

Both far pointers are normalized to a paragraph. If y * stride overflows 16 bits, ES gains 0x1000 once. Each row adds cs:[0x2C] (re-read every row) to the row start with CLC / ADC, and a carry adds 0x1000 to ES. Source byte 0 is transparent (skipped, DI still moves). No return value; AX/BX/CX/DX and flags end as the lift leaves them.

Ghidra (191d:1ef3, status ok) agrees on the loop shape and the transparency test; it drops the register results and the DF dependency of lodsb, as usual.

## Callers checked

`grep -n "fn_0B0C3\|0x0B0C3" src/recomp/gen/*.c`: no direct caller. Only the dispatch table entry `{0x0B0C3, ...}` reaches it, so the test compares everything (full CPU, full memory, dispatch log).

## Plan

Test first against a verbatim lifted copy on src/recomp/test/harness.h, then a structured body: normalize helper, one row loop with a mirror flag instead of two copies, INC/DEC with CF kept. The dead `mov ax, 0x3020 / mov ds, ax / mov es, ax` is not repeated (all three are overwritten before use).

## Results

src/recomp/fn_0B0C3_test.c: 3000 cases pass (random registers, DF and memory; strides 0x140, 0x280 and random; x/y near 16-bit wrap for the MUL-overflow and ADC-carry paths; mirror on and off; rows=0 and cols=0 cases that run 65536 iterations; retf IP 0 and 0xFFFF). Full CPU, full memory and the event log match.

## Widescreen

No screen-size constant in the body. The row step is cs:[0x2C], so this blit follows whatever stride set_plane_stride / set_virtual_width chose (320/4, 640/4 or a wider one later). Nothing changed.

## Deviations from original

None. (The dead DS/ES/AX load at entry is omitted; it has no observable effect, since all three are overwritten before any use.)

## Name

`blit_transparent_to_bitmap`, inferred from behavior: it copies non-zero source bytes into a stride-addressed bitmap and skips zeros. No symbol or proving caller.

## Open questions

- No direct caller; which driver slot or dispatch path uses it is not traced yet.
- cs:[0x1C] gets the destination header word but is not read back here.
