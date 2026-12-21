# fn_0BB0B — reset_object_tables (inferred)

Linear address 0x0BB0B.

## Behavior

Far, entry 0B29:087B. No arguments, no frame. Called when a screen
is entered (21 callers).

Clears the object and icon lists:
  - word ds:[0x3C54] = 0 (object count, 16-byte records at ds:0x95FD);
  - word ds:[0x3C56] = 0 (bottom-bar icon count, 10-byte records at ds:0x9139);
  - word ds:[0x95F3] = 0xFFFF (first bottom-bar icon: none).

## Test

src/recomp/fn_0BB0B_test.c, 4000 cases. fn_031FF (stack check) is stubbed; the
stack limit sometimes triggers it. The three words start random. The stack is
at 8000:F000. Full CPU (including flags), full memory image and event logs
compared against a verbatim lifted copy.

## Deviations from original

none

## Name

reset_object_tables, inferred from behavior. fn_0BB0B stays as a one-line shim in reset_object_tables.c.
