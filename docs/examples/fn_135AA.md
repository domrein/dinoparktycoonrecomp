# fn_135AA (linear 0x135AA)

Far routine that keeps the compiler stack check, ignores its one word, and returns. `run_dialog` installs it as the far callback at `ds:[0x97E3]`. The proposed name `empty_window_draw` is inferred from behavior. `fn_135AA` stays as the shim.

## Why this function

Next-40 order 23 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–22 already have `origin/decomp/fn_*` branches (`0x0C1E1` is order 22). Depth 0, 7 instructions, 1 caller, no memory write, no port. Not widescreen. Not balance.

## Image

File offset `0x17DAA` (`0x135AA + 0x4800`). Sixteen bytes. The bytes before are `mov sp, bp` / `pop bp` / `retf` (`8B E5 5D CB`) of the previous routine. The next byte is `push bp` (`55`) of `fn_135BA`.

```
55                push bp
8B EC             mov bp, sp
39 26 E4 3D       cmp word [0x3DE4], sp
77 05             ja +5
9A FF 31 00 00    call far 0000:31FF
5D                pop bp
CB                retf
```

Lives in `SEG_10AE`. Entry IP is `0x2ACA` (`0x135AA - 0x10AE0`). Far, `push bp`, one word argument at `[bp+6]`, which this body never reads. `retf` pops IP then CS and does not write CS. Exit SP is entry plus 4.

The same 16 bytes also begin `fn_0B332`, `fn_26290`, `fn_262A0`, `fn_2744B`, and `fn_2768D`. Each has its own dispatch entry. This slice is only `0x135AA`.

## Behavior

1. `push bp` / `mov bp, sp`. The stack check therefore compares the limit with entry SP minus 2.
2. Stack check. `cmp word ds:[0x3DE4], sp` / `ja skip`. The overflow call `fn_031FF` runs when the limit is at or below that SP, with a far frame of `(SEG_10AE, 0xFFFF)`. `BP` during that call is the value just written (`SP` after the push).
3. `pop bp`. Entry `BP` is back. `pop` does not change flags, so the flags stay the compare's when the overflow call is skipped, and whatever `fn_031FF` returns when it runs.
4. Far `retf`. No register other than `CS` (set to `SEG_10AE` on entry) and `BP` (saved and restored) is written. The argument word is left as the caller pushed it.

## Callers checked

One near call, at linear `0x13690`, inside `fn_13638`. The bytes are `50 0E E8 17 FF 83 C4 02`: `push ax`, `push cs`, `call near` (displacement `0xFF17` lands on IP `0x2ACA`), `add sp, 2`. `AX` there is the flipped window byte `ds:[0x4292]` (`0` becomes `1`, `1` becomes `0`), the same window `refresh_back_window` treats as the hidden one. The `add sp, 2` overwrites the flags. The next instruction is the far call to `fn_0C029`. A scan of linear `0x10000..0x1C000` for an `E8` that reaches IP `0x2ACA` under `SEG_10AE` finds only this call. There is no `9A` far call to this address.

`run_dialog` stores the far pointer as two words, not one dword (`dialog.c`, image linear `0x12A57` and `0x12A5D`):

```
C7 06 E5 97 AE 10    mov word [0x97E5], 0x10AE
C7 06 E3 97 CA 2A    mov word [0x97E3], 0x2ACA
```

The dword `CA 2A AE 10` does not occur. The slot `ds:[0x97E3]` is also called from `fn_0B6CD` (`recomp_006.c:2873`) and twice from `fn_0B73A` (`recomp_006.c:3003` and `:3046`). Each pushes one window word, calls far through the slot, and does `add sp, 2`. That add overwrites the flags before the next compare. Another occupant of the same slot is `fn_1446A` (`SEG_13C5:0x81A`, stored by `fn_17AA6`), which paints a screen. This body is the occupant that returns without painting.

## Plan

Verbatim lifted copy against itself. Directed cases cover the stack check both ways (the compare sees entry SP minus 2), DS `0x2000` / `0` / `0xFFFF`, the unread argument `0` / `1` / `0xFFFF`, return IP `0` / `0xFFFF` / a real address, entry `AX` `0xABCD`, entry `BP` restored, and entry SP `0` / `2` / `0xFFFE`. Then a cleaned body that keeps the push, the `BP` assignment, the stack check, the pop, and the same `retf`. Intended deviations: none.

## Results

`src/recomp/empty_window_draw.c`: `empty_window_draw` at line 45, `push bp` at 49, `BP = SP` at 50, the stack check at 51, `pop bp` at 52, `far_return` at 53, and the `fn_135AA` shim at 56. `src/recomp/fn_135AA_test.c`: 199 cases (99 directed, 100 random). Full CPU, full memory, and the event log match the lifted copy. `make test`: 86/86 tests ran.

## Deviations from original

None.

## Name

`empty_window_draw`, inferred from behavior. `run_dialog` installs this body at `ds:[0x97E3]`, the far slot `fn_0B6CD` and `fn_0B73A` call with one window word. Another occupant, `fn_1446A`, paints a screen. This body returns without painting. `fn_135AA` is a one-line shim. The dispatch key stays `0x135AA`.

## Open questions

- What the other occupants of `ds:[0x97E3]` draw. `fn_1446A` paints; the rest of the stored offsets are not traced here.
- The same 16 image bytes also begin `fn_0B332`, `fn_26290`, `fn_262A0`, `fn_2744B`, and `fn_2768D`. Each stays until its own slice.
- Whether the real `fn_031FF` reads the `BP` this prologue sets. The body sets it either way.
