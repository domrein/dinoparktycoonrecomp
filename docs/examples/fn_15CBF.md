# fn_15CBF — step_dino_ai_4cde (inferred)

Linear address 0x15CBF.

## Behavior

Far call, entry 13C5:206F. One far pointer argument ss:[bp+6]:[bp+8], a dinosaur instance record. SI saved. Stack check. Corythosaurus handler (species table entry 5). No direct callers.

- If +0x1C == 0xFFFF (init): +0x2 = 0; script pointer = ds:0x4CDE; +0x10 = 0; +0x1C = 0; +0x28 = 0; set_actor_sprite_size; set_dino_pen_field8; AX = 0, return.
- If the script word at frame (+0x2) is 0xFFFF and state <= 3 (unsigned), switch on cs:0x21BE[state]:
  - state 0: +0x1C = 1; +0x28 = rand % 50.
  - state 1: +0x1C = 0 if rand % 2 != 0, else 2; +0x28 = rand % 50.
  - state 2: +0x1C = 3; +0x28 = rand % 50.
  - state 3: +0x1C = 2 if rand % 2 != 0, else 0; +0x28 = rand % 50.
  - default: recomp_dispatch to the table entry.
- Script pointer = ds:(0x4CDE + state * 0x1E). AX = 0, return.

The lifted body continues after its retf with the jump table at cs:0x21BE decoded as code and the separate Diplodocus handler at linear 0x15E16, whose push bp was decoded as part of the table. Nothing in fn_15CBF jumps there. 0x15E16 is cleaned separately in step_dino_ai_4d56.c.

The name step_dino_ai_4cde is inferred from behavior (script table at ds:0x4CDE). fn_15CBF is a one-line shim.

Widescreen: the ledger row has port_int yes and widescreen no. The port_int hits are the jump table and the following bytes decoded as code in the tail (insw, in al, dx), not executed by this function. No 320/200/4:3 constants in fn_15CBF. The embedded Diplodocus init stores 0x7B (123) and 0x15 (21) to record +0xC and +0xE; recorded in todo.md, unchanged. No timing wait.

## Callers checked

- No direct callers; reached indirectly through the species table. In the dispatch table, so the test compares the full exit state.

## Test

State 0xFFFF on a sixth, otherwise 0..3 mostly, sometimes 4..6 or negative so the jump table is skipped. Script end on half. Stubs sometimes change state, frame or script pointer. The real jump table cs:0x21BE (0x20FB, 0x2119, 0x2150, 0x216D, from work/image.bin) is written each case.
The stack is at 8000:F000. Full CPU, full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov): both retf sites; every if both ways; all four switch cases reached. Unreachable: the switch default (state bounded to 0..3). While adding the jump table, the coverage run showed that the cleaned state 3 case had dropped `mov word es:[bx+0x28], dx`; it was restored, and the test then passed. Before the table was seeded, both copies took the default path, so the earlier passing run had not exercised the cases.

## Deviations from original

none
