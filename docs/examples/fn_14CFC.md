# fn_14CFC — update_park_actor (inferred)

Linear address 0x14CFC.

## Behavior

update_park_actor.c - cleaned body of fn_14CFC (linear 0x14CFC).

Far, entry 13C5:10AC; reached by near calls that push CS and 0xFFFF.
One word argument: actor index ss:[bp+6] (SI). SI and DI are saved; a
0xA-byte frame holds the record pointer, the location entry pointer
and a kind. Stack check. Called from fn_14326 and fn_15437.

Advances one 0x30-byte park actor record (far ds:[0xA5EE] + index * 0x30):
  if +0xC != 2: +0x1C = 0
  actor 0x15 with +0x12 == 0x50, ds:[0xA4DA] != -100: 1 in 4 chance
    (+0x12 = 0x71, +0x18 = 2)
  +4 = +6; step the location from the 0xC-byte entry ds:0x4744[+4 * 0xC]
  when the timer +8 runs out, pick new timers (state +0xC == 2 uses
    locations 0x17 / 0x1C / 0x21 and the word table ds:0xA4D4)
  next location +6 in 1000..1004: jump table cs:0x1535 (5 entries)
    1000..1002: maybe move on to a free location, else by direction +0xA
    1003: choose 0x2A / 0x2B from the linked slot +0x2E or at random
    1004: linked slot, or remove_park_actor(index); SI = -1
  if SI != -1: fn_14AB3(SI); if DI != 0: commit_actor_location(record)

The lifted body continues after the retf with jump-table data and a
copy of spawn_park_actor (fn_1518F). They are not reached from this
entry and stay unchanged in the commented lifted copy.

The name update_park_actor is inferred from behavior. fn_14CFC is a
one-line shim.

src/recomp/fn_14CFC_test.c runs a verbatim lifted copy beside this body.

Widescreen: none.

## Test

Fidelity test for update_park_actor (fn_14CFC).
One word argument: actor index 0..31. fn_031FF (stack check), fn_01B4D
(rand), remove_park_actor (fn_142D0), fn_14AB3 and commit_actor_location
(fn_14CAB) are recording stubs. The 32 actor records (0x30 bytes) are
at far ds:[0xA5EE] = 3000:0000. Record words +0x4, +0x6, +0x8, +0xA,
+0xC, +0x12 and +0x2E are chosen to reach the timer, direction,
location 0x17/0x1C/0x21 and slot paths. +0x6 is 1000..1004 on about
half the cases. The jump table cs:0x1535 (segment 13C5) holds its real
targets on 7 of 8 cases and stays random otherwise (then the lifted
switch takes its default, which records recomp_dispatch and returns).
ds:[0xA4DA] is -100 or not. ds:[0x3DE4] is 0 on a quarter of the cases.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

update_park_actor, inferred from behavior. fn_14CFC stays as a one-line shim in update_park_actor.c.
