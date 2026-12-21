# fn_0B5A0 — play_demo_record (inferred)

Linear address 0x0B5A0.

## Behavior

play_demo_record.c - cleaned body of fn_0B5A0 (linear 0x0B5A0).

Far, entry 0B29:0310. No arguments. Frame of 0xE bytes: the 11-byte
record [bp-0xE] and the read count [bp-2]. Stack check. Called once per
frame from run_view_event_loop (fn_0B73A), after fn_0C029.

Plays back one step of a demo recording (fn_07683 opens intro.dmo,
ds:0x3F0E, as the file ds:[0x3C6B]:[0x3C6D] and sets ds:[0x96]):
  if word ds:[0x96] (demo playback active) == 0: nothing.
  if word ds:[0x94] (frames left to wait) != 0: decrement it.
  otherwise read_file (fn_19767) reads one 11-byte record into [bp-0xE];
  when it does not return 1 (end of file), the record type becomes 3.
  By the type byte [bp-0xE]:
    1: input record: word +1 -> mouse x ds:[0x7BBA] and ds:[0x9AB5];
       word +3 -> mouse y ds:[0x7BBC] and ds:[0x9AB7]; byte +5 ->
       ds:[0x9AAF]; byte +6 -> ds:[0x9ABB]; word +7 -> ds:[0x9ABD];
       word +9 -> scan code ds:[0x9AB3]; fn_0761E(x, y).
    2: word +1 -> wait count ds:[0x94]; fn_07A6D() clears the mouse
       button state.
    3: fn_0772B() ends playback.
    other: nothing.

The lifted body runs on past its last retf into a copy of
play_view_music (fn_0B666, its own dispatch entry). The tail cannot run
from this entry and is kept verbatim.

The name play_demo_record is inferred from behavior. fn_0B5A0 is a
one-line shim.

src/recomp/fn_0B5A0_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for play_demo_record (fn_0B5A0).
Far routine, no arguments. fn_031FF (stack check) and the callees
fn_0761E, fn_0772B and fn_07A6D are recording stubs. read_file
(fn_19767) is a recording stub that writes 11 random record bytes into
the caller's buffer (ss:[bp-0xE] of the caller, whose BP is intact) and
returns 1 on three calls in four, else 0 or random (short read).
Word ds:[0x96] (demo playback active) is 0 on a quarter of the cases,
else nonzero; word ds:[0x94] (wait count) is 0, 1, small or random. The
record type byte is 1, 2, 3, another value or random. Every stub
returns. The lifted copy's unreachable tail (a copy of fn_0B666) names
fn_086FD, fn_089F8 and fn_087F5, which are stubs too; it never runs.
ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
the stack at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against the verbatim lifted copy.

## Deviations from original

none

## Name

play_demo_record, inferred from behavior. fn_0B5A0 stays as a one-line shim in play_demo_record.c.
