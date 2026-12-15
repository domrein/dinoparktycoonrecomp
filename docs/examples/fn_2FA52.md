# fn_2FA52 (linear 0x2FA52)

Frees the EMS handle stored at `ds:[0x7467]`. The name `ems_free_handle` is inferred from behavior. `fn_2FA52` is a one-line shim.

## Why this function

Next-40 order 5 on `origin/main` at 6262a40 (Merge PR #83, `fn_12D5F`). Orders 1–4 (`0x09570`, `0x0A207`, `0x0ACEC`, `0x25852`) already have `origin/decomp/fn_*` branches. Depth 0, 4 instructions, an interrupt, no direct callers. Not widescreen. Not balance.

## Image

File offset `0x34252` (`0x2FA52 + 0x4800`). Nine bytes, then `fn_2FA5B`:

```
8B 16 67 74    mov dx, [0x7467]
B4 45          mov ah, 0x45
CD 67          int 0x67
C3             ret
26 8B 16 02 00 mov dx, es:[0x0002]    ; fn_2FA5B
```

Lives in `SEG_2EE1` (`0x2EE1`). Entry offset `0x0C42` (`0x2FA52 - (0x2EE1 << 4)`). Near: no `push bp`, and the `ret` is `SP += 2` with IP left as the caller planted it.

A scan of `SEG_2EE1` found no `E8` whose target is `0x0C42`. The image has no far pointer `42 0C E1 2E`. The lifter has no `fn_2FA52(` call. The dispatch entry is how this tree reaches it.

## Behavior

1. `DX = word ds:[0x7467]`.
2. `AH = 0x45`. `AL` stays as it was.
3. `int 0x67`.
4. Near return. `SP += 2`. `CS` is `SEG_2EE1`, set on entry the way the lift sets it.

`INT 67h` with `AH = 0x45` is LIM EMS deallocate-pages. `DX` is the handle. The host routes that interrupt through `ems_int67` (`ems.c` case `0x45`), which frees the handle in `DX` and writes `AH`. This body returns with whatever the interrupt left in the registers.

`ds:[0x7467]` is the handle from allocate:

- `fn_2FA1A` (`recomp_014.c:6650`) stores `DX` there after `INT 67h` `AH = 0x43`. Allocate returns the handle in `DX` (`ems.c` case `0x43`).
- `fn_2FB1A` (`recomp_014.c:6792`) loads that word into `DX` before `AX = 0x4400` (`AH = 0x44`, map a page). Map takes the handle in `DX` (`ems.c` case `0x44`).

`DG_EMS_HANDLE` at `0x7467` is traced and in `dgroup.h`. The cleaned body uses that name.

## Callers checked

No direct caller. Dispatch entry `{0x2FA52, fn_2FA52}`. Nothing in this tree narrows which registers matter, so the fidelity test compares the full CPU, the whole memory image, and the interrupt log (vector, `AX` with `AH = 0x45` and the entry `AL`, `DX` equal to the handle, `DS`, and `SP` at the interrupt).

## Results

`src/recomp/fn_2FA52_test.c`, 140 cases (12 directed, 128 random) on the shared harness. Directed cases cover handle 0, 1, `0x8000` and `0xFFFF`, `AL` 0 and `0xFF`, `DS` 0 and `0xFFFF`, `SP` wrapping through 0, return IP 0 and `0xFFFF`, and flags with `DF` set. Each case checks the interrupt log (`INT 0x67`, `AH = 0x45` with the entry `AL`, `DX` equal to the handle, entry `DS`/`BX`/`CX`/`SP`) and, on a scratch image, exit `CS = SEG_2EE1`, `SP + 2`, planted `IP`, and an unchanged memory image. `make test`: 85/85. The game links `ems_free_handle.o` and a 15 s `SDL_VIDEODRIVER=dummy` boot loaded the image, font, `vars.dat`, economy (admission 500), EMS (2048 KB, one allocate), and music, with no error, fail, or fatal line.

## Deviations from original

None.

## Name

`ems_free_handle`, inferred from behavior. Evidence: the image is `mov dx, [0x7467]` / `mov ah, 0x45` / `int 0x67` / `ret`. `AH = 0x45` is EMS deallocate-pages, and `DX` is the handle `fn_2FA1A` stored after allocate (`AH = 0x43`) and `fn_2FB1A` passes to map (`AH = 0x44`). No symbol or direct caller supplies the name. Dispatch is `{0x2FA52, ems_free_handle}`. `fn_2FA52` is the shim.

## Open questions

None.
