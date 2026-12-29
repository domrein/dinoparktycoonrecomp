# fn_2FB9B — store_block_in_swap_file (inferred)

Linear address 0x2FB9B.

## Behavior

Near, entry 2EE1:0D8B. Register arguments: ES = block segment (size in
paragraphs at es:[2]), SI = loader descriptor. BP gets the first slot.

Swap-file loader store. Remaining ds:[0x7484] = es:[2] - 1; BX = SI;
ES = ES + 1 (past the header); DI = 0xFFFF. Loop:
  - find_free_table_slot (fn_2F9C0) returns a slot in DX;
  - if DI != 0xFFFF, the previous slot ds:[bx+0xE]:[DI] = DX (chain);
    otherwise BP = DX (first slot);
  - CX = min(0x20, remaining) paragraphs; seek_swap_block (fn_2FC6C)
    seeks the swap file to slot DX * 256; INT 21h AH=40h writes CX * 16
    bytes from ES:0000;
  - ES += CX; remaining -= CX; DI = DX; slot ds:[bx+0xE]:[DI] = 0xFFFE
    (end of chain); repeat while remaining != 0.

Name inferred from behavior. fn_2FB9B is a one-line shim.

src/recomp/fn_2FB9B_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x746E (the swap-file loader) slot +2, the store routine, called by swap_out_heap_blocks, which restores DX and ES after it and reads neither flags nor registers.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FB9B_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Both sides of the DI == 0xFFFF test and of the min(0x20, remaining) choice ran, and the loop ran once and several times. Block sizes 1..0x70 paragraphs; size 0 (remaining 0xFFFF) is left out to keep the run bounded. The address shim is not called by the test.

## Deviations from original

none

## Name

store_block_in_swap_file, inferred from behavior. fn_2FB9B stays as a one-line shim in store_block_in_swap_file.c.
