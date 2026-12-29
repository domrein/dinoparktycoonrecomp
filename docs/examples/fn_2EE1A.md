# fn_2EE1A — init_memory_manager (inferred)

Linear address 0x2EE1A.

## Behavior

Far (retf), entry 2EE1:000A. Arguments:
  ss:[bp+6]        handle count (entries of 5 bytes)
  ss:[bp+8]        loader budget (paragraphs / 32 units the loaders may take)
  ss:[bp+0xA] ...  loader indices into ds:0x743A, ended by 0xFFFF
ES, SI and DI saved. No stack check. Called by init_swap_file
(fn_2E634) with (0x24E, 0x40, 2, 0, 1, 0xFFFF).

Sets up the resource memory manager:
  - ds:[0x7438] = 0x7442 (write pointer of the active loader list);
  - for each loader index until 0xFFFF, or while the budget is not 0:
    BX = descriptor ds:[0x743A + index * 2]; call its probe (+8);
    if CF clear, call its init (+4) with AX = 1, DX = budget; if CF
    clear, budget -= descriptor[+0xC] >> 5 and the descriptor is
    appended to the active list;
  - INT 21h AH=48h BX=FFFF gives the largest free DOS block in BX;
    BX -= ds:[0x7432]; INT 21h AH=48h allocates it; ds:[0x7424] = AX,
    ds:[0x742E] = AX + DX (end);
  - table paragraphs = ((count * 5) | 0xF) + 1 >> 4;
  - AX = table segment + table paragraphs; for each active loader,
    init_block_table (fn_2F984) lays out its table and returns the
    next segment in AX;
  - first heap block = AX + 1: ds:[0x742A] = ds:[0x742C] = it,
    clear_block_header (fn_2F48A), size = end - it;
  - clear table paragraphs * 8 words of the handle table;
  - ds:[0x7428] = DI after the clear, rounded down to a multiple of 5;
    handle entry 0 flags = 0xA0;
  - returns DX:AX = (allocated paragraphs - 1) * 16.

The name init_memory_manager is inferred from behavior. fn_2EE1A is a
one-line shim.


Widescreen: none.

## Test

Fidelity test for init_memory_manager (fn_2EE1A).
Far function. Arguments: handle count ss:[bp+6], loader budget
ss:[bp+8], then a 0xFFFF-terminated list of loader indices from
ss:[bp+0xA] (0..7 entries, indices 0..3, sometimes without a
terminator only when the budget is 0). The budget is 0 on some cases.
The loader descriptor table ds:0x743A holds three descriptors at
ds:0x746E, 0x7486 and 0x74B2 as in the executable.
Stub quirks:
 - dispatch_near records (seg, target) and pops the near frame; it
   sets CF on about 1/3 of calls, otherwise clears it. It writes a
   marker into the descriptor's +0xC capacity sometimes, and never
   touches the active list ds:0x7442.. or BX/SI/DI/BP.
 - init_block_table (fn_2F984) is a near recording stub that keeps BX
   (the list pointer) and returns AX advanced by a small random
   amount, as the real routine does.
 - clear_block_header (fn_2F48A) is a near recording stub that keeps
   AX and DX.
 - INT 21h AH=48h goes to the harness int_handler: BX and AX random.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: every branch is taken both ways. Unreachable: the divide-by-zero arm of "div cx" (the divisor is the constant 5) and the fn_2EE1A shim (called by the game, not by the unit test).

## Deviations from original

none

## Name

init_memory_manager, inferred from behavior. fn_2EE1A stays as a one-line shim in init_memory_manager.c.
