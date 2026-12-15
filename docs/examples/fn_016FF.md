# fn_016FF (linear 0x016FF)

Sets the DOS switch character from the byte at `ss:[bp+6]`. The proposed name `dos_set_switch_char` is inferred from behavior. `fn_016FF` stays as the shim.

## Why this function

Next-40 order 18 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–17 already have `origin/decomp/fn_*` branches. Depth 0, 7 instructions, no caller, an interrupt, no memory write. Not widescreen. Not balance.

## Image

File offset `0x5EFF` (`0x016FF + 0x4800`). Thirteen bytes. The byte before is the `retf` of `fn_016F5` (`B8 00 37 CD 21 8A C2 B4 00 CB`). The next bytes are `fn_0170C` (`55 8B EC B4 35`).

```
55          push bp
8B EC       mov bp, sp
B8 01 37    mov ax, 0x3701
8A 56 06    mov dl, byte [bp+6]
CD 21       int 0x21
5D          pop bp
CB          retf
```

Lives in `SEG_0000`. Entry offset is the linear address, `0x016FF`. Far, with `push bp`. `retf` pops IP then CS and does not write `CS`. Exit `SP` is entry + 4. `[bp+6]` is the first argument; only the low byte is loaded into `DL`. `DH` is left as it was.

## Behavior

1. `push bp`. `BP = SP`.
2. `AX = 0x3701`.
3. `DL = byte ss:[bp+6]`. The load is after the push, so it reads the argument the caller pushed.
4. `int 0x21`. DOS function `AH = 0x37`, `AL = 0x01` is set-switch-character. `DL` is the new character.
5. `pop bp` restores the entry `BP`.
6. `retf`. A return IP other than `0` or `0xFFFF` is dispatched. `CS` stays `SEG_0000`.

`fn_016D2`'s C body continues past its own `retf` into the ten bytes of `fn_016F5` and stops at that `retf`. It does not contain `fn_016FF`. `fn_016F5` returns at its `retf` and does not fall into these bytes. Both stay as they are.

## Callers checked

No caller. The image has no far call `9A FF 16 00 00`, no near call in segment 0 whose target is `0x016FF`, no `mov word [imm], 0x16FF`, and no stored dword `FF 16 00 00`. The only `FF 16` byte pair in the executable is the tail of an unrelated near-call displacement. The C sources mention `fn_016FF` only as its definition and its dispatch slot.

With no caller to consume a subset of the result, the fidelity test compares the full CPU, the whole memory image, and the interrupt and dispatch log.

## Plan

Verbatim lifted copy against itself, then a cleaned body that keeps the `push bp`, `AX = 0x3701`, the byte load into `DL`, the `int 0x21`, the `pop bp`, and the same `retf`. Intended deviations: none.

## Results

`src/recomp/fn_016FF_test.c`: 138 cases (42 directed, 96 random). The directed cases are six argument words (`'/'`, `'\\'`, `0`, `0xFF`, `'A'`, and `0xAB2F`) at return IP `0`, `0xFFFF` and `0x1234`, plus entry SP `0` / `2` / `4` / `0xFFFE` on SS `0` and SS `0xFFFF` at those same return IPs. `DH` is planted at `0x5A` and `DL` at `0xEE`, so the high byte of `0xAB2F` is not what the interrupt sees. Flags are set, including DF. Each case checks the interrupt log (`int 0x21` with `AX = 0x3701` at `SP = entry - 2`, and `DX` equal to the entry `DH` with the argument's low byte in `DL`) and, when the return IP is real, one dispatch of that CS:IP at `SP = entry + 4`. A separate run of the lifted body checks `BP` restored, `CS = SEG_0000`, `SP = entry + 4`, IP planted, SI/DI/ES/SS/DS unchanged, only CF free to change, and the return words and the saved `BP` left on the stack. The byte load is `dos_set_switch_char.c:37`, `far_return` is line 40, and the shim is line 43. `make test` is 86/86.

## Deviations from original

None. The `0xFFFF` return IP is the lifter's stand-in; `retf` pops it unread. `fn_016D2`'s C body still contains the ten bytes of `fn_016F5` after its own `retf` and stops there. `fn_016F5` returns at its `retf`. Neither continues into these thirteen bytes, and the image has one copy, so this slice leaves both in place.

The host INT 21 handler (`runtime16.c`) has no case for `AH = 0x37`. An unhandled call clears CF and leaves DX as it was, so a boot does not install a switch character. That is a host gap, not a change in this body. The fidelity test stubs the interrupt and compares the arguments.

## Name

`dos_set_switch_char`, inferred from behavior. Evidence is the image (`mov ax, 0x3701` / `mov dl, [bp+6]` / `int 0x21` / `pop bp` / `retf`). The neighbour `fn_016F5` is `AX = 0x3700`, get switch character. No symbol supplies the name. Dispatch is `{0x016FF, dos_set_switch_char}`.

## Open questions

Nothing in the image calls `0000:016FF`. Which path was supposed to set the switch character is open.
