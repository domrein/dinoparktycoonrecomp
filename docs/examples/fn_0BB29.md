# fn_0BB29 — find_hotspot_at (inferred)

Linear address 0x0BB29.

## Behavior

find_hotspot_at.c - cleaned body of fn_0BB29 (linear 0x0BB29).

Far, entry 0B29:0899. Arguments: x ss:[bp+6] (DI), y ss:[bp+8]. Frame
of 4 bytes: the local far pointer [bp-4]:[bp-2] to the current record.
SI and DI are saved. Stack check. Callers: update_cursor (fn_06C43),
park_frame (fn_1C2A6) and recomp_004.c; x is the world x (scroll + x).

Searches the hotspot / object table: ds:[0x3C54] records of 16 bytes at
ds:0x95FD (+0 left, +2 top, +4 right, +6 bottom, +0xA/+0xC callback far
pointer, +0xE enabled). Returns the index of the first enabled record
whose rectangle contains (x, y) (signed compares), and stores its
callback far pointer in ds:[0x91D5]:[0x91D7]. When none matches, the
callback pointer is cleared to 0:0 and -1 is returned.

The name find_hotspot_at is inferred from behavior. fn_0BB29 is a
one-line shim.

src/recomp/fn_0BB29_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for find_hotspot_at (fn_0BB29).
Far routine, arguments x ss:[bp+6] and y ss:[bp+8]. fn_031FF (stack
check) is the harness stub. Word ds:[0x3C54] (record count) is -1..6,
12 or random. The 16-byte records at ds:0x95FD get left/top in a small
range around 0 (including negative values), right = left + 0..20,
bottom = top + 0..20, a random callback pointer at +0xA/+0xC and an
enabled word that is 0 on a quarter of the records. x and y are small
values around the rectangles or random. ds:[0x3DE4] is 0 on a quarter
of the cases else 0xFFFF. DS is 0x2000, the stack at 8000:F000. Full
CPU (including flags), full memory image and event logs compared
against the verbatim lifted copy.

## Deviations from original

none

## Name

find_hotspot_at, inferred from behavior. fn_0BB29 stays as a one-line shim in find_hotspot_at.c.
