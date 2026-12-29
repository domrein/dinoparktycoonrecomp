# fn_15BE6 — step_dino_ai_4ca2 (inferred)

Linear address 0x15BE6.

## Behavior

Far call, entry 13C5:1F96. One far pointer argument ss:[bp+6]:[bp+8], a dinosaur instance record. SI saved. Stack check. Coelophysis handler (species table entry 4). No direct callers.

- If +0x1C == 0xFFFF (init): +0x2 = 0; script pointer = ds:0x4CA2; +0x10 = 0; +0x1C = 0; +0x28 = 0; set_actor_sprite_size; set_dino_pen_field8; AX = 0, return.
- If the script word at frame (+0x2) is 0xFFFF: if state == 0, +0x1C = 1 and +0x28 = rand % 20; else if state == 1, +0x1C = 0 and +0x28 = rand % 20.
- Script pointer = ds:(0x4CA2 + state * 0x1E). AX = 0, return.

The name step_dino_ai_4ca2 is inferred from behavior (script table at ds:0x4CA2). fn_15BE6 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants. No timing wait.

## Callers checked

- No direct callers; reached indirectly through the species table. In the dispatch table, so the test compares the full exit state.

## Test

State 0xFFFF on a fifth, otherwise 0, 1 or another small value. Script end on half. Stubs sometimes change state, frame or script pointer.
The stack is at 8000:F000. Full CPU, full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov): both retf sites; every if both ways. No unexecuted lines.

## Deviations from original

none
