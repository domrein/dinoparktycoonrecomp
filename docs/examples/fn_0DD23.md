# fn_0DD23 — load_level_entries (inferred)

Linear address 0x0DD23.

## Behavior

Far, entry 0D88:04A3; near calls from load_view_level. Arguments: file handle and file name. BP, SI, DI saved; 0x62 bytes of locals. Stack check.

Loads the 0x19-byte entries of a view level through the buffered reader fn_083BA (buffer ds:[0xA242]:ds:[0xA240]), refilling when fewer bytes remain than needed, allocating and locking a handle per entry, copying the two data blocks, setting entry +0x13 when video mode ds:[0x3C4A] == 2, and unlocking. Then, if the level's object byte count is nonzero, loads the object records and links each length-prefixed record into ds:0xA8F8.

The name load_level_entries is inferred from behavior. fn_0DD23 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- load_view_level.c: near calls 0x049E (two).
- DINOPARK.EXE: near calls at linear 0x0DB15 and 0x0DB42.

## Test

Fidelity test for load_level_entries (fn_0DD23). Reader stub returns remaining counts 0, < 0x10, 0x10, larger, and with high word 1 or 0xFFFF. Copy/move stubs copy bounded byte ranges. lock_handle returns a block with length-prefixed records. Stubs sometimes change re-read globals.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: entry loop entered and skipped, all three refill decisions both ways, video mode 2 and not, object section present and absent, object loop entered and skipped. Every branch and exit reached.

## Deviations from original

none

## Name

load_level_entries, inferred from behavior. fn_0DD23 stays as a one-line shim in load_level_entries.c.
