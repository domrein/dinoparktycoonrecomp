# fn_0BB0B (linear 0x0BB0B)

Clears the object-record count at `ds:[0x3C54]`, the icon-list count at `ds:[0x3C56]`, and sets the current group index at `ds:[0x95F3]` to `0xFFFF`. The proposed name `clear_object_lists` is inferred from behavior. `fn_0BB0B` stays as the shim.

## Why this function

Next-40 order 21 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–20 already have `origin/decomp/fn_*` branches (`0x07D18` is order 20). Depth 0, 7 instructions, 51 callers in the lift, memory writes, no port. Not widescreen. Not balance.

## Image

File offset `0x1030B` (`0x0BB0B + 0x4800`). Thirty bytes. The bytes before are `xor dx, dx` / `xor ax, ax` / `pop di` / `pop si` / `pop bp` / `retf` (`33 D2 33 C0 5F 5E 5D CB`) of the previous routine. The next bytes are `fn_0BB29` (`55 8B EC`, `push bp` / `mov bp, sp`).

```
39 26 E4 3D       cmp word [0x3DE4], sp
77 05             ja +5
9A FF 31 00 00    call far 0000:31FF
C7 06 54 3C 00 00 mov word [0x3C54], 0
C7 06 56 3C 00 00 mov word [0x3C56], 0
C7 06 F3 95 FF FF mov word [0x95F3], 0xFFFF
CB                retf
```

Lives in `SEG_0B29`. Entry IP is `0x087B` (`0x0BB0B - 0xB290`). Far, no `push bp`, no arguments. `retf` pops IP then CS and does not write CS. Exit SP is entry plus 4.

## Behavior

1. Stack check. `cmp word ds:[0x3DE4], sp` / `ja skip`. The overflow call `fn_031FF` runs when the limit is at or below SP, with a far frame of `(SEG_0B29, 0xFFFF)`.
2. `mov word ds:[0x3C54], 0`. This is the count of 16-byte object records at `ds:0x95FD`. `fn_0B977` stores a record at `index << 4` plus `0x95FD` (the lift writes `bx - 0x6A03`, and `0 - 0x6A03` is `0x95FD`) and then increments this word.
3. `mov word ds:[0x3C56], 0`. This is the count of 10-byte icon records at `ds:0x9139`. `fn_0BBF0` appends one (`count * 10 + 0x9139`) and increments this word. `layout_bottom_icon_bar` draws `0 .. count-1`.
4. `mov word ds:[0x95F3], 0xFFFF`. This is the first object index of the current group. `0xFFFF` means no group has been started. `fn_0BBF0` stores the object count here when the word is `0xFFFF`, and `layout_bottom_icon_bar` reads object `ds:[0x95F3] + i`.
5. Far `retf`.

`mov` does not change flags, so the flags on exit are the stack-check compare's flags when the overflow call is skipped, and whatever `fn_031FF` returns when it runs. The three stores do not touch AX or any other register.

## Callers checked

The image has 36 far calls, `9A 7B 08 29 0B`. There is no near call whose target linear is `0x0BB0B`. The far-pointer dword `7B 08 29 0B` occurs 36 times and every one is preceded by `9A`, so nothing stores this address as data.

The lift has 54 `fn_0BB0B(cpu)` sites in 51 functions. Eighteen of those sites are past a `retf` in the lifter's fallthrough: the call bytes are not in that function's image span, they belong to the next function, which has the live call. `fn_205B0` is one (`recomp_012.c:584` is its `retf`, the dead call is line 593). This slice does not delete those tails.

`run_dialog` (`dialog.c`) calls it through `call10` after flipping the dirty-map byte, then installs driver slots. It does not read AX.

The instruction after each live C call is a store, an `xor`, a move of a constant, a `push`, or a compare. None of them reads AX. None of them reads the flags of this call before another flag-writing instruction. The fidelity test still compares the full CPU, the whole memory image, and the event log, because the address is also a dispatch slot.

`fn_0BACC`'s C body continues past its `retf` into these thirty bytes (`recomp_006.c:3373`). In the image that `retf` is the end of `fn_0BACC`. The tail does not run. This slice leaves it in place.

## Plan

Verbatim lifted copy against itself. Directed cases cover the stack check both ways (limit above SP, equal to SP, and below), the three words starting at nonzero values and at the cleared values, DS `0x2000` / `0` / `0xFFFF`, return IP `0` / `0xFFFF` / a real address, and entry SP `0` / `2` / `0xFFFE`. Then a cleaned body that keeps the stack check, the three stores, and the same `retf`. New defines: `DG_OBJ_COUNT` `0x3C54`, `DG_ICON_COUNT` `0x3C56`, `DG_OBJ_GROUP` `0x95F3`. Intended deviations: none.

## Results

`src/recomp/fn_0BB0B_test.c`: 199 cases (99 directed, 100 random). The directed grid is DS `0x2000` / `0` / `0xFFFF`, three word seeds (`0x1111/0x2222/0x3333`, already cleared, and `0xFFFF/0xFFFF/0`), return IP `0` / `0xFFFF` / `0xBEEF`, and a stack limit above, equal to, and below entry SP `0x8000` (81 cases). Eighteen more use entry SP `0` / `2` / `0xFFFE` with the limit one above SP and equal to SP. Entry AX is `0xABCD` and the entry flags have DF and the arithmetic flags set. Each directed case checks that the three words are `0`, `0`, and `0xFFFF`, AX and the other registers are unchanged, `CS` is `SEG_0B29`, `SP` is entry plus 4, the flags are the compare's, the return word is still on the stack, the overflow path records one `fn_031FF` call, and a real return address records one dispatch. The random cases compare the full CPU, the memory image, and the event log only. The stack check is `clear_object_lists.c:49`, the three stores are lines 50–52, `far_return` is line 53, and the shim is line 56. `make test` is 86/86.

The dead copy inside `fn_0BACC` is `recomp_006.c:3373`. `run_dialog` calls the shim at `dialog.c:670`.

## Deviations from original

None. The `0xFFFF` pushed for `fn_031FF` is the lifter's far-call stand-in. `fn_0BACC`'s C body still contains these thirty bytes after its `retf`, and eighteen other functions still contain a dead call after their own `retf`. Those tails do not run. The image has one copy of the routine, so this slice leaves the tails in place.

## Name

`clear_object_lists`, inferred from behavior. Evidence is the image and the callers: the routine zeros the object-record count and the icon-list count and sets the group index to `0xFFFF` (no group). No symbol supplies the name. Dispatch is `{0x0BB0B, clear_object_lists}`. `DG_OBJ_COUNT` is `0x3C54`, `DG_ICON_COUNT` is `0x3C56`, and `DG_OBJ_GROUP` is `0x95F3`.

## Open questions

The record bytes at `ds:0x95FD` and `ds:0x9139` are left as they were. Only the two counts and the group index change, so a later append overwrites from index 0 and a reader that ignored the count would still see the old bytes. Nothing in the lift reads those bytes without first comparing against the count.
