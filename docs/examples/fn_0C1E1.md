# fn_0C1E1 (linear 0x0C1E1)

Sets both saved window-scroll words to `0xFFFF`: `ds:[0x3D15]` (window 1) and `ds:[0x3D13]` (window 0). `AX` is left at `0xFFFF`. The proposed name `invalidate_window_scroll` is inferred from behavior. `fn_0C1E1` stays as the shim.

## Why this function

Next-40 order 22 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–21 already have `origin/decomp/fn_*` branches (`0x0BB0B` is order 21). Depth 0, 7 instructions, 8 callers, memory writes, no port. Not widescreen. Not balance.

## Image

File offset `0x109E1` (`0x0C1E1 + 0x4800`). Twenty-one bytes. The byte before is the `retf` (`CB`) of `fn_0C15D`. The next byte is `push bp` (`55`) of the following routine.

```
39 26 E4 3D       cmp word [0x3DE4], sp
77 05             ja +5
9A FF 31 00 00    call far 0000:31FF
B8 FF FF          mov ax, 0xFFFF
A3 15 3D          mov word [0x3D15], ax
A3 13 3D          mov word [0x3D13], ax
CB                retf
```

Lives in `SEG_0B29`. Entry IP is `0x0F51` (`0x0C1E1 - 0xB290`). Far, no `push bp`, no arguments. `retf` pops IP then CS and does not write CS. Exit SP is entry plus 4.

The sequence `B8 FF FF A3 15 3D A3 13 3D CB` occurs once in the image, at linear `0x0C1EC`.

## Behavior

1. Stack check. `cmp word ds:[0x3DE4], sp` / `ja skip`. The overflow call `fn_031FF` runs when the limit is at or below SP, with a far frame of `(SEG_0B29, 0xFFFF)`.
2. `mov ax, 0xFFFF`. `mov` does not change flags, so the flags stay the compare's when the overflow call is skipped, and whatever `fn_031FF` returns when it runs.
3. Store `AX` at `ds:[0x3D15]`, then at `ds:[0x3D13]`. These are the two words of the saved-scroll array `refresh_back_window` reads at `ds:[0x3D13 + 2w]`: the scroll each back window was last drawn at. A value other than `DG_SCROLL` makes that window redraw. `0xFFFF` is outside the scroll range `0..0x140`, so both windows are stale.
4. Far `retf`. `AX` is still `0xFFFF`.

## Callers checked

The image has 8 far calls, `9A 51 0F 29 0B`, at linear `0x176C1`, `0x1E403`, `0x2196F`, `0x224FF`, `0x2466B`, `0x253E3`, `0x255E3`, and `0x28CD2`. There is no near call to this address. The far-pointer dword `51 0F 29 0B` occurs 8 times and every one is preceded by `9A`.

The lift mentions the call 9 times. `fn_1DFF3` and `fn_1E2C1` both contain the call at linear `0x1E403` (offset `0x415` of `fn_1DFF3` and offset `0x147` of `fn_1E2C1` are the same bytes). The other live callers are `fn_17257`, `fn_20E95`, `fn_2220C`, `fn_24646`, `fn_25216` (twice), and `fn_28C00`.

`fn_17257` and one `fn_25216` site overwrite `AX` on the next instruction (`0x140` and `0xC8`). `fn_24646` calls `fn_24626`, whose first real instruction is `mov ax, 1`. The shared site falls into `mov ax, 0x6038`. `fn_25216`'s other site jumps to a compare of `ds:[0x685E]`. `fn_20E95` pops DI, SI, and BP and `retf`s, so `AX` stays `0xFFFF` and the flags stay the compare's for that caller's caller. The fidelity test compares the full CPU, the whole memory image, and the event log.

`fn_0C029`'s C body continues past its `retf` (`recomp_006.c:4095`) into these bytes (`recomp_006.c:4096`). The label `0x1C3` is only the `ja` inside that tail. Nothing in the main body jumps there, and the image has one copy. This slice leaves the tail in place.

## Plan

Verbatim lifted copy against itself. Directed cases cover the stack check both ways, the two words starting at nonzero values and at `0xFFFF`, DS `0x2000` / `0` / `0xFFFF`, return IP `0` / `0xFFFF` / a real address, entry `AX` `0xABCD`, and entry SP `0` / `2` / `0xFFFE`. Then a cleaned body that keeps the stack check, `AX = 0xFFFF`, both stores in image order, and the same `retf`. `DG_WINDOW_SCROLL` (`0x3D13`, the word pair `refresh_back_window` already uses) moves to `dgroup.h`. Intended deviations: none.

## Results

`src/recomp/invalidate_window_scroll.c`: `invalidate_window_scroll` at line 45, the stack check at 49, `AX = 0xFFFF` at 50, the window-1 store (`DG_WINDOW_SCROLL + 2`, `0x3D15`) at 51, the window-0 store (`0x3D13`) at 52, `far_return` at 53, and the `fn_0C1E1` shim at 56. `src/recomp/fn_0C1E1_test.c`: 199 cases (99 directed, 100 random). Full CPU, full memory, and the event log match the lifted copy. `make test`: 86/86 tests ran.

## Deviations from original

None.

## Name

`invalidate_window_scroll`, inferred from behavior. Both saved scrolls become `0xFFFF`, which is outside the scroll range `0..0x140`, so `refresh_back_window` redraws both windows. `fn_0C1E1` is a one-line shim. The dispatch key stays `0x0C1E1`.

## Open questions

- `fn_20E95` returns with `AX` still `0xFFFF` and the stack-check flags still set. Whether that caller's caller reads `AX`, or only the two words matter, is not traced. The body keeps `AX` either way.
- The dead copy of these bytes inside `fn_0C029` after its `retf` (`recomp_006.c:4096`) stays. Nothing in that function jumps there.
