# fn_1D0A0 (linear 0x1D0A0)

Copies a set of live DGROUP values into a parallel set (a dword into the cash total at ds:0xBAD4, one word, and four blocks through fn_04FB8), unless ds:[0x3C5E] is 5. Proposed name `save_period_snapshot` (inferred from behavior). fn_1D0A0 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 10 (ledger order 257), depth 1 (calls fn_031FF and fn_04FB8). Category C: the survey flagged its `mov ax, 0xC8` (200).

## Behavior

Far, entry SEG_1D0A, no arguments. Stack check (cmp ds:[0x3DE4], sp / ja over a far call to fn_031FF). If ds:[0x3C5E] != 5:

| From | To | Size |
|---|---|---|
| ds:[0x5C3A] | ds:[0xBAD4] | dword (AX/DX) |
| ds:[0x6FAE] | ds:[0xBA96] | word |
| ds:0x6F88 | ds:0xB9F6 | 0x0C bytes (fn_04FB8) |
| ds:0x6F94 | ds:0xB9E4 | 0x12 bytes (fn_04FB8) |
| ds:0x4384 | ds:0xB91C | 0xC8 bytes (fn_04FB8) |
| ds:0x6FA6 | ds:0xB914 | 0x08 bytes (fn_04FB8) |

Each fn_04FB8 call pushes length, source far pointer and destination far pointer, then drops 10 bytes with add sp, 0xA. retf.

Ghidra (2d0a:0000, ok) shows the same four copies.

## Callers checked

15 far call sites in 13 callers (`grep -n "fn_1D0A0" src/recomp/gen/*.c`: recomp_007.c x4, recomp_011.c x5, recomp_012.c x5, recomp_014.c x1). The instruction after each call is a push, a store, a compare of another global, a load of a constant, or a jmp; none reads AX/DX or flags from this call. It is also a dispatch table entry, so the test still compares everything.

## Plan

Test first against a verbatim lifted copy, with fn_031FF (harness stub) and fn_04FB8 (local stub that records its arguments and writes a marker through the destination) stubbed. Clean body: the stack check as a call, a copy_block helper for the four identical push/call/add sequences, the 0xC8 commented as a byte count.

## Results

src/recomp/fn_1D0A0_test.c: 4000 cases pass (skip path when ds:[0x3C5E] == 5, stack check taken and not taken, random registers, flags and memory). Full CPU, full memory and the event log (fn_031FF and fn_04FB8 calls with their arguments and SP) match.

## Widescreen

The 0xC8 (200) the survey flagged is the byte length of the third block copy (ds:0x4384 -> ds:0xB91C), not a screen height. No screen constant or resolution check here. Unchanged.

## Deviations from original

None.

## Name

`save_period_snapshot`, inferred: it copies live values (including a dword into the cash total ds:0xBAD4) into a parallel set and is skipped in state 5 of ds:[0x3C5E]. Which period it snapshots is not traced.

## Open questions

- What ds:[0x3C5E] == 5 means (a game mode or screen id?).
- fn_04FB8 is assumed to be a far block copy from its arguments; it is still lifted.
