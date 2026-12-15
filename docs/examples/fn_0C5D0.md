# fn_0C5D0 (linear 0x0C5D0)

Returns the park-update hold flag in `AX`. The proposed name `park_update_held` is inferred from behavior. `fn_0C5D0` stays as the shim.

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

`fn_0C596` stores 1 and increments `ds:[0x3D17]`. `fn_0C5AC` decrements that counter when it is not 0, and stores 0 in `ds:[0x3C60]` when the counter hits 0. `reset_park_session_state` clears both words, then calls `fn_0C596`. The word is a nested hold flag: 1 while the count is nonzero.

`fn_0B73A` (`recomp_006.c:3103`) is the reader that shows the effect. It calls this function, does `or ax, ax`, and jumps over the block that reaches `fn_2DC93` when AX is nonzero. Callers that redraw the screen bracket `fn_0B73A` with `fn_0C596` and `fn_0C5AC` (`recomp_012.c:939` and `:949`, `recomp_013.c:1894` and `:1913`), so the park step is held across that redraw.

## Callers checked

Nine C call sites. The image has seven far calls (`9A 40 13 29 0B`) and one `push cs` / near call, at linear `0x0B909` inside `fn_0B73A` (`E8` target `0x1340`). `fn_0CCD7` and `fn_0CDDB` both name the call at linear `0x0CF12`; that is one image call. Every site follows the call with `or ax, ax` and a `jz` or `jnz`. They consume AX as a zero test. The fidelity test still compares the full CPU, the whole memory image, and the call log.

## Plan

Verbatim lifted copy against itself, with `fn_031FF` stubbed. Then a cleaned body that keeps the compare, the conditional far call, the load of the hold word into AX, and the same `retf`. Intended deviations: none.

## Name

`park_update_held`, inferred from behavior. Evidence is the hold word written by `fn_0C596` / `fn_0C5AC` and `fn_0B73A` skipping `fn_2DC93` while AX is nonzero. No symbol supplies the name.
