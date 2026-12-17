# fn_0CDDB (linear 0x0CDDB)

The game's top-level state machine. It runs the setup calls, puts the game in state 0x12, and then loops until the state word ds:[0x3C5C] is 0x63. Each pass calls fn_08F75 and runs the routine for the current state (0..0x14). When the loop ends it calls fn_10EEB and returns. Proposed name `run_game_state_machine` (inferred from behavior). fn_0CDDB stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 90 (ledger order 851), depth 21, 132 instructions. Category C: the full-screen rectangle (0, 0)-(0x13F, 0xC7) is pushed as fn_10032's arguments.

## Behavior

Far, entry 0C6A:073B, no arguments, no frame (stack check only).

1. fn_10032(0, 0, 0xC7, 0x13F), the full-screen rectangle; fn_0FD31 (clear_fullscreen); fn_0B299 (flush_keys_reset_cursor); fn_290BC (reset_park_session_state).
2. ds:[0x9AAB] = fn_0D885(ds:0x3EF8). From the font record at far ds:[0x97F9]: ds:[0x95F7] = word +0x190 and ds:[0x95F5] = byte +0x192 (zero-extended).
3. ds:[0x9964] = fn_0D885(ds:0x3F01); fn_1D0A0 (save_period_snapshot); if ds:[0x3DFC] != 0: fn_18186().
4. ds:[0x3C5C] = 0x12; fn_18228(0, 0); ds:[0x91D9] = fn_01D09(0, 0); fn_01B3C(ds:[0x91D9]).
5. While ds:[0x3C5C] != 0x63: fn_08F75(), then, if the state is at most 0x14, run its routine (table below). Larger states do nothing.
6. fn_10EEB(); retf.

| State | Routine |
|---|---|
| 0 | fn_17B50, fn_1D0A0 |
| 1 | fn_1B793 |
| 2 | fn_1E2C1 (start_period_view) |
| 3 | fn_1F360 (start_view3) |
| 4 | fn_201E8 |
| 5 | fn_208E6 |
| 6 | fn_23373 |
| 7 | fn_24532 |
| 8 | fn_256B5 |
| 9, 12, 13 | nothing |
| 10 | fn_28DF1 |
| 11 | state = 6 |
| 14 | fn_18824 |
| 15 | fn_25FE2 |
| 16 | fn_18B26 |
| 17 | fn_18D26 (start_park_view) |
| 18 | while (fn_0C5D0()) fn_0C5AC(); then fn_0C596, fn_19224 |
| 19 | fn_19509 |
| 20 | fn_07683(ds:0x3F0E) |

### Jump table to switch

The original indexes the 21-word table at cs:0x8AB, the bytes right after the retf: 07F9 0806 080E 0816 081D 0824 082B 0832 0839 089B 0840 0847 089B 089B 084F 0856 085D 0864 0872 0887 088E. Entry k is the label for state k, so 9, 12 and 13 share 0x089B, the back to the loop. The cleaned body is a `switch` over the same cases. Nothing writes the code segment, so the table is constant, and reading it at run time was not observable. With this table, the lifted default (`recomp_dispatch` for an unknown target) cannot happen. `shl bx, 1` is kept with its flags. RECOMP_TICK stays at the same two loop points as in the lift.

The lift also has a duplicate `jmp` at 0x12E that nothing reaches. It is not represented. That is not observable.

The survey lists global 0x1608, but neither the lifted body nor the cleaned one references it. Open question: where the survey found it.

## Callers checked

- recomp_007.c:1134 (fn_0C6A6, push cs + near)
- the dispatch table

The test compares everything.

## Plan

Test first, with every callee stubbed (SP and arguments recorded, AX and DX scrambled). The stubs move the state word: any state 0..0x16, a random word, or 0x63. fn_08F75 quits with probability 1/4, so every case ends. fn_0C5D0 returns zero or nonzero. The real table is placed at cs:0x8AB for the lifted copy. The font pointer, the flag at 0x3DFC and the stack-check outcome are randomised.

## Results

src/recomp/fn_0CDDB_test.c: 3000 cases pass. Full CPU, full memory and the event log match. Six mutations each fail the test: states 15 and 16 swapped, state 11 writing 7, the state-18 tail calls swapped, case 20 moved to 21, state 19 doing nothing, and the bottom edge 0xC8.

## Widescreen

- Full-screen rectangle (0, 0)-(SCREEN_RIGHT 0x13F, SCREEN_BOTTOM 0xC7) passed to fn_10032 at startup. These are named in run_game_state_machine.c, with values unchanged. In step 3 they should become screen width - 1 and screen height - 1.
- No resolution check. The state routines it dispatches carry their own constants. Survey: fn_17B50 (320 to fn_09429), fn_1B793 (320/640 strides, 200), fn_18824/fn_18B26 (centre 160), fn_18D26 (the 0x140 sits in fn_18E2B), fn_1E2C1 (strides, scroll max).
- fn_0CCD7 calls the same setup routines (fn_0B299, fn_0FD31, fn_17B50, fn_18824...). It looks like a twin of this loop and should be checked alongside it.

## Deviations from original

None observable. The jump table became a switch over the same 21 constant entries. The unreachable duplicate jmp is not represented.
