# fn_1ECE4 (linear 0x1ECE4)

Cleaned body of the control handler for a panel of six selectable records (ds:0x5D49, 0x36 bytes each): selecting one scrolls the view to the right half (DG_SCROLL = 0x140), closing it scrolls back to 0. The name `handle_object_panel_control` is inferred from behavior. `fn_1ECE4` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 109 (survey category B: DG_SCROLL compared with and set to 0x140, and reset to 0), depth 22.

## Behavior

Far, entry `1D0A:1C44`. Arguments: `[bp+6]` control id, `[bp+8]` event. Returns 0. sel = `ds:[0x5C2C]`, rec(n) = record at `ds:0x5D49 + n * 0x36`.

The lift's two `jmp word cs:[bx+table]` jumps become `control_target()` plus a `switch`. The table words are still read from memory, and an unknown entry still goes to `recomp_dispatch` and returns, as in the lift. In the game image the tables are cs:0x1F1D (ids 1..14: 1C91 1CB2 1F00 1D61 1F00 x8 1E76 1E76) and cs:0x1F13 (ids 0x6A..0x6E: 1DD2 x5).

Event 3:
1. **id 1:** if DG_SCROLL == 0x140, `fn_1EC32(0)`. Then sel = -1, `ds:[0x3C5C] = 5`.
2. **id 2:** if DG_SCROLL == 0x140, `fn_1EC32(0)` and close (below). Otherwise `fn_04FB8(ds:0x6F88, ds:0xB9F6, 12)`, `ds:[0x5C3C/0x5C3A] = ds:[0xBAD6/0xBAD4]`, `ds:[0x3C5C] = 1`, and the 32-bit total at `ds:[0x5A3A]` becomes the sum, for i below `ds:[0x5E63]`, of `fn_0163F` (32-bit multiply) of rec(i)+0 and the word at `ds:-0x460A + 2i`.
3. **id 4:** if DG_SCROLL == 0x140, `fn_1EC32(0)`, close, `fn_04FB8(ds:0xB9F6, ds:0x6F88, 12)`, `fn_1E74D()`. Otherwise `ds:[0x3C5C] = 1` if `fn_1D600()` returns nonzero.
4. **ids 13 / 14:** the word at `ds:-0x460A + 2*sel` goes up by 1 (while below 0x63) / down by 1 (while not 0); `fn_1E74D()`.
5. **ids 0x69..0x6E:** the old selection gets +6 = 1, +0xA = 0 (or `fn_1EC32(1)` if none); sel = id - 0x69; if sel != 5 and byte `ds:[0x3DFE]` is set, `fn_1E556(sel)` and +6 = 3, else +0xA = 0 and +6 = 2; then +0xA = 0, `fn_1E74D()`, and `ds:[0x3C58] = DG_SCROLL = 0x140`.

Close: `ds:[0x3C58] = DG_SCROLL = 0`, rec(sel)+6 = 1, +0xA = 0, sel = -1.

Event 1, id 0x70: `p = fn_0BACC(0x70)`, `fn_1F1E2(p[0], p[1])`, `fn_1005A(3)`, then `fn_07793()` while `ds:[0x9AAF]` is nonzero.

Always at the end: `fn_1E74D()` if byte `ds:[0x6FC8]` is set; AX = 0.

## Callers checked

- No direct `fn_1ECE4(cpu)` call in the lift; it is reached through the dispatch table (a control handler). The test compares the whole state.

## Test

`src/recomp/fn_1ECE4_test.c`, 4000 cases. All callees and the stack check are recorded stubs; fn_07793 also clears ds:[0x9AAF]. In 4 of 5 cases the jump tables hold the game's entries and the id / event / DG_SCROLL / sel / counts take their interesting values, so every branch runs; the fifth keeps random tables (the unknown-entry dispatch). Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change); named in the code with `screen:` comments:
- **0x140** (scroll max = WORLD_W 640 - SCREEN_W 320): compared with DG_SCROLL for ids 1, 2 and 4, and written to DG_SCROLL and ds:[0x3C58] when a record is selected (ids 0x69..0x6E). The panel shows the selection by scrolling to the right half of the world.
- DG_SCROLL = 0 (and its mirror ds:[0x3C58]) when the selection closes.

## Deviations from original

None.

## Name

`handle_object_panel_control`, inferred from behavior (six selectable records, a count stepper, a help text on id 0x70, and the view scrolled to the right half while one is selected). Which panel it is has not been traced.

## Open questions

- What are the records at ds:0x5D49 (+6 state 1/2/3, +0xA) and the counts at ds:-0x460A?
- What does fn_0163F multiply into the total at ds:[0x5A3A] (price times count)?
