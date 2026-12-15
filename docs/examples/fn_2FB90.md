# fn_2FB90 (linear 0x2FB90)

Closes the DOS file whose handle is the word at `ds:[0x7482]`. The name `close_file_handle` is inferred from behavior. `fn_2FB90` stays as the shim.

## Why this function

Next-40 order 16 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–15 already have `origin/decomp/fn_*` branches (`0x266F3` is `mark_screen_entered`). Depth 0, 6 instructions, a leaf. The ledger counts 0 callers. No data write, one DOS interrupt. Not widescreen. Not balance.

## Image

File offset `0x34390` (`0x2FB90 + 0x4800`). Eleven bytes, then `fn_2FB9B`. The byte before is the `ret` of `fn_2FB80`:

```
53                push bx
8B 1E 82 74       mov bx, word ds:[0x7482]
B4 3E             mov ah, 0x3E
CD 21             int 0x21
5B                pop bx
C3                ret
26 8B 16 02 00    mov dx, word es:[0x2]   ; fn_2FB9B
```

Lives in `SEG_2EE1`. Entry offset is `0x0D80` (`0x2FB90 - (0x2EE1 << 4)`). Near return. No `push bp`, no arguments, no stack check.

## Behavior

1. `push bx`. The saved register is the entry BX. The push is before the handle load, so a push that covers `ds:[0x7482]` is what the next instruction reads.
2. `mov bx, word ds:[0x7482]`. BX becomes that handle.
3. `mov ah, 0x3E`. AH is DOS close-file. AL is left as it was. Flags are unchanged.
4. `int 0x21`. The host already implements AH=0x3E (`runtime16.c`). This function does not read AX or the flags afterwards.
5. `pop bx`. BX is the entry value again. The stack slot keeps the pushed word.
6. `ret`. Near: `SP += 2`. IP is not written, and a return IP other than `0` or `0xFFFF` is not dispatched. `CS` stays `SEG_2EE1`.

## Callers checked

No `9A` far call, no near `E8`, and no jump lands on linear `0x2FB90`. The bytes `80 0D E1 2E` are not in the image, and no `mov word [imm], 0x0D80` stores this entry offset. Nothing in the lifted C calls `fn_2FB90`.

The handle word is written by `fn_2FC9C` (`recomp_015.c:225`): DOS open (`AX = 0x3D02`) of the path at `ds:[0x747E]`, then `mov word ds:[0x7482], ax`. `fn_2E634` (`recomp_014.c:3268`) points `ds:[0x747E]` at `DS:0xCD00` before that open. `fn_2FC6C` (`recomp_015.c:208`) loads the same word into BX for DOS lseek (`AX = 0x4200`). No caller of this close was found, so nothing consumes AX or the flags it leaves behind.

`fn_2FB80` returns at its own `ret`. Its C body does not continue into these bytes.

## Plan

Verbatim lifted copy against itself. The test defines `dos_int21` as the harness `int_handler`, so the compare is the interrupt arguments, not the host close. Directed cases cover handle 0, 1, 5, and `0xFFFF`, a return IP of `0x1234` (no dispatch), SP 0, SP `0xFFFE`, DS 0, DS `0xFFFF`, and a push that covers `0x7482` (the interrupt's BX is the entry BX). Then a cleaned body that keeps the push, the load, `AH = 0x3E`, the interrupt, the pop, and the same near return. Intended deviations: none.

## Name

`close_file_handle`, inferred from behavior. AH `0x3E` is DOS close, BX is the word `fn_2FC9C` stored from a DOS open, and `fn_2FC6C` uses that same word as a file handle. No symbol supplies the name. Dispatch is `{0x2FB90, close_file_handle}`. The prototype sits immediately before `void fn_2FB90`.

## Results

`src/recomp/fn_2FB90_test.c`: 138 cases. Full CPU, full memory, and the event log match the lifted copy. Directed cases cover handles 0, 1, 5, and `0xFFFF`, return IP `0x1234` (no dispatch), SP 0, SP `0xFFFE`, DS 0, DS `0xFFFF`, and a push covering `DG_FILE_HANDLE` (the interrupt's BX is the entry BX). The load is `close_file_handle.c:34`. The shim is `close_file_handle.c:41`. `make test` ran 86/86.

## Deviations from original

None. `mov ah, 0x3E` leaves AL and the flags alone, and the near `ret` does not write IP. Both copies do that. The harness stubs `int 0x21`, so the compare is the close arguments (AH `0x3E`, BX the handle) rather than the host's `fclose`.

## Open questions

- Nothing in the image calls `2EE1:0D80`. `fn_2FC9C` opens the file and `fn_2FC6C` seeks it. Which path is supposed to close that handle?
