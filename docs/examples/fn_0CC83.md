# fn_0CC83 — get_path_buffer (inferred)

Linear address 0x0CC83.

## Behavior

get_path_buffer.c - cleaned body of fn_0CC83 (linear 0x0CC83).

Far, entry 0C6A:05E3. Argument: which ss:[bp+6]. Frame of 4 bytes: the
local far pointer [bp-4]:[bp-2] (offset, segment). Stack check. Called
twice from game_startup (fn_0C6A6), both times with 2.

Returns in DX:AX a far pointer to one of the three path buffers that
check_save_path (fn_0CCD7) selects by the same index:
  0 -> ds:0x9A0A, 1 -> ds:0x99BA, 2 -> ds:0x996A, anything else -> 0:0.

The name get_path_buffer is inferred from behavior. fn_0CC83 is a
one-line shim.

src/recomp/fn_0CC83_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for get_path_buffer (fn_0CC83).
Far routine, argument which ss:[bp+6]: 0, 1, 2, 3, -1 or random.
fn_031FF (stack check) is the harness stub. ds:[0x3DE4] is 0 on a
quarter of the cases else 0xFFFF. DS is 0x2000, the stack at 8000:F000.
Full CPU (including flags), full memory image and event logs compared
against the verbatim lifted copy.

## Deviations from original

none

## Name

get_path_buffer, inferred from behavior. fn_0CC83 stays as a one-line shim in get_path_buffer.c.
