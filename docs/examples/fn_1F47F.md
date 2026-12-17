# fn_1F47F (linear 0x1F47F)

Cleaned body of the routine that refreshes a selection panel: buttons 0x74..0x76 follow whether anything is selected, and when something is, it draws the choice's text in the 640-wide buffer, resets buttons 0x67/0x68/0x71..0x73 and draws the pictures of the table rows that match. The name `refresh_selection_panel` is inferred from behavior. `fn_1F47F` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 57 (survey category A: `set_plane_stride(0x280)` / `(0x140)`), depth 5.

## Behavior

Far, entry `1D0A:2D3F`, no frame, no arguments; SI and DI are saved. sel = `ds:[0x5EE1]`, 0xFFFF meaning none. Arguments below are in C order (the lift pushes them right to left).

1. `fn_0BA53(id, -1, -1, sel != -1)` for id 0x76, 0x75, 0x74.
2. If sel is 0xFFFF it returns here.
3. `set_plane_stride(0x280)`; `fn_0EC68(ds:0x6149, sel + 1, 0x11, 0x31)`; `set_plane_stride(0x140)`.
4. `ds:[0x5EDF] = 0xFFFF`; `fn_0BA53(0x68, -1, -1, 0)`; `fn_0BA53(0x67, -1, -1, 0)`.
5. For i = 0..2: if i == sel, `fn_0BA53(0x71 + i, -1, -1, 0)`; else `fn_0BA53(0x71 + i, ds:[0x5E95 + sel*12 + i*4], ds:[0x5E97 + sel*12 + i*4], 1)`.
6. `ds:[0x5EE3] = sel`.
7. For each row i below `ds:[0x5EE5]` whose `ds:[0xBA14 + i*6]` equals sel: `fn_10224(sel + 5, 2, ds:[0xBA10 + i*6], ds:[0xBA12 + i*6], 0)`.
8. `fn_1FB8B()` (push cs / call near, written `far_call`), `fn_0C2EF()`.

Offsets are recomputed with `imul` before every access, as in the lift.

## Callers checked

- Two `push cs / call near` callers in recomp_011.c (lines 9264 and 9907); the test compares the whole state anyway.
- Dispatch entry 0x1F47F.

## Test

`src/recomp/fn_1F47F_test.c`, 3000 cases. All six callees and the stack check are recorded stubs (order, SP and pushed words compared). sel is 0xFFFF in a quarter of the cases and 0..3 otherwise; 0..9 rows whose selections are 0..3. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- `set_plane_stride(0x280)` around the text draw, then `set_plane_stride(0x140)`: the stride is reset to **320**, not to its previous value (same pattern as fn_10176 / fn_1CA93 / fn_23373).
- Text at (0x11, 0x31) and row pictures at table positions ds:0xBA10 / 0xBA12: fixed coordinates.

## Deviations from original

None.

## Name

`refresh_selection_panel`, inferred from behavior (selection word ds:[0x5EE1] drives button states 0x67..0x76 and which row pictures are drawn). What is being selected is not traced.

## Open questions

- What do the 12-byte records at ds:0x5E95 (two words per choice button) hold?
- What are the 6-byte rows at ds:0xBA10 (x, y, selection) with count ds:[0x5EE5]?
