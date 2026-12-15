# fn_10F4A (linear 0x10F4A)

Returns the line height of the font `fn_10F17` selected. The name `font_line_height` is inferred from behavior. `fn_10F4A` stays as the shim.

## Why this function

Next-40 order 14 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–13 already have `origin/decomp/fn_*` branches (`0x0C596` is `hold_park_update`). Depth 0, 6 instructions. The ledger counts 28 C callers; the image has 39 far calls. No memory write, no port. Not widescreen. Not balance.

## Image

File offset `0x1574A` (`0x10F4A + 0x4800`). Twenty bytes, then `fn_10F5E`. The bytes before are `mov sp, bp` / `pop bp` / `retf` of `fn_10F17`:

```
39 26 E4 3D       cmp word ds:[0x3DE4], sp
77 05             ja 0x10F55
9A FF 31 00 00    call far 0000:31FF
C4 1E DA A2       les bx, ds:[0xA2DA]
26 8B 47 10       mov ax, es:[bx+0x10]
CB                retf
39 26 E4 3D       cmp word ds:[0x3DE4], sp    ; fn_10F5E
```

Lives in `SEG_10AE`. Entry offset is `0x046A` (`0x10F4A - (0x10AE << 4)`). Far return. No `push bp`, no arguments. The stack check is a real far call (`9A`).

## Behavior

1. `cmp word ds:[DG_STACK_LIM], sp` / `ja`. The overflow call runs when the limit is at or below SP. `ja` skips it when the limit is above SP.
2. `les bx, ds:[0xA2DA]`. That far pointer is the font record `fn_10F17` stored: `ds:(index * 0x92 + 0xA2EE)`, segment at `0xA2DC`. The load is after the stack-check pushes, so a push that covers the pointer is what `les` reads.
3. `mov ax, es:[bx+0x10]`. The word at offset `0x10` of that record. `les` and `mov` do not change flags, so exit flags are the compare's (unless `fn_031FF` changed them). The add of `0x10` is a 16-bit wrap.
4. `retf`. `SP += 4`. A return IP other than `0` or `0xFFFF` is dispatched. `CS` stays `SEG_10AE`. `ES` and `BX` are the font pointer.

`fn_10FFA` reads a byte at `es:[bx + char + 0x12]` of the same pointer, the per-character width table that starts just after this word.

## Callers checked

Thirty-nine image far calls `9A 6A 04 AE 10`, at linears `0xD214`, `0x17EC6`, `0x1850A`, `0x18510`, `0x1853E`, `0x1E5EE`, `0x1E77A`, `0x1E7F1`, `0x1F068`, `0x1F222`, `0x1FBB1`, `0x203DE`, `0x20C10`, `0x210B3`, `0x210CD`, `0x218CF`, `0x21EFB`, `0x22353`, `0x22405`, `0x2246D`, `0x224D1`, `0x2265F`, `0x226D3`, `0x2273C`, `0x2278A`, `0x227BD`, `0x238D0`, `0x24E8B`, `0x258FD`, `0x259B3`, `0x259DC`, `0x26CDA`, `0x26D03`, `0x26D80`, `0x26D9F`, `0x27DB5`, `0x27E1C`, `0x29D08`, and `0x29E49`. No near `E8` lands on linear `0x10F4A`.

`wrap_text_lines` (`wrap_text_lines.c:460`) adds 1 to `AX` and multiplies by the line count; that product is the total height. `show_message_box` (`show_message_box.c:486`) stores `AX` as the line height and advances each line by that height plus 2. Callers consume `AX`. The fidelity test still compares the full CPU and the whole memory image.

`fn_10F17`'s C body continues past its `retf` and inlines these bytes (`recomp_008.c:1705`) and then `fn_10F5E`. The image `retf` is the byte immediately before this function, so that tail does not run. Left in place.

## Plan

Verbatim lifted copy against itself, with `fn_031FF` stubbed. Directed cases cover the skip (`limit > SP`), the overflow call (`limit <= SP`), SP 0, SP `0xFFFE`, DS 0, DS `0xFFFF`, both halves of the font pointer covered by the stack-check pushes, and the height word itself sitting on a push. Then a cleaned body that keeps the compare, the conditional far call, the `les`, the word load at `+0x10`, and the same `retf`. Intended deviations: none.

## Name

`font_line_height`, inferred from behavior. Evidence is `wrap_text_lines` and `show_message_box` using `AX` as a line height, `fn_10F17` storing the font record pointer at `ds:[DG_TEXT_FONT]`, and `fn_10FFA` reading glyph widths at offset `0x12` of that record. No symbol supplies the name. Dispatch is `{0x10F4A, font_line_height}`. The prototype sits immediately before `void fn_10F4A`.

## Results

`src/recomp/fn_10F4A_test.c`: 140 cases. Full CPU, full memory, and the event log match the lifted copy. Directed cases cover the skip (`limit > SP`), the overflow call (`limit <= SP`), SP 0, SP `0xFFFE`, DS 0, DS `0xFFFF`, both halves of `DG_TEXT_FONT` covered by the stack-check pushes (`BX` is `0xFFFF` and `ES` is `SEG_10AE`), and the height word sitting on either push (`AX` is `0xFFFF` or `SEG_10AE`). The load is `font_line_height.c:48`. The shim is `font_line_height.c:52`. `make test` ran 86/86.

## Deviations from original

None. The `0xFFFF` pushed before `fn_031FF` is the lifter's stand-in for the far call. Both copies push it, and `retf` pops it unread.

## Open questions

- The font-record stride `0x92` and the height word at `+0x10` come from `fn_10F17` and from how `wrap_text_lines` and `show_message_box` use `AX`. No symbol names the record.
