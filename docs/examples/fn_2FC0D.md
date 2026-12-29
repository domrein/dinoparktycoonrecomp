# fn_2FC0D — load_block_from_swap_file (inferred)

Linear address 0x2FC0D.

## Behavior

Near, entry 2EE1:0DFD. Register arguments: DX = block size in
paragraphs, BX = first slot, SI = loader descriptor, ES = destination
block segment.

Swap-file loader reload. Remaining ds:[0x7484] = DX - 1; BX and SI are
swapped (push bx, push si, pop bx, pop si); ES = ES + 1; ES saved. Loop:
  - CX = min(0x20, remaining); seek_swap_block (fn_2FC6C) seeks to slot
    SI * 256; INT 21h AH=3Fh reads CX * 16 bytes into ES:0000;
  - ES += CX; remaining -= CX; flags saved;
  - AX = slot ds:[bx+0xE]:[SI] (next slot); that slot = 0xFFFF (freed);
    ds:[bx+0xC] incremented; SI = AX; flags restored;
  - repeat while remaining != 0. ES restored.

Name inferred from behavior. fn_2FC0D is a one-line shim.

src/recomp/fn_2FC0D_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x746E (the swap-file loader) slot +0, the reload routine, called by lock_handle, which uses ES after it (mov dx, es).
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FC0D_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Both sides of the min(0x20, remaining) choice ran, and the loop ran once and several times. Sizes 1..0x70; size 0 is left out to keep the run bounded. The address shim is not called by the test.

## Deviations from original

none

## Name

load_block_from_swap_file, inferred from behavior. fn_2FC0D stays as a one-line shim in load_block_from_swap_file.c.
