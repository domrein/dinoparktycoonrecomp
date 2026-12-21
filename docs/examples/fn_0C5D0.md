# fn_0C5D0 — get_state_changed (inferred)

Linear address 0x0C5D0.

## Behavior

get_state_changed.c - cleaned body of fn_0C5D0 (linear 0x0C5D0).

Far, entry 0B29:1340. No arguments, no frame (no push bp). Stack check.

Returns the state-changed flag word ds:[0x3C60] in AX, the flag set by
mark_state_changed (fn_0C596) and cleared by unmark_state_changed
(fn_0C5AC). Callers include run_view_event_loop (fn_0B73A) and
run_game_state_machine (state 18 loops while it is nonzero).

The name get_state_changed is inferred from behavior. fn_0C5D0 is a
one-line shim.

src/recomp/fn_0C5D0_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for get_state_changed (fn_0C5D0).
Far routine, no arguments. fn_031FF (stack check) is the harness stub.
Word ds:[0x3C60] (state-changed flag) is 0, 1 or random. ds:[0x3DE4] is
0 on a quarter of the cases else 0xFFFF. DS is 0x2000, the stack at
8000:F000. Full CPU (including flags), full memory image and event logs
compared against the verbatim lifted copy.

## Deviations from original

none

## Name

get_state_changed, inferred from behavior. fn_0C5D0 stays as a one-line shim in get_state_changed.c.
