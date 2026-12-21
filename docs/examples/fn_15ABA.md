# fn_15ABA — step_dino_ai_4bd0 (inferred)

Linear address 0x15ABA.

## Behavior

* step_dino_ai_4bd0.c - cleaned body of fn_15ABA (linear 0x15ABA).

Far, entry 13C5:1E6A. One far pointer argument ss:[bp+6]:[bp+8] (a 0x40-byte
dinosaur instance record). SI is saved; no locals. Stack check.

Dinosaur pen behavior callback using the 3-state script table at ds:0x4BD0
(stride 0x1E bytes per state):
  - if state (+0x1C) == -1 (init): zeroes frame (+0x2), speed (+0x10),
    state (+0x1C), timer (+0x28), sets script pointer (+0x34/+0x36) to
    ds:0x4BD0, calls set_actor_sprite_size (fn_15723) and
    set_dino_pen_field8 (fn_170D0), returns 0;
  - else if the current script word *(far [+0x34] + [+0x2] * 2) == -1:
      state 0: 1-in-5 (rand % 5 == 4) -> state = 1, timer +0x28 = rand % 50;
      state 1: if pen +0x2C is 1 or 3, or rand % 2 == 0 -> state = 0,
        else state = 2;
      state 2: 1-in-4 (rand % 4 == 3) -> state = 0;
    sets script pointer (+0x34/+0x36) to ds:(0x4BD0 + state * 0x1E).
  - returns AX = 0.

The name step_dino_ai_4bd0 is inferred from behavior. fn_15ABA is a
one-line shim.

src/recomp/fn_15ABA_test.c runs a verbatim lifted copy beside this body.

## Test

* Fidelity test for step_dino_ai_4bd0 (fn_15ABA).
Far routine, one far pointer argument (dino record). fn_031FF (stack check),
set_actor_sprite_size (fn_15723), set_dino_pen_field8 (fn_170D0) and
fn_01B4D (rand) are recording stubs. Dino record at 3000:0200, script table
at 4000:0100; covers init (-1), states 0/1/2/other, terminator -1 and
non-terminator words, and pen values 0..5. Stack at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against the
verbatim lifted copy.

## Deviations from original

none

## Name

step_dino_ai_4bd0, inferred from behavior. fn_15ABA stays as a one-line shim in step_dino_ai_4bd0.c.
