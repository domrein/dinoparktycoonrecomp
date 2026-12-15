# fn_127EA (linear 0x127EA)

Clears `AX` and returns. The name `return_zero` is inferred from behavior. `fn_127EA` stays as the shim.

## Why this function

Next-40 order 9 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–8 already have `origin/decomp/fn_*` branches (`0x0C5D0` is `park_update_held` on `origin/decomp/fn_0C5D0`). Depth 0, 5 instructions, no C caller, no memory write, no port. Not widescreen. Not balance.

## Image

File offset `0x16FEA` (`0x127EA + 0x4800`). Fifteen bytes, then `fn_127F8` (`push bp`). The bytes before are `pop bp` / `retf` of `fn_127BB`:

```
39 26 E4 3D    cmp word ds:[0x3DE4], sp
77 05          ja 0x127F6
9A FF 31 00 00 call far 0000:31FF
33 C0          xor ax, ax
CB             retf
55 8B EC       push bp / mov bp, sp    ; fn_127F8
```

Lives in `SEG_10AE`. Entry offset is `0x1D0A` (`0x127EA - (0x10AE << 4)`). Far return. No `push bp`, no arguments. The stack check is a real far call (`9A`).

The gen file's own comment calls this a screen enter at `10AE:1D0A` that the lifter first left after `fn_127BB`'s `retf`. The image has one copy of these fifteen bytes. `fn_127BB`'s C body still contains them after its `retf` (`recomp_008.c:4262-4268`). That tail does not run. It stays in place.

## Behavior

1. `cmp word ds:[DG_STACK_LIM], sp` / `ja`. The overflow call runs when the limit is at or below SP. `ja` skips it when the limit is above SP.
2. `xor ax, ax`. `AX` becomes 0. Logic flags: CF and OF clear, ZF set, SF clear, PF from the zero result. AF and DF stay as they were. The compare's flags do not survive this instruction.
3. `retf`. `SP += 4`. A return IP other than `0` or `0xFFFF` is dispatched. `CS` stays `SEG_10AE`.

## Callers checked

No C call site. No far call `9A EA 27 AE 10` in the image, and no near `E8` in `SEG_10AE` whose target is `0x1D0A`. The function is a dispatch entry. The fidelity test compares the full CPU, the whole memory image, and the call log.

## Plan

Verbatim lifted copy against itself, with `fn_031FF` stubbed. Then a cleaned body that keeps the compare, the conditional far call, `xor ax, ax`, and the same `retf`. Intended deviations: none.

## Results

`fn_127EA_test` compares the cleaned body with a verbatim lifted copy: full CPU, the whole memory image, and the `fn_031FF` / dispatch log. 140 cases. Directed cases cover a skipped overflow call, a taken call, entry SP 0 and 0xFFFE, DS 0 and 0xFFFF, and entry AX `0xFFFF` so a skipped `xor` would fail. 130 more cases are random. A second run of the lifted body checks that AX is 0 and that CF, OF, and SF are clear and ZF is set. `make test` ran 86/86.

## Name

`return_zero`, inferred from behavior. The body is a stack check and `xor ax, ax`. No symbol and no caller supplies a more specific name. The screen-enter comment is the lifter's note that this address was split out of `fn_127BB`; it does not say which screen. Dispatch points at `return_zero`. Call sites stay on `fn_127EA`.

## Deviations from original

None. The `0xFFFF` pushed under the far call is the lifter's stand-in for the return IP. `fn_031FF`'s `retf` pops it unread. Keeping that push matches the lift and is not a deviation. The label `L_fn_127BB_00003A` in the lift is the lifter reusing the previous function's name for this function's own skip target. The cleaned body uses the same `ja` test without that label.

## Open questions

- Which screen, if any, enters at `10AE:1D0A`. Nothing in the image calls this address directly. `fn_127BB` stores a far-call result back into its arguments and returns before these bytes.
