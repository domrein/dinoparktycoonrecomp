# fn_193CE — credits_click_handler (inferred)

Linear address 0x193CE. Far, entry 17E5:157E. Click callback slot ds:[0x97EB].

## Behavior

Far. Two word arguments from the click callback slot ds:[0x97EB]:
hotspot id ss:[bp+6] (unused) and event ss:[bp+8] (1 pointer over,
2 pointer left, 3 click). BP saved, no locals. Stack check.
Installed as ds:[0x97EB] = 17E5:157E by the exit sequence fn_19509
(state 0x13).

Event 3 (click): ds:[0x3C5C] = 0x12, the title screen state. Other
events do nothing. AX = 0.

The lifted body continued past its retf into a copy of fn_193F2
(fade_credits_palette), which has its own entry. Nothing jumps there,
so the cleaned body stops at the retf; the copy stays in the comment.

The name credits_click_handler is inferred from behavior. fn_193CE is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- run_exit_sequence (fn_19509) stores 17E5:157E in ds:[0x97EB]; reached indirectly, so the test compares the full exit state.

## Test

DS = 0x2000. Two word arguments: hotspot id ss:[bp+6] and event ss:[bp+8].
The event is 3 (click) in half the cases, otherwise 0, 1, 2, 4 or random.
ds:[0x3C5C] random. The unreachable copy of fn_193F2 after the retf is in
the lifted copy; its callee fn_26707 is a stub that is never called.
Only the stack check fn_031FF (recording stub). Stack limit low or high;
return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy across 4000 cases. Both stack-check paths and both
sides of every compare are covered.

Coverage (llvm-cov gcov -b): Stack check both ways; event 3 and other events; both return forms. The unreachable tail copy of fn_193F2 stays in the commented lifted copy. The address shim is not called by the test.

## Deviations from original

none

## Name

credits_click_handler, inferred from behavior. fn_193CE stays as a one-line shim in credits_click_handler.c.
