# fn_2CD45 — disaster_events (inferred)

Linear address 0x2CD45. Far call, no arguments.

## Behavior

- Only run when working cash ds:0xBAD4 >= VARS 86 (signed high word, unsigned low word).
- Sum the dino counts of the occupied pens.
- Periodic fees, unless ds:0x6FCB is set: in month 6 the license fee = dino count x VARS 89, charged only if less than working cash; in month 1 parking lot repaving = lots x VARS 88, if nonzero. Each fee is formatted into a message (0xDB / 0xDC), shown, subtracted from working cash ds:0xBAD4 and committed cash ds:0x5C3A, and added to the monthly ledger.
- Pick a random starting bit 1 << (rand() % 8) and walk the 8 event bits: skip bits already in ds:0xBF5A, bits whose index + 5 > periods ds:0xBF63, and bits where rand() % 100 >= VARS 87. Otherwise set the bit and run event 1, 2 (kill some dinos), 4 (rustlers take the most valuable pen), 8, 0x10 or 0x20.

## Test

src/recomp/fn_2CD45_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

disaster_events, inferred from behavior. fn_2CD45 stays as a one-line shim.
