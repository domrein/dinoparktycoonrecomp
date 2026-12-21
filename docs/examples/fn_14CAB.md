# fn_14CAB — commit_actor_location (inferred)

Linear address 0x14CAB.

## Behavior

Far, entry 13C5:105B. One far pointer argument ss:[bp+6]:[bp+8], a
0x30-byte actor record (array far ds:[0xA5EE]). No saved registers.
Stack check.

  +0x1A = (+0x26 == -1) ? 0 : 1
  byte ds:0xA498[+4]--      (location the actor leaves)
  byte ds:0xA498[+6]++      (location the actor enters)
  if +0xC == 2: +0x1C = 0
Called from fn_14CFC and fn_15437 (push cs / near calls) after they
change the actor's location words.

Widescreen: none.

## Test

src/recomp/fn_14CAB_test.c, 4000 cases. One far pointer argument: the record at 3000:0100..0x0400. Record words +0x26 (FFFF or other), +0xC (2 or other), +0x4 and +0x6 (location indexes 0..0x40, sometimes equal) cover both branches. fn_031FF is the harness stub. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

commit_actor_location, inferred from behavior. fn_14CAB stays as a one-line shim in commit_actor_location.c.
