# fn_2FC9C (linear 0x2FC9C)

Near routine that opens the file named by the far pointer at `ds:[0x747E]` with DOS access 2 (read/write) and stores `AX` at `ds:[0x7482]`. The proposed name `open_path_read_write` is inferred from that DOS call. `fn_2FC9C` stays as the shim.

## Why this function

Next-40 order 27 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–26 already have `origin/decomp/fn_*` branches (`0x2768D` is order 26). Depth 0, 7 instructions, 0 callers, writes memory, uses `int 21h`. Not widescreen. Not balance.

## Image

File offset `0x3449C` (`0x2FC9C + 0x4800`). Fifteen bytes, and the C body in `src/recomp/gen/recomp_015.c` ends at the `ret`. The bytes before are `int 21h` / `pop dx` / `pop cx` / `ret` (`CD 21 5A 59 C3`), the end of `fn_2FC6C`. The next bytes are `add byte [bp+0x57], dl` (`00 56 57`), which is `fn_2FCAB`.

```
1E                push ds
C5 16 7E 74       lds dx, [0x747E]
B8 02 3D          mov ax, 0x3D02
CD 21             int 21h
1F                pop ds
A3 82 74          mov [0x7482], ax
C3                ret
```

Lives in `SEG_2EE1`. Entry IP is `0x0E8C` (`0x2FC9C - 0x2EE10`). Near, no `push bp`, no stack argument. `ret` adds 2 to `SP` and does not write `IP`. Exit `SP` is entry plus 2.

## Behavior

1. `push ds`. The saved segment sits at entry `SP` minus 2.
2. `lds dx, dword ds:[0x747E]`. `DX` is the offset and `DS` is the segment of the path. The far pointer is read with the `DS` from entry.
3. `mov ax, 0x3D02`. DOS open, access mode 2 (read/write). `mov` does not change flags.
4. `int 21h`. The handler sees the path at the `DS:DX` just loaded, and `AX` `0x3D02`.
5. `pop ds`. Entry `DS` is back. `pop` does not change flags, so the flags stay the interrupt's.
6. `mov word ds:[0x7482], ax`. The returned `AX` is stored with the restored `DS`. `mov` does not change flags.
7. Near `ret`.

`fn_2E634` writes that far pointer as `DS:0xCD00` (`recomp_014.c`). The same offset is the string `fn_05EE3` (`far_strlen_or_zero`) measures. `fn_2FB90` loads `ds:[0x7482]` into `BX` and calls DOS close (`AH=0x3E`). `fn_2FC6C` loads the same word into `BX` and calls DOS lseek (`AX=0x4200`).

## Callers checked

No direct caller.

- A scan of every `E8` in the `SEG_2EE1` window (linear `0x2EE10` through `0x3EE0F`) finds none whose displacement lands on IP `0x0E8C`.
- Little-endian `0x0E8C` (`8C 0E`) occurs once, at linear `0x37676`. The instruction there is `80 0D 8C 0E 00`, `or byte [0x0E8C], 0`. That is a data operand, not a stored IP.
- The far-pointer dword `8C 0E E1 2E` does not occur, and there is no `9A` far call of `SEG_2EE1:0x0E8C`.
- The lift has no `fn_2FC9C(` call. The dispatch table is the only reference.

The fidelity test compares the full CPU, the whole memory image, and the event log.

## Plan

Verbatim lifted copy against itself, with `dos_int21` stubbed as the harness interrupt recorder. Directed cases cover the path far pointer (offset `0` / `0xCD00` / `0xFFFF`, segment different from `DS`, equal to `DS`, and `0xFFFF`), `DS` `0x2000` / `0` / `0x3020`, return IP `0` / `0xFFFF` / a real address, and entry `SP` `0` / `2` / `0xFFFE`. The cleaned body keeps the push, the `lds`, the open, the pop, the store, and the same `ret`. Intended deviations: none.

The host's `AH=0x3D` handler in `runtime16.c` opens with `"rb"` and does not read `AL`. This slice still passes `AX=0x3D02`. That host choice is not a change to this body.
