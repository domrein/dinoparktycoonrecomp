# fn_290BC (linear 0x290BC)

Cleaned body of 28FF:00CC. It resets a large block of park session globals and tables: words and bytes to 0 or 0xFFFF, 22 tables cleared with memset, a 200-byte block copy, the 20-byte records at ds:0x438E, and a call to fn_0C596. The name reset_park_session_state is inferred from behavior. fn_290BC stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 27: survey category C (one 0xC8 hit). Depth 2; callees fn_031FF, fn_05000 (memset), fn_04FB8 (block copy) and fn_0C596.

## Behavior

Far, no arguments, no frame (SI is saved).

- Words set to 0: 0x6FB4, 0x6FB2, 0xBF63, 0xBF61, 0xCCFA, 0xCCFC, 0xCCFE, 0x6FB0, 0xBFDB, 0xBFDD, 0xBFE1, 0xBFDF, 0x6FCB, 0x6FC9.
- memset(far ds:off, 0, len) for 22 tables (CLEARS in the cleaned file, in the lift's order), e.g. 0x6F94/0x12, 0xCBF3/0xF0, 0xBFE3/0x28.
- The far pointer ds:[0xBFC7] points to a record. Its dword at +4 is copied into the four slots ds:0xBFCB + 4*i (the same value four times, as in the lift); on the first copy the low word goes to the host hook economy_note_ticket (economy.c), which the lifted code calls and the cleaned body keeps; its dword at +0 goes to 0xBFBB, 0x5C3A, 0xBAD4 and 0x6FB8. Byte ds:[0xBB37] = 1.
- For i < ds:[0x444C] (signed), the 20-byte record at ds:0x438E + 20*i gets 0xFFFE, 0, 0xFFFF, 0, 0.
- fn_04FB8(far ds:0xB91C, far ds:0x4384, 0xC8): a 200-byte copy (also seen in fn_1D0A0 save_period_snapshot).
- Then more words to 0 or 0xFFFF, memset(ds:0xBB24, 1, 0x14), fn_0C596(), and the last words (0x6BFE, 0x6864/0x6860/0x6862, 0x5EE1, 0x5852, 0x5858 = 0xFFFF; 0xBF24, 0x685C, 0x5854/0x5856, 0x585A/0x585C = 0).
- Exit: AX = 0xFFFF; flags from add sp, 8 and the three xor ax, ax after it.

## Callers checked

- Direct callers: recomp_007.c (2 sites), recomp_010.c, recomp_011.c and recomp_013.c (2), from `grep -n "fn_290BC(cpu)" src/recomp/gen/*.c`, plus the dispatch entry. The test compares everything.

## Test

src/recomp/fn_290BC_test.c, 3000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for fn_05000 (4 arguments), fn_04FB8 (5) and fn_0C596 (none), each returning scripted AX, BX, CX, DX, ES. Compared: every CPU field, the whole memory image and the event log (all 23 memsets with their arguments, in order). ds:[0x444C] ranges over -2..24.

## Deviations from original

None.

## Name

reset_park_session_state, inferred: it only resets globals, and its callers run it when a park session starts. The individual globals are not traced here.

Widescreen: the survey hit 0xC8 is the length of the fn_04FB8 copy (200 bytes), not a screen height. No screen constant.
