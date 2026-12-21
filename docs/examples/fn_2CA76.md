# fn_2CA76 — daily_random_events (inferred)

Linear address 0x2CA76. Far call, no arguments. Uses a jump table at cs:0x3D14, written as a switch.

## Behavior

- Chance = period day ds:0xBF61 * 100 / 12.
- For event bits 1, 2, 4, ... 0x20: if the bit is not set in ds:0xBF5C and rand() % 100 < chance, run the event for that bit:
  - bit 1: no tour guides and visitors nonzero: show message 0x8B + rand() % 3.
  - bit 2: periods ds:0xBF63 >= 8 and guards * VARS 39 < visitors: vandals message 0x5B; halve the food in each food stand (and its saved copy).
  - bit 4: periods >= 10, no vets and rand() % 100 < VARS 82: a dino dies in a random occupied pen; message 0xA4 with the species name.
  - bit 8: parking lot price <= working cash and fewer than 3 parking lots: message 0xE5.
  - bits 0x10 and 0x20: no action.
- After an event that ran (and was not an early exit), set its bit in ds:0xBF5C.

## Test

src/recomp/fn_2CA76_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

daily_random_events, inferred from behavior. fn_2CA76 stays as a one-line shim.
