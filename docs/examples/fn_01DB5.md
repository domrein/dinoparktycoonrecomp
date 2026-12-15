# fn_01DB5 (linear 0x01DB5)

Stores one ASCII hex digit at `ES:DI` and advances `DI`. The name `store_hex_digit` is inferred from behavior. `fn_01DB5` stays as the shim.

## Why this function

Next-40 order 12 on `origin/main` at 2c4a311 (Merge PR #81, `fn_0C1F6`). Orders 1–11 already have `origin/decomp/fn_*` branches (`0x2D808` is `pick_count`). Depth 0, 6 instructions, writes one byte, no port. Not widescreen. Not balance.

## Image

File offset `0x65B5` (`0x01DB5 + 0x4800`). Eight bytes, then `fn_01DBD` (`push bp`). The bytes before are `xchg al, ah` at the end of `fn_01DAC`:

```
04 90    add al, 0x90
27       daa
14 40    adc al, 0x40
27       daa
AA       stosb
C3       ret
55 8B EC push bp / mov bp, sp    ; fn_01DBD
```

Lives in `SEG_0000`. Entry offset is `0x01DB5`. Near return. No `push bp`, no arguments. `AH` is not written.

`fn_01DAC` (nine bytes at `0x01DAC`) is `aam 0x10` / `xchg al, ah` / `call near` `E8 02 00` (the next instruction plus 2, which is `0x01DB5`) / `xchg al, ah`, then it falls into these eight bytes. The near call converts the high nibble. The fallthrough converts the low nibble.

`fn_01D8D`'s C body still contains these bytes after its `retf` (`recomp_002.c:264-269`), inside the tail that is `fn_01DA5`. That tail does not run. It stays in place.

## Behavior

1. `add al, 0x90` / `daa` / `adc al, 0x40` / `daa`. This is the usual nibble-to-ASCII adjustment: a value `0..0x0F` becomes `'0'..'9'` or `'A'..'F'`. Other values of `AL` take the same path. `AH` stays. `DF` stays. The arithmetic flags are the second `daa`'s flags. `stosb` does not change flags.
2. `stosb`. The byte at `ES:DI` becomes `AL`. `DI` then steps by 1, or by -1 when `DF` is set.
3. `ret`. `SP += 2`. The return word is not read, and `IP` is not written. `CS` stays `SEG_0000`.

## Callers checked

The image near call is the `E8 02 00` inside `fn_01DAC` (`recomp_002.c:290`). The same routine then falls through into this body (`recomp_002.c:292`). `fn_01DAC` has just split `AL` with `aam 0x10` and swapped, so the call stores the high digit and the fallthrough stores the low digit.

`fn_01DA5` (`recomp_002.c:272`) does that for `DH`, then for `DL`. `fn_01DBD` (`recomp_002.c:655`) and `fn_01DED` (`recomp_002.c:1320`) point `ES:DI` at a stack buffer and call `fn_01DA5`, then store `0x3A`. Those callers consume the stored bytes, not `AX`. The fidelity test still compares the full CPU and the whole memory image.

The C call at `recomp_002.c:262` is the `fn_01D8D` tail past `retf`, not a second image call.

## Plan

Verbatim lifted copy against itself. A near frame, every `AL` from 0 through 255, both directions of `DF`, `DI` at 0 and `0xFFFF`, and `AH` left nonzero so a write of `AX` fails the compare. Then a cleaned body that keeps the two `daa` steps, the `stosb`, and `SP += 2`. Intended deviations: none.

## Name

`store_hex_digit`, inferred from behavior. Evidence is `fn_01DAC` splitting a byte with `aam 0x10` and storing both halves through this routine, and `fn_01DA5` doing that for `DX`. No symbol supplies the name. Dispatch is `{0x01DB5, store_hex_digit}`. The prototype sits immediately before `void fn_01DB5`.

## Results

`src/recomp/fn_01DB5_test.c`: 611 cases. Full CPU and the whole memory image match the lifted copy. Every `AL` from 0 through 255, both `DF` directions, `DI` at 0 and `0xFFFF`, `SP` at 0 and `0xFFFE`, and one `ES==SS` overlap where `stosb` covers the near return slot. For `AL` below 16 the stored byte is `'0'..'9'` or `'A'..'F'`, and `AH` stays `0xA5` in the directed cases. The store is `store_hex_digit.c:37`. `make test` ran 86/86.

## Deviations from original

None. The near `ret` adds 2 to `SP` and does not read the return word. The `0xFFFF` the lifter pushes at the call sites is its stand-in for that word. `fn_01D8D`'s C body still contains these eight bytes after its `retf` (`recomp_002.c:264-269`). That tail does not run and stays in place.

## Open questions

- What `fn_01DBD` and `fn_01DED` are formatting. Each points `ES:DI` at a stack buffer, calls `fn_01DA5` (four hex digits of `DX`), then stores `0x3A`.

