# fn_0B9EE — remove_hotspot_by_id (inferred)

Linear address 0x0B9EE.

## Behavior

Far, one word id. Finds the first 16-byte hotspot record at ds:0x95FD (count ds:[0x3C54], id at +8) with that id; if found, moves the later records down one record with fn_04FB8 unless it is the last, and decrements the count. No direct caller in the executable; reachable through the dispatch table.

## Test

`src/recomp/fn_0B9EE_test.c`, 4000 cases: DS 0x2000; fn_04FB8 and fn_031FF recording stubs; count 0..8 or 0xFFFF (negative); ids from a small set so the id is found at any position or not; fn_04FB8 sometimes changes ds:[0x3C54], decremented after the call; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`remove_hotspot_by_id`, inferred from behavior. `fn_0B9EE` stays as a one-line shim in `remove_hotspot_by_id.c`.
