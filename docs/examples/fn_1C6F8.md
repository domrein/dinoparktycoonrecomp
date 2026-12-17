# fn_1C6F8 (linear 0x1C6F8)

A park-screen handler that does a per-tick update and click handling. It takes (id, event). First it handles a pending marker. When drawing is on, it draws a scrolling 44-pixel strip from the record at far ds:[0x91D1], clipped to the screen. It then acts on clicks (event 3), mostly by setting the next game state. Finally it turns a new state into a pending marker. It returns a result word: 0, or the answer from the last message box. Proposed name `park_tick_and_click` (inferred from behavior). fn_1C6F8 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 110 (ledger order 883), depth 22, 319 instructions. Categories B and C: the strip is clipped against 0x140, and 0xC7 is pushed as an argument.

## Behavior

Far, entry 1B5D:1128, arguments id (bp+6) and event (bp+8). Locals: result (-4), column (-6), far record pointer (-0xA). Three more locals are used only on the id-103 path: count (-4), index (-2) and entry pointer (-0xE). SI and DI are saved.

1. Result = 0.
2. **Pending marker.**
   - If ds:[0x584E] > -1: call fn_0C392(0, AX with AL = 3, ds:[0xB8DF], ds:[0xB8DD], ds:[0xB8DB]). Then call fn_27D79(ds:[0xB8DF] + (13 if ds:[0xB8DB] == 0, else 19), ds:[0xB8DD]).
   - Else, if it is below -1: state ds:[0x3C5C] = -(marker + 100) and marker = -1.
3. **The strip** (when ds:[0xA8B8] != 0):
   - Setup: rec = far ds:[0x91D1]; x = rec+0x89 + 0x17; w = 44; the column local = ds:[0x5850].
   - Left clip: if x < 0, then w += x, column += 44 - w, x = 0.
   - Right clip: if x + w >= 0x140, then w = 0x140 - x (or -1 if x >= 0x140), rounded down to a multiple of 4.
   - Draw, if w > 0:
     - If ds:[0xA27E] != 0: blit_transparent_to_mode_x(src ds:[0xB8E1], ds:[0x5850], 0, x, rec+0x8B + 4, w, 8, page byte ds:[0x4292] ? 0 : 1).
     - Otherwise: blit_transparent_to_bitmap_clipped(src, ds:[0x5850], 0, bitmap ds:[0xA0C3], x, y, w, 8).
   - On odd ticks (ds:[0x258] & 1): ds:[0x5850] += 2. If ds:[0x5850] >= ds:[0xB8D9]: fn_1B677() (push cs + near).
4. **Click** (event 3, id != 0):
   - Ids 100..105: if the word at ds:0x547E + id*10 is 0, show_message_box(fn_195ED(0xDE)) and stop there.
   - Otherwise: ds:[0x5858] = id - 100 and ds:[0x585C] = ds:[0x585A] = 0, then act on the id:

| Id | Action |
|---|---|
| 1 | state 5 |
| 3 | Ask (message 0xCF, first push 1); on answer 2, fn_29A05(1). Ask (message 0x19); on answer 2, reset_park_session_state, byte ds:[0x3E02] = 0, state 0x12. The answer is kept as the result. |
| 11 | Unless ds:[0xBA96] == -1: byte ds:[0xBFBA] \|= 2; while fn_0C5D0() returns nonzero, call fn_0C5AC(); then fn_2DC93(); state 0 |
| 100 | state 4 |
| 101 | state 8 |
| 102 | state 3 |
| 103 | Count the ten 20-byte entries at ds:0x4384 whose +0xA is > -2 (local count). If all ten count, show message 0xC7; otherwise state 2. |
| 104 | state 6 |
| 105 | state 7 |
| 106 | state 10 |
| other | nothing |

5. **Marker:** call fn_0B4CC(). If state != -1 and ds:[0x584E] != -1: ds:[0x584E] = -state - 100, state = -1, and byte rec+0x64B = 0.
6. AX = result; retf.

### Jump table to switch

Ids 103..106 (bx = id - 0x67, unsigned at most 3) go through the table at cs:0x14BB. That is the 8 bytes after the retf: 1342 13B4 13BD 1476, with labels at value - 0x1128. The cleaned body uses a `switch` over the same four entries. Nothing writes the code segment, so this is not observable. The other ids go through a compare chain, which the cleaned body keeps compare for compare. The lifted body continues past the table into fn_1CA93 (draw_objects_to_wide_buffer), which is its own function (playbook section 4, case b). Unreachable duplicate jmps are not represented. The `or ax, ax / jne / jmp` after fn_0B4CC branches to the same place either way, so only its flags are kept.

## Callers checked

No direct calls; it runs through a handler slot and the dispatch table. The test compares everything.

## Plan

Test first, with every callee stubbed. Each stub records SP, its arguments and the state word. AX, DX and flags are scrambled, and the stubs sometimes move the state. show_message_box answers 2 a third of the time. fn_0C5D0 returns zero or nonzero. Every handled id and the range edges are drawn. The strip x is drawn around both screen edges. The marker, flags, table entries, lock words and stack-check outcome are randomised. The real table is placed at cs:0x14BB.

## Results

src/recomp/fn_1C6F8_test.c: 8000 cases pass. Full CPU, full memory and the event log match. Nine mutations each fail the test:

- the clip edge set to 0x13F
- rounding to a multiple of 2
- id 104 writing state 7
- id 100 writing state 9
- the table test at -3
- the column moving 1
- the rec+0x64B clear dropped
- the second question's first push
- the lock range ending at 106

## Widescreen

- **The strip's right clip uses SCREEN_W 0x140** three times: x + w >= 0x140, x >= 0x140, and w = 0x140 - x. These are named in park_tick_and_click.c, with values unchanged. In step 3 they become the screen (viewport) width. The x is in screen coordinates (rec+0x89 + 0x17), so a wider viewport would show more of the strip.
- The left clip at 0 and the round-down to a multiple of 4 (Mode X planes) do not depend on resolution.
- **False positive:** the survey's "bottom edge 199" (recomp_011.c:2820) is message number 0xC7, passed to fn_195ED (named MSG_TABLE_FULL). The same goes for 0xDE, 0xCF and 0x19.
- No resolution check.

## Deviations from original

None observable. The jump table became a switch over the same constant entries, and the unreachable jmps are not represented.
