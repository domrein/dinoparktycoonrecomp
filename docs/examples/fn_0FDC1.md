# Decomp: fn_0FDC1 (linear 0x0FDC1), named `clip_screen_rect`

Widescreen rank 4. No direct callers. Three indirect calls, through
driver slots `ds:[0xA29E]`, `ds:[0xA2A2]`, and `ds:[0xA2B2]`. The cleaned
body is `src/recomp/clip_screen_rect.c`. `fn_0FDC1` stays as a one-line
shim. The dispatch entry for 0x0FDC1 points at `clip_screen_rect`.

The reject bounds 199 and 319 and the trim bounds 200 and 320 are
unchanged. This is not a widescreen behavior change.

## Why this function

It is the general rectangle clip before a blit. A rectangle that starts
past the right or bottom edge is dropped. One that runs past 320 or 200
is trimmed, and then one driver slot is called. The 199-versus-200 and
319-versus-320 pairs are the off-by-ones the widescreen guide warns
about. They stay paired as they are.

## (a) Original assembly

`DINOPARK.EXE` is local only. File offset of linear 0x0FDC1 is 0x145C1.
The function is 306 bytes and ends at `retf`. The next image function is
`fn_0FEF3`.

```
FDC1:  55              push   bp
FDC2:  8B EC           mov    bp, sp
FDC4:  83 EC 02        sub    sp, 2
FDC7:  56              push   si
FDC8:  57              push   di
FDC9:  8B 76 08        mov    si, [bp+0x8]
FDCC:  8B 7E 0C        mov    di, [bp+0xC]
FDCF:  39 26 E4 3D     cmp    word [0x3DE4], sp
FDD3:  77 05           ja     +5
FDD5:  9A FF 31 00 00  call   far 0000:31FF
FDDA:  81 7E 0A C7 00  cmp    word [bp+0xA], 0xC7
```

The image also holds `cmp si, 0x13F`, the `0xC8` and `0x140` trims,
`idiv bx` three times, and `call far` through `ds:[0xA29E]`,
`ds:[0xA2A2]`, and `ds:[0xA2B2]`. No immediate far pointer to this
function appears in the image, and the lift has no direct call. The
Ghidra export path is not on this machine. The lifted body, checked
against these bytes, is the spec.

## Arguments

Far call. `x` is `bp+8`, `y` is `bp+0xA`, width is `bp+0xC`, height is
`bp+0xE`, and a byte is `bp+6`. `retf` adds 4 to SP. There is no direct
caller to watch, so the test compares the whole CPU, the memory, and the
words pushed at each slot.

## Behavior

The stack check stays a call. `fn_031FF` runs unless `ds:[0x3DE4]` is
unsigned-above SP.

Signed compares, in order. Any failure returns without a blit:

- `y` signed-above 199 (`0xC7`)
- `y + height` signed-below 0
- `x` signed-above 319 (`0x13F`)
- `x + width` signed-below 0

Then, still signed:

- if `y + height` is above 200, height becomes `200 - y` and is written
  back to the caller's stack slot
- if `x + width` is above 320, width becomes `320 - x`

`ds:[0xA27E]` nonzero is the mode path. The byte at `bp-1` is
`ds:[0x4292]` when the argument byte is 0. Otherwise it is 1 when that
byte is 0 and 0 when it is not (`neg` / `sbb ax, ax` / `inc`). If
`ds:[0x3C4A]` is 1, 4, or 2, the matching `idiv` of `x` by 8, 4, or 2
adds the remainder to the width. Those divisors are immediates, so the
lift's divide-by-zero branch is unreachable. The slot call is
`ds:[0xA29E]`, nine words, `add sp, 0x12`.

Mode 0 and a zero argument byte calls `ds:[0xA2A2]` with nine words,
including the far pointer at `ds:0xA0C3`. Mode 0 and a nonzero byte
calls `ds:[0xA2B2]` with ten words, including both buffer pointers
`ds:0xA0C3` and `ds:0xA0BF`.

## Test

`src/recomp/fn_0FDC1_test.c`, in `make test`. 8094 cases: the edge
coordinates 0, 319, 320, 199, 200, and negative, both modes, both
argument bytes, the three divisors, 400 random rectangles, and both
sides of the stack check. A verbatim lifted copy runs beside the cleaned
body. Hand-checked cases cover an unclipped blit, a width trim to
`320 - x`, a height trim to `200 - y`, a 320 by 200 rectangle that is
not trimmed, an `x` of -1 that is kept, and the two rejects at x = 320
and y = 200.

## Deviations from original

None.

## Name

`clip_screen_rect` is inferred from the 199/319 reject, the 200/320
trim, and the blit-slot call. There is no symbol. `fn_0FDC1` stays the
shim.
