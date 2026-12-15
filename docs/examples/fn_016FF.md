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

## Name

`dos_set_switch_char`, inferred from behavior. Evidence is the image (`mov ax, 0x3701` / `mov dl, [bp+6]` / `int 0x21` / `pop bp` / `retf`). The neighbour `fn_016F5` is `AX = 0x3700`, get switch character. No symbol supplies the name.
