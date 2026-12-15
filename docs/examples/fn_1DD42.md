# fn_1DD42 (linear 0x1DD42)

Cleaned body of a once-per-update routine that compares a 10-entry table (ds:0x4384, 0x14 bytes each) with the copy saved last time, counts and charges changes, then saves the table. The name `tally_table_changes` is inferred from behavior; what the table holds is not traced yet. `fn_1DD42` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 29 (survey category C, 1 hit). The hit is a false positive: `mov ax, 0xC8` is the 200-byte length (10 x 0x14) of the table copy, not a screen height. Depth 3.

## Behavior

Far, entry `1D0A:0CA2`, no arguments; SI is saved and restored.

1. `ds:[0xBA94] = 0`, call fn_13F21.
2. For i = 0..9 (BX = i * 0x14 by `imul` before each access): if `saved[i]+0xC` (ds:0xB928) is nonzero and `current[i]+0xC` (ds:0x4390) is 0, call `fn_176EC(i)`. If `saved[i]+0xA` (ds:0xB926) is not 0xFFFE, increment `ds:[0xBA94]`.
3. If `ds:[0x6FAE]` is 0xFFFF, it becomes `ds:[0xBA96]`.
4. For i = 0..9: if `current[i]+0xA` (ds:0x438E) is less (signed) than `saved[i]+0xA`, add the sign-extended word `ds:[0x5A3E + 2 * ds:[0x6FAE]]` to the 32-bit `ds:[0x585A]`.
5. `fn_04FB8(ds:0x4384, ds:0xB91C, 0xC8)`, which saves the table (the copy routine itself is not cleaned yet).
6. Add the 32-bit `ds:[0x585A]` to the 32-bit slot `ds:[0xC21B + 4 * ds:[0xCCFE]]`. Copy `ds:[0xBAD4..7]` to `ds:[0x5C3A..D]`.

## Callers checked

- fn_1DFF3 (recomp_011.c:6126) is the only direct caller; after the call it stores `ds:[0x3C5C] = 1` and jumps, without reading AX, DX or flags.
- No `call far 1D0A:0CA2` in the image (the call above is a near-segment far call the lift resolves), and no slot store. Dispatch entry 0x1DD42. The test compares everything.

## Test

`src/recomp/fn_1DD42_test.c`, 3000 cases. The callees are recorded stubs (call order, SP and pushed words compared). Table fields are random; in a third of the cases some +0xC words are zeroed, some saved +0xA words set to 0xFFFE, and `ds:[0x6FAE]` set to 0xFFFF, so every branch runs. Full CPU, full memory image and event logs compared.

## Widescreen notes

No screen-size constant. `mov ax, 0xC8` (recomp_011.c, the `fn_04FB8` call) is a byte count, 10 entries x 0x14 = 200 bytes. **Remove it from the widescreen candidate list**: changing it would corrupt the table copy.

## Deviations from original

None.

## Name

`tally_table_changes`, inferred from behavior (diff against the saved copy, counters, then save). A traced name waits for the meaning of the table at ds:0x4384 (entries +0xA and +0xC) and of the per-index price table at ds:0x5A3E.

## Open questions

- What is the 10-entry table at ds:0x4384? Fields +0xA (compared for a decrease, charged at ds:0x5A3E[ds:0x6FAE]) and +0xC (a transition to 0 calls fn_176EC).
