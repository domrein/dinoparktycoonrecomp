# fn_0C5D0 (linear 0x0C5D0)

Returns the park-update hold flag in `AX`. The name `park_update_held` is inferred from behavior. `fn_0C5D0` stays as the shim.

## Why this function

Next-40 order 8 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–7 already have `origin/decomp/fn_*` branches. Depth 0, 5 instructions, nine C call sites, no memory write, no port. Not widescreen. Not balance.

## Image

File offset `0x10DD0` (`0x0C5D0 + 0x4800`). Fifteen bytes, then `fn_0C5DF`. The byte before is `retf` of `fn_0C5AC`:

```
39 26 E4 3D    cmp word ds:[0x3DE4], sp
77 05          ja 0x0C5DB
9A FF 31 00 00 call far 0000:31FF
A1 60 3C       mov ax, word ds:[0x3C60]
CB             retf
39 26 E4 3D    cmp word ds:[0x3DE4], sp    ; fn_0C5DF
```

Lives in `SEG_0B29`. Entry offset is `0x1340` (`0x0C5D0 - (0x0B29 << 4)`). Far return. No `push bp`, no arguments. The stack check is a real far call (`9A`).

## Behavior

1. `cmp word ds:[DG_STACK_LIM], sp` / `ja`. The overflow call runs when the limit is at or below SP. `ja` skips it when the limit is above SP. `mov ax` does not change flags, so the flags at exit are the compare's flags.
2. `AX = word ds:[0x3C60]`. The word itself is not written.
3. `retf`. `SP += 4`. A return IP other than `0` or `0xFFFF` is dispatched. `CS` stays `SEG_0B29`.

`fn_0C596` stores 1 at `ds:[0x3C60]` and increments `ds:[0x3D17]` (`recomp_007.c:261-262`). `fn_0C5AC` decrements that counter when it is not 0, and stores 0 in `ds:[0x3C60]` when the counter hits 0 (`recomp_007.c:275-281`). `reset_park_session_state` clears both words, then calls `fn_0C596` (`reset_park_session_state.c:578-586`). The word is a nested hold flag: 1 while the count is nonzero. `0x3D17` is the nest count. This slice does not give it a `DG_` name; the body does not read it.

`fn_0B73A` (`recomp_006.c:3103`) is the reader that shows the effect. It calls this function, does `or ax, ax`, and jumps over the block that reaches `fn_2DC93` when AX is nonzero. Callers that redraw the screen bracket `fn_0B73A` with `fn_0C596` and `fn_0C5AC` (`recomp_012.c:939` and `:949`, `recomp_013.c:1894` and `:1913`), so the park step is held across that redraw.

## Callers checked

Nine C call sites. The image has seven far calls (`9A 40 13 29 0B`) and one `push cs` / near call, at linear `0x0B909` inside `fn_0B73A` (`E8` target `0x1340`). `fn_0CCD7` and `fn_0CDDB` both name the call at linear `0x0CF12`; that is one image call. Every site follows the call with `or ax, ax` and a `jz` or `jnz`. They consume AX as a zero test. The fidelity test still compares the full CPU, the whole memory image, and the call log.

## Plan

Verbatim lifted copy against itself, with `fn_031FF` stubbed. Then a cleaned body that keeps the compare, the conditional far call, the load of the hold word into AX, and the same `retf`. Intended deviations: none.

## Results

`fn_0C5D0_test` compares the cleaned body with a verbatim lifted copy: full CPU, the whole memory image, and the `fn_031FF` / dispatch log. 140 cases. Directed cases cover a skipped overflow call (limit above SP), a taken call (limit at SP), entry SP 0 and 0xFFFE, DS 0 and 0xFFFF, and one DS==SS overlap where the second push covers `0x3C60` so AX is the pushed `0xFFFF`. 129 more cases are random, with DS and SS kept apart. The load stays after the pushes, matching the image. `make test` ran 86/86.

## Name

`park_update_held`, inferred from behavior. Evidence is the hold word written by `fn_0C596` / `fn_0C5AC` and `fn_0B73A` skipping `fn_2DC93` while AX is nonzero. No symbol supplies the name. Dispatch points at `park_update_held`. Call sites stay on `fn_0C5D0`.

## Deviations from original

None. The `0xFFFF` pushed under the far call is the lifter's stand-in for the return IP. `fn_031FF`'s `retf` pops it unread. Keeping that push matches the lift and is not a deviation.

## Open questions

- What the held redraws are protecting. Callers bracket `fn_0B73A` with `fn_0C596` and `fn_0C5AC`, and a nonzero hold skips `fn_2DC93`. The scenes those redraws cover are not traced here.
- `ds:[0x3D17]` is the nest count for the hold word. It has no `DG_` name until a body that reads it is cleaned.
