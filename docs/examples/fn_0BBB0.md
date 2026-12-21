# fn_0BBB0 — find_park_item_index (inferred)

Linear address 0x0BBB0.

## Behavior

find_park_item_index.c - cleaned body of fn_0BBB0 (linear 0x0BBB0).

Far, entry 0B29:0920. Argument: item id ss:[bp+6] (CX). Frame of 4
bytes: the local far pointer [bp-4]:[bp-2] to the current record.
Stack check. Called from draw_park_item (fn_0BDD6), fn_0BF31 and
park_frame (fn_1C2A6).

Searches the park item table: ds:[0x3C56] records of 10 bytes at
ds:0x9139, whose first word is the item id. Returns the index of the
first record with that id, or -1 when none matches. DX counts the
records.

The name find_park_item_index is inferred from behavior. fn_0BBB0 is a
one-line shim.

src/recomp/fn_0BBB0_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for find_park_item_index (fn_0BBB0).
Far routine, argument item id ss:[bp+6]. fn_031FF (stack check) is the
harness stub. Word ds:[0x3C56] (record count) is -1..8, 0x7FFF or
random (negative counts skip the loop). The 10-byte records at ds:0x9139
get ids 0..5 at random, and the searched id is one of 0..5 or random, so
hits at every position and misses both occur. ds:[0x3DE4] is 0 on a
quarter of the cases else 0xFFFF. DS is 0x2000, the stack at 8000:F000.
Full CPU (including flags), full memory image and event logs compared
against the verbatim lifted copy.

## Deviations from original

none

## Name

find_park_item_index, inferred from behavior. fn_0BBB0 stays as a one-line shim in find_park_item_index.c.
