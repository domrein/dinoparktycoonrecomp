# fn_2EEFF — shutdown_memory_manager (inferred)

Linear address 0x2EEFF.

## Behavior

Far (retf), entry 2EE1:00EF. No arguments. BP and ES saved. No stack
check. Called by fatal_exit.

Shuts the resource memory manager down: INT 21h AH=49h frees the DOS
block at ES = ds:[0x7424]; for each active loader in the list
ds:0x7442 (0-terminated) its shutdown routine (+6) is called; then
ds:[0x7424] = 0.

The name shutdown_memory_manager is inferred from behavior. fn_2EEFF
is a one-line shim.


Widescreen: none.

## Test

Fidelity test for shutdown_memory_manager (fn_2EEFF).
Far function, no arguments. The active loader list ds:0x7442 holds
0..4 descriptor offsets (ds:0x746E, 0x7486, 0x74B2) followed by 0.
Stub quirks: INT 21h AH=49h goes to the harness int_handler.
dispatch_near records (seg, target) and pops the near frame; it
sometimes overwrites the list entry ds:[bx] it was called for and
sometimes ds:[0x7424], to exercise the re-reads after the call; it
leaves BX alone apart from that.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: every branch is taken both ways (empty and non-empty loader lists, stub writes after the shutdown call).

## Deviations from original

none

## Name

shutdown_memory_manager, inferred from behavior. fn_2EEFF stays as a one-line shim in shutdown_memory_manager.c.
