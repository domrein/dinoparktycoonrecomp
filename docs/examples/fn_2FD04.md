# fn_2FD04 — store_block_in_xms (inferred)

Linear address 0x2FD04.

## Behavior

Near, entry 2EE1:0EF4. Register arguments: ES = block segment (size at
es:[2]), SI = loader descriptor. BP gets the first slot.

XMS loader store. The XMS move block at ds:0x74A0 is set up: length high
word 0, source handle 0 (conventional), destination handle ds:[0x7498],
source segment ES + 1, source offset 0. Remaining ds:[0x74B0] =
es:[2] - 1; BX = SI; DI = 0xFFFF. Loop:
  - find_free_table_slot returns a slot in DX; if DI != 0xFFFF the
    previous slot ds:[bx+0xE]:[DI] = DX, otherwise BP = DX;
  - destination offset = slot DX << 8 (eight shl/rcl pairs) in
    ds:[0x74AC]/ds:[0x74AE];
  - CX = min(0x20, remaining); length ds:[0x74A0] = CX * 16;
  - XMS AH=0Bh move, SI = 0x74A0, through far ds:[0x749C];
  - source segment ds:[0x74A8] += CX; remaining -= CX; DI = DX;
    slot ds:[bx+0xE]:[DI] = 0xFFFE; repeat while remaining != 0.

Name inferred from behavior. fn_2FD04 is a one-line shim.

src/recomp/fn_2FD04_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. No 320/200/4:3 constant.

## Callers checked

- Loader descriptor ds:0x7486 (the XMS loader) slot +2, the store routine, called by swap_out_heap_blocks, which restores DX and ES after it.
- Reached only through the loader descriptor slots (dispatch_near from segment 2EE1) or the dispatch table, so the test compares the full exit state, including carry.

## Test

src/recomp/fn_2FD04_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

Coverage (llvm-cov line counts): Every line of the cleaned body ran. Both sides of the DI == 0xFFFF test and of the min(0x20, remaining) choice ran, and the loop ran once and several times. Block sizes 1..0x70. The address shim is not called by the test.

## Deviations from original

none

## Name

store_block_in_xms, inferred from behavior. fn_2FD04 stays as a one-line shim in store_block_in_xms.c.
