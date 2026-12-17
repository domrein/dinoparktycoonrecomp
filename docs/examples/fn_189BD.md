# fn_189BD (linear 0x189BD)

Cleaned body of a per-frame sequence step: ds:[0xBB1A] walks through a short sequence that slides shape record 0 up to the screen centre, then centres records 2 and 3 at (160 - w/2, 100 - h/2) and draws them, then counts ds:[0xBB42] down and sets game state 0xE. The name step_centered_shape_sequence is inferred from behavior. fn_189BD stays as a one-line shim.

## Why this function

Widescreen slice 0 (category BD): hardcodes the screen centre 160 / 100 for horizontal and vertical centering.

## Behavior

Far, no arguments, 4-byte frame. The jump table at cs:[0x0CCE] is now a switch on the table word (unknown words go to recomp_dispatch, as in the lift). See the header comment in step_centered_shape_sequence.c. The unreachable epilogue after the step-0 return is not represented.

## Callers checked

- Reached through the dispatch table / far calls; the test compares every register, flag and memory byte.
- Dispatch table entry 0x189BD.

## Test

src/recomp/fn_189BD_test.c, 4000 cases on src/recomp/test/harness.h with fn_031FF and four callees stubbed. Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None observable (jump table as switch; unreachable epilogue not represented).

## Name

step_centered_shape_sequence, inferred: step counter ds:[0xBB1A], DG_FONT shape records centred on (160, 100), countdown ds:[0xBB42] ending in game state 0xE.

## Open questions

- What the sequence shows (title / logo cards?) is not traced; fn_0C392 / fn_0C33E roles unconfirmed.
- The lift appends two more routines after this one (from 0x174 and 0x279); the one at 0x279 also writes x = 0xA0 - w/2. They stay lifted under their own entries.
