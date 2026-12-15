# fn_2FCF9 (linear 0x2FCF9)

Frees the XMS extended-memory block whose handle is at `ds:[0x7498]`. The proposed name `xms_free_emb` is inferred from behavior. `fn_2FCF9` stays as the shim.

## Why this function

Next-40 order 5 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–4 (`0x09570`, `0x0ACEC`, `0x25852`, `0x2FA52`) already have `origin/decomp/fn_*` branches. Depth 0, 4 instructions, no port and no interrupt, no direct callers. Not widescreen. Not balance.

## Image

File offset `0x344F9` (`0x2FCF9 + 0x4800`). Eleven bytes, then `fn_2FD04`. The byte before is the `ret` of `fn_2FCAB`:

```
8B 16 98 74    mov dx, [0x7498]
B4 0A          mov ah, 0x0A
FF 1E 9C 74    call far [0x749C]
C3             ret
C7 06 A2 74 00 mov word [0x74A2], 0    ; fn_2FD04
```

Lives in `SEG_2EE1` (`0x2EE1`). Entry offset `0x0EE9` (`0x2FCF9 - (0x2EE1 << 4)`). Near: no `push bp`, and the `ret` is `SP += 2` with IP left as the caller planted it.

A scan of `SEG_2EE1` found no `E8` whose target is `0x2FCF9`. The image has no far pointer `E9 0E E1 2E`. The lifter has no `fn_2FCF9(` call. The dispatch entry is how this tree reaches it.

## Behavior

1. `DX = word ds:[0x7498]`.
2. `AH = 0x0A`. `AL` stays as it was.
3. `call far word ds:[0x749C]`. The dword is a far pointer: offset at `0x749C`, segment at `0x749E`. The lift pushes return `CS = SEG_2EE1` and IP `0xFFFF` (its stand-in for the return address), then `dispatch_far`.
4. Near return. `SP += 2`. `CS` is `SEG_2EE1`, set on entry the way the lift sets it.

`ds:[0x749C]` is the XMS driver entry, and `ds:[0x7498]` is the handle from allocate:

- `fn_2FE4B` (`recomp_015.c:446`) does `INT 2Fh` `AX = 0x4300`. If `AL == 0x80` it does `AX = 0x4310` and stores `BX` at `0x749C` and `ES` at `0x749E` (`recomp_015.c:454`). That is the XMS install check and "get driver address" (`ES:BX`).
- `fn_2FCAB` (`recomp_015.c:271`) calls that entry with `AH = 0x09` and, when `AX != 0`, stores `DX` at `0x7498` (`recomp_015.c:277`). `AH = 0x09` is allocate extended-memory block; success returns the handle in `DX`.
- This function loads that handle into `DX` and calls the same entry with `AH = 0x0A`, free extended-memory block. It does not read the driver's result.

The far call reads the pointer after the two pushes, so a stack slot that lands on `0x749C` is what the call uses. `DX` is loaded before those pushes.

## Callers checked

No direct caller. Dispatch entry `{0x2FCF9, fn_2FCF9}`. Nothing in this tree narrows which registers matter, so the fidelity test compares the full CPU, the whole memory image, and the far-call log (segment, offset, and `SP` after the two pushes).

## Results

`src/recomp/fn_2FCF9_test.c`, 140 cases (12 directed, 128 random) on the shared harness. Directed cases cover handle 0, 1, `0x8000` and `0xFFFF`, a zero far pointer and an all-ones far pointer, `AL` 0 and `0xFF`, `DS` 0 and `0xFFFF`, `SP` wrapping through 0, return IP 0 and `0xFFFF`, flags with `DF` set, and one case where `DS == SS` so a push covers the pointer. Each case checks the far-call log (one `F` event, segment and offset after the pushes, `SP` at entry minus 4) and, on a scratch image, exit `AH = 0x0A` with the entry `AL`, `DX` equal to the handle, `CS = SEG_2EE1`, `SP` at entry minus 2, planted `IP`, unchanged flags, and the two pushed words (`0xFFFF` at entry minus 4, `SEG_2EE1` at entry minus 2). The harness stub records the call and does not pop the frame; the game's `dispatch_far` drops those four bytes on a miss, and a hit's `retf` drops them. `make test`: 86/86. The game links `xms_free_emb.o` and a 15 s `SDL_VIDEODRIVER=dummy` boot loaded the image, font, `vars.dat`, economy (admission 500), EMS (2048 KB, one allocate), and music, with no error, fail, or fatal line.

## Deviations from original

None. The far return IP is the lift's `0xFFFF` stand-in, the same one every indirect far call in this tree pushes. The driver `retf` pops it unread.

## Name

`xms_free_emb`, inferred from behavior. Evidence: the image is `mov dx, [0x7498]` / `mov ah, 0x0A` / `call far [0x749C]` / `ret`. `AH = 0x0A` is XMS free-extended-memory-block, and `DX` is the handle `fn_2FCAB` stored after allocate (`AH = 0x09`) when `AX != 0`. The slot is the entry `fn_2FE4B` stored from `INT 2Fh` `AX = 0x4310`. No symbol or direct caller supplies the name. Dispatch is `{0x2FCF9, xms_free_emb}`. `fn_2FCF9` is the shim.

## Open questions

None.
