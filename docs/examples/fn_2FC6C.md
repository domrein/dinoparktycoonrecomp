# fn_2FC6C — seek_swap_block (inferred)

Linear address 0x2FC6C.

## Behavior

Near, entry 2EE1:0E5C. Register argument: DX = block number. CX and DX
are saved and restored. No stack check.

Eight shl dx,1 / rcl cx,1 pairs make CX:DX = DX * 256, then INT 21h
AX=4200h seeks the handle ds:[0x7482] (opened by fn_2FC9C) from the
start to that byte offset. The callers fn_2FB9B (write, AH=40h) and
fn_2FC0D (read, AH=3Fh) move handle contents in 0x20-paragraph
(512-byte) chunks through this file, the disk alternative to the
extended-memory and XMS paths.

Widescreen: none.

## Test

src/recomp/fn_2FC6C_test.c, 4000 cases. Near. Register argument DX (block). The INT 21h seek is recorded by the harness (dos_int21 stub) and gets scripted results. ds:[0x7482] is random; DX is random, with 0, 1, 0xFF, 0x100 and 0xFFFF on some cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

seek_swap_block, inferred from behavior. fn_2FC6C stays as a one-line shim in seek_swap_block.c.
