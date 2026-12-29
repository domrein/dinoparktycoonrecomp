# Cleanup log

One entry per merged slice, in merge order: the oldest entry is first
and the newest is last (the playbook's resume protocol reads the last
entry). How to work:
`docs/DECOMP_PLAYBOOK.md`. What is next: `docs/LEDGER.md`.

## 2026-12-14 — longmath host re-check

| | |
|---|---|
| Functions | `fn_0163F` `0x0163F`, `fn_01AE8` `0x01AE8`, `fn_0172F` `0x0172F`, `fn_01736` `0x01736`, `fn_0173E` `0x0173E` |
| File | `src/recomp/longmath.c` |
| Status | `cleaned-verified` (still address-named) |
| Test | `longmath_fidelity_test`, 66000 cases, in `make test` |
| Docs | `docs/examples/longmath.md` |

Proved against the lifted multiply (removed in `e370d81`) and the common
divide body at `0x1749` (still in `recomp_001.c` after `fn_0171B`'s
`retf`): callers' DX:AX and SP match, and SI, DI, BP stay. 187 direct
callers. The addresses are not literals anywhere except the dispatch
table.

Deviations, each in the docs page: multiply CX and flags; divide BX and
flags; a zero divisor returns 0; the signed quotient `0x80000000 / -1`
returns 0.

### Open questions

- The unsigned remainder at `0x1743` (selector 3) still has no caller.
- Ten `host-recheck` rows remain: `fn_00419`, `fn_005E0`, `fn_02A04`,
  `fn_02A35`, `fn_02FA6`, `fn_05BE8` in `dino_impl.c`; `fn_09626` in
  `vline.c`; `checkbox`, `run_dialog`, `set_control` in `dialog.c`.
## 2026-12-14 — fn_09626 host re-check

| | |
|---|---|
| Function | `fn_09626` `0x09626`, Mode X vertical line |
| File | `src/recomp/vline.c` |
| Status | `cleaned-verified` (still address-named) |
| Test | `fn_09626_test`, 220 cases, in `make test` |
| Docs | `docs/examples/fn_09626.md` |

Proved against the lifted body removed in `af0da27`: pixels, the port
sequence, `cs:[0xA]`, and SP match when the top is positive and the span
is not empty. The only caller is `fn_0F7E9` through `ds:[0xA254]`. It
keeps SI, DI, BP, and DS, then adds 10 to SP.

Deviations, each in the docs page: a negative top is clipped; a
zero-length span draws nothing; the Y argument slots are not reordered;
AX, BX, CX, DX, and the flags are left alone. No behavior change. The
clip has been the host behavior since `af0da27`.

### Open questions

- Fourteen `host-recheck` rows remain. Five are the longmath entries
  (`fn_0163F`, `fn_01AE8`, `fn_0172F`, `fn_01736`, `fn_0173E`), re-checked
  on `decomp/longmath`. Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`,
  `fn_02A04`, `fn_02A35`, `fn_02FA6`, `fn_05BE8`). Three are in `dialog.c`
  (`checkbox`, `run_dialog`, `set_control`).
## 2026-12-14 — set_control host re-check

| | |
|---|---|
| Function | `set_control` `0x13712` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `set_control_test`, 90 cases, in `make test` |
| Docs | `docs/examples/set_control.md` |

Proved against the lifted body from `b14e380^`: the handler pointer, its
five argument words, AX:DX, and SP match. Thirteen callers, eight in
`fn_0CFCC` and five in `fn_2954F`. Each adds 6 to SP and does not read
the flags.

Deviation: auxiliary carry. The bytes after the `retf` are the next
routine (`fn_13780` is the next split); they never run.
## 2026-12-14 — checkbox host re-check

| | |
|---|---|
| Function | `checkbox` `0x115FC` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `checkbox_test`, 82 cases, in `make test` |
| Docs | `docs/examples/checkbox.md` |

Proved against the lifted body from `84ae21e^`: the control record, the
hit rectangle, the glyph id, AX:DX, and SP match. Callers are
`set_control`, `fn_135BA`, and `run_dialog`'s paint loop. Each adds
0xA to SP. `set_control` and `fn_135BA` keep AX:DX, which is 0.

Deviations: the high byte of two arguments whose callees load a byte,
ES, and auxiliary carry. No caller reads those.
## 2026-12-14 — run_dialog host re-check

| | |
|---|---|
| Function | `run_dialog` `0x129CD` |
| File | `src/recomp/dialog.c` |
| Status | `named` (the dispatch entry already uses that name) |
| Test | `run_dialog_test`, 57 cases, in `make test` |
| Docs | `docs/examples/run_dialog.md` |

Proved against the lifted body from `8e6e77b^`: the dialog record, the
installed far pointers, AX, DX, and SP match. Callers are `fn_0D1FE`,
`fn_130A0`, `fn_13336`, and `fn_29A05`. Each adds 4 to SP and reads AX.
`fn_13638` is one call; the test stub writes `ds:DG_RESULT` and both
sides return that word in AX.

Deviations: the high byte of the title argument whose callee loads a
byte, ES on the paths that skip the control loop, and auxiliary carry.
No caller reads those.
## 2026-12-14 — fn_05BE8 host re-check

| | |
|---|---|
| Function | `fn_05BE8` `0x05BE8` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_05BE8_test`, 18 cases, in `make test` |
| Docs | `docs/examples/fn_05BE8.md` |

Proved against the 34 image bytes: the host writes the formatted
destination and returns its length in AX, and SP comes back at entry+4.
Fifty-two callers add the argument bytes to SP and read that buffer.
The image stores a NUL and near-calls `fn_01DBD`, which the test stubs.

Deviations: formatting is done in this function instead of calling
`fn_01DBD`, and ES is left as the caller had it. No caller reads ES.
## 2026-12-14 — fn_02FA6 host re-check

| | |
|---|---|
| Function | `fn_02FA6` `0x02FA6` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_02FA6_test`, 3 cases, in `make test` |
| Docs | `docs/examples/fn_02FA6.md` |

Proved against the image bytes at linear `0x2FA6` and the lifted tail in
`recomp_002.c`. The image builds argc/argv, restores DS/SI/DI, and jumps
to the return address it popped. The host drops the near frame and leaves
argc/argv at 0. The `_INIT_` walker pops ES next. main walks argv from
index 1, so argc 0 and argc 1 both skip that loop.

Deviations: no argv build, SP stays at entry+2, no jump to the saved IP,
DF, ES, `cs:[0x2FA4]`, and AX. The host body was not changed.

### Open questions

- Fourteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`,
  `fn_02A04`, `fn_02A35`, `fn_02FA6`, `fn_05BE8`). Two dialog entries
  remain: `checkbox` and `run_dialog`.
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  Six are in `dino_impl.c` (`fn_00419`, `fn_005E0`, `fn_02A04`,
  `fn_02A35`, `fn_02FA6`, `fn_05BE8`). One dialog entry remains:
  `run_dialog`.
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. Six are in
  `dino_impl.c` (`fn_00419`, `fn_005E0`, `fn_02A04`, `fn_02A35`,
  `fn_02FA6`, `fn_05BE8`) and were never lifted.
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. Five are still in `dino_impl.c`
  (`fn_00419`, `fn_005E0`, `fn_02A04`, `fn_02A35`, `fn_02FA6`). `fn_02A04`
  and `fn_02A35` build an `int` instruction on the stack.
## 2026-12-14 — fn_00419 and fn_005E0 host re-check

| | |
|---|---|
| Function | `fn_00419` `0x00419`, `fn_005E0` `0x005E0` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_00419_test`, 10 cases, in `make test` |
| Docs | `docs/examples/fn_00419.md` |

Proved against the 176 image bytes. Both loaders share one control flow.
`fn_0881A` adds 4 to SP and branches on AX. On the path where the image
returns 1, the host does too. The host also returns 1 where the image
returns 0, and it does not load the COM driver.

Deviations: no load (`fn_00903`, the driver entry, `fn_08671`); AX is 1
on the image's failure paths; DX is 0; DF is left alone; the cs slots
stay at their image initial values, so the unloaders skip.
## 2026-12-14 — fn_02A04 and fn_02A35 host re-check

| | |
|---|---|
| Functions | `fn_02A04` `0x02A04`, `fn_02A35` `0x02A35` |
| File | `src/recomp/dino_impl.c` |
| Status | `cleaned-verified` |
| Test | `fn_02A04_test`, 5 cases, in `make test` |
| Docs | `docs/examples/fn_02A04.md` |

Proved against the image. `int86x` writes `push bp / int nn / pop bp / retf`
on the stack and far-calls it. The test executes that stub. The output
register block matches the host, which calls `int_handler` directly.
On carry the image calls `fn_0190B` and the host does not. Callers read
the output block after `add sp`.

Deviations: no stack stub, no carry errno, ES restored, SI, DI, BP, and
flags. The host body was not changed. No caller passes int 25h or 26h.

### Open questions

- Thirteen `host-recheck` rows remain on this branch. Five longmath
  entries are re-checked on `decomp/longmath`. `fn_09626` is re-checked
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. `fn_05BE8` is re-checked on
  `decomp/fn_05BE8`. Three are still in `dino_impl.c` (`fn_02FA6`,
  `fn_02A04`, `fn_02A35`). `fn_02A04` and `fn_02A35` build an `int`
  instruction on the stack.
  on `decomp/fn_09626`. `set_control` is re-checked on `decomp/fn_13712`.
  `checkbox` is re-checked on `decomp/fn_115FC`. `run_dialog` is
  re-checked on `decomp/fn_129CD`. `fn_05BE8` is re-checked on
  `decomp/fn_05BE8`. `fn_00419` and `fn_005E0` are re-checked on
  `decomp/fn_00419`. Two are still in `dino_impl.c` (`fn_02A04`,
  `fn_02A35`). Those two build an `int` instruction on the stack.
  `decomp/fn_05BE8`. `fn_00419` and `fn_005E0` are re-checked on
  `decomp/fn_00419`. `fn_02FA6` is re-checked on `decomp/fn_02FA6`.
  Once those land, the host re-check list is done. Next are the lifted
  leaves, widescreen-relevant first.
## 2026-12-14 — fn_0B099 set_plane_stride

| | |
|---|---|
| Functions | `fn_0B099` `0x0B099`, named `set_plane_stride` |
| File | `src/recomp/set_plane_stride.c` |
| Status | `named` |
| Test | `fn_0B099_test`, 6160 cases, in `make test` |
| Docs | `docs/examples/fn_0B099.md` |

Leaf. Stores the width argument at cs:[0x2C], shifted right by 2 when
ds:[0xA27E] is nonzero. 56 call sites, all `add sp, 2` next. Seven of
them write AL and push AX, so AX stays the stride. The formula is
unchanged.
## 2026-12-14 — fn_09429 set_virtual_width

| | |
|---|---|
| Functions | `fn_09429` `0x09429`, named `set_virtual_width` |
| File | `src/recomp/set_virtual_width.c` |
| Status | `named` |
| Test | `fn_09429_test`, 5360 cases, in `make test` |
| Docs | `docs/examples/fn_09429.md` |

Leaf. Always stores width >> 2 at cs:[0x2C] and programs CRTC register
0x13 with the low byte of width >> 3. Height 0, which is what all four
callers pass, skips the line-compare and attribute-controller block.
Then it fills five words at cs:[0x2E]: four window segments and 0xA000.
The stride, CRTC offset, and window-table formula are unchanged.
## 2026-12-14 — fn_0765B set_cursor_rect

| | |
|---|---|
| Functions | `fn_0765B` `0x0765B`, named `set_cursor_rect` |
| File | `src/recomp/set_cursor_rect.c` |
| Status | `named` |
| Test | `fn_0765B_test`, 5888 cases, in `make test` |
| Docs | `docs/examples/fn_0765B.md` |

Leaf apart from the stack check. Stores four argument words as the cursor
rectangle at ds:0x7BC6, ds:0x7BC8, ds:0x7BCA, and ds:0x7BCC. The stack
check (`cmp ds:[0x3DE4], sp` / `ja` / far call `fn_031FF`) is unchanged.
The 320, 200, and 0x145 values stay at the five call sites.
## 2026-12-14 — fn_0FDC1 clip_screen_rect

| | |
|---|---|
| Functions | `fn_0FDC1` `0x0FDC1`, named `clip_screen_rect` |
| File | `src/recomp/clip_screen_rect.c` |
| Status | `named` |
| Test | `fn_0FDC1_test`, 8094 cases, in `make test` |
| Docs | `docs/examples/fn_0FDC1.md` |

No direct callers. Rejects y signed-above 199 or x signed-above 319, and
trims height to 200-y and width to 320-x. Then calls ds:[0xA29E],
ds:[0xA2A2], or ds:[0xA2B2]. The 199/319 and 200/320 pairs are unchanged.
The stack check is unchanged.
## 2026-12-14 — fn_0A34C linear_getpixel

| | |
|---|---|
| Functions | `fn_0A34C` `0x0A34C`, named `linear_getpixel` |
| File | `src/recomp/linear_getpixel.c` |
| Status | `named` |
| Test | `fn_0A34C_test`, 2504 cases, in `make test` |
| Docs | `docs/examples/fn_0A34C.md` |

No direct caller. Returns the byte at A000:(y * 0x140 + x), zero-extended
in AX. Only the low 16 bits of the multiply are added to x. The stride
is the immediate 0x140, not cs:[0x2C], and that formula was not changed.
The image loads DS and ES with 0x3020 and replaces both before any read;
those two moves are omitted. Exit state matches the lift.
## 2026-12-14 — fn_06A12 restore_cursor

| | |
|---|---|
| Functions | `fn_06A12` `0x06A12`, named `restore_cursor` |
| File | `src/recomp/restore_cursor.c` |
| Status | `named` |
| Test | `fn_06A12_test`, 2320 cases, in `make test` |
| Docs | `docs/examples/fn_06A12.md` |

Clears ds:0xAF when a cursor background is waiting and blits the
rectangle fn_06939 saved at ds:0xA9, ds:0xAB, and ds:0xAD. The height
byte ds:0x7BC3 is clipped with `cmp ax, 0xC8` / `jle`; a signed sum
above 200 becomes `0xC8 - y`. That bound was not changed. Mode nonzero
calls ds:[0xA2C2] with width+3. Mode 0 calls ds:[0xA248].
## 2026-12-14 — fn_09078 set_mode_x

| | |
|---|---|
| Functions | `fn_09078` `0x09078`, named `set_mode_x` |
| File | `src/recomp/set_mode_x.c` |
| Status | `named` |
| Test | `fn_09078_test`, 1020 cases, in `make test` |
| Docs | `docs/examples/fn_09078.md` |

Sets BIOS mode 13h, then masks the sequencer, graphics controller, and CRTC
in the image's order, then clears 64K at A000:0. The port masks were not
changed. `mov dx, 0x3C4` / `mov ah, 0x0F` / `mov al, 2` stay dead: `mov ax,
0xA000` overwrites them, and they were not turned into a map-mask write.
The image has one copy. The lifter pasted it after `fn_08FB5`'s `retf`;
that unreachable tail is deleted. `fn_090C9`'s paste of `fn_090E4` is a
different function and was left alone.
## 2026-12-14 — fn_0A4C0 linear_vline

| | |
|---|---|
| Functions | `fn_0A4C0` `0x0A4C0`, named `linear_vline` |
| File | `src/recomp/linear_vline.c` |
| Status | `named` |
| Test | `fn_0A4C0_test`, 1761 cases, in `make test` |
| Docs | `docs/examples/fn_0A4C0.md` |

Draws a vertical stosb run. The length is the unsigned distance between the
two Y words, plus one; a wrapped length of 0 makes `loop` run 65536 times.
Segment 0 starts at the lower Y and steps 0x140 (stosb plus 0x13F), with ES
from the first word of cs:[0x2E]. A nonzero segment is a bitmap: the width
word is at the far pointer, the anchor Y is bp+0xC even when that is the
higher Y, and a nonzero high word of Y * width adds 0x1000 to ES once.
Those steps were not widened. The image's mov ax,0x3020 / mov ds / mov es
are omitted; nothing reads DS after them and both paths overwrite ES.
## 2026-12-14 — fn_0C434 mark_dirty_tiles

| | |
|---|---|
| Functions | `fn_0C434` `0x0C434`, named `mark_dirty_tiles` |
| File | `src/recomp/mark_dirty_tiles.c` |
| Status | `named` |
| Test | `fn_0C434_test`, 1498 cases, in `make test` |
| Docs | `docs/examples/fn_0C434.md` |

Marks dirty tiles for a rectangle. The end column and end row are an
arithmetic shift by 4 of (edge + size + 15), taken before that edge is
clamped. A signed edge <= 0 is written back as 0. The rectangle is
rejected when the clamped x is signed >= 0x280 or the clamped y is signed
>= 0xC8. Columns stop at 40 and rows at 13. ds:[0x4292] selects which of
the two 0x208-byte maps at ds:0x91DB and ds:0x93E3 receives the 1s.
0x280, 0xC8, 0x28, and 0xD were not widened.
## 2026-12-14 — fn_27075 sync_park_scroll

| | |
|---|---|
| Functions | `fn_27075` `0x27075`, named `sync_park_scroll` |
| File | `src/recomp/sync_park_scroll.c` |
| Status | `named` |
| Test | `fn_27075_test`, 555 cases, in `make test` |
| Docs | `docs/examples/fn_27075.md` |

When ds:[0xBB3E] is 0xFFFF, DG_SCROLL and the mirror at ds:0x3C58 become
0x140. Any other selector leaves DG_SCROLL alone, and the mirror is loaded
from it either way. ds:[0xA8B8] is set to 1 and AX is cleared. 0x140 was
not widened. The image has one copy of these 42 bytes. The lift had pasted
them again after fn_26E05's real retf; that paste is dropped. fn_26C68
still has a similar unreachable paste, and this slice does not rewrite it.
## 2026-12-14 — fn_18952 place_title_logo

| | |
|---|---|
| Functions | `fn_18952` `0x18952`, named `place_title_logo` |
| File | `src/recomp/place_title_logo.c` |
| Status | `named` |
| Test | `fn_18952_test`, 179 cases, in `make test` |
| Docs | `docs/examples/fn_18952.md` |

Logo x at ds:[0xBA4C] is 0xA0 minus half the font width word. Logo y at
ds:[0xBA4E] is the constant 0xBE, not 0x64 - h/2. ds:[0xBB1A] becomes 0,
ds:[0xBB42] becomes 0x1E, and the slide word ds:[0x5850] becomes 0xE.
0xA0, 0xBE, 0x1E, and 0xE were not changed. The image has one copy of
these 56 bytes. The lift had pasted them again after fn_18824's real
retf; that paste is dropped. fn_18C2B is the same shape with different
constants, and this slice does not rewrite it.
## 2026-12-14 — fn_18C2B place_title_logo_slide

| | |
|---|---|
| Functions | `fn_18C2B` `0x18C2B`, named `place_title_logo_slide` |
| File | `src/recomp/place_title_logo_slide.c` |
| Status | `named` |
| Test | `fn_18C2B_test`, 179 cases, in `make test` |
| Docs | `docs/examples/fn_18C2B.md` |

Logo x at ds:[0xBA4C] is 0xA0 minus half the font width word. Logo y at
ds:[0xBA4E] is the constant 0x34, not 0x64 - h/2. The slide word
ds:[0x5850] is then set to 0x2. ds:[0xBB1A] becomes 0 and ds:[0xBB42]
becomes 0x1E. 0xA0, 0x34, 0x2, and 0x1E were not changed. The image has
one copy of these 56 bytes. The lift had pasted them again after
fn_18B26's real retf; that paste is dropped. fn_18952 and fn_18E2B are
the same shape with different constants, and this slice does not rewrite
them.
## 2026-12-14 — fn_18E2B place_centered_text

| | |
|---|---|
| Functions | `fn_18E2B` `0x18E2B`, named `place_centered_text` |
| File | `src/recomp/place_centered_text.c` |
| Status | `named` |
| Test | `fn_18E2B_test`, 195 cases, in `make test` |
| Docs | `docs/examples/fn_18E2B.md` |

Centered text x at ds:[0xBE54] is (0x140 - font width) >> 1. That value is
also copied to the slide word ds:[0x5850]. ds:[0xBB42] becomes 0x168,
ds:[0xBA92] becomes 0, ds:[0xBE52] becomes 0x32, ds:[0xBE58] becomes
0xFFFF, and ds:[0xBE4E] becomes 0. 0x140 was not widened. fn_19224 stores
the entry as the far pointer 17E5:0FDB at ds:[0x97F1]:ds:[0x97EF]. The
image has one copy of these 62 bytes. The lift had pasted them again after
fn_18D26's real retf; that paste is dropped. fn_18E69 and fn_19224 are
not rewritten.
## 2026-12-14 — fn_0A1C5 clear_vga_rows

| | |
|---|---|
| Functions | `fn_0A1C5` `0x0A1C5`, named `clear_vga_rows` |
| File | `src/recomp/clear_vga_rows.c` |
| Status | `named` |
| Test | `fn_0A1C5_test`, 347 cases, in `make test` |
| Docs | `docs/examples/fn_0A1C5.md` |

Clears an inclusive row span in segment 0xA000. The word count is the low
16 bits of cs:[0x2C] times the span, shifted right by one. The start offset
is the low 16 bits of the stride times the signed-lower row. 0xA000 and the
stride were not changed. The image's jl lands on a nop before the xchg;
the nop changes nothing, so the cleaned body swaps directly. The image has
one copy of these 66 bytes.
## 2026-12-14 — fn_092F8 copy_vga_rows

| | |
|---|---|
| Functions | `fn_092F8` `0x092F8`, named `copy_vga_rows` |
| File | `src/recomp/copy_vga_rows.c` |
| Status | `named` |
| Test | `fn_092F8_test`, 1107 cases, in `make test` |
| Docs | `docs/examples/fn_092F8.md` |

Copies bytes-per-row spans out of segment 0xA000. The source starts at the
low 16 bits of cs:[0x2C] times the row, plus x, and advances by that stride
each row. The destination is packed. 0xA000 and the stride were not
changed. A row count of 0 does not terminate: dec bx wraps and jne is
taken. The image has one copy of these 66 bytes.
## 2026-12-14 — fn_0933A copy_rows_to_vga

| | |
|---|---|
| Functions | `fn_0933A` `0x0933A`, named `copy_rows_to_vga` |
| File | `src/recomp/copy_rows_to_vga.c` |
| Status | `named` |
| Test | `fn_0933A_test`, 1107 cases, in `make test` |
| Docs | `docs/examples/fn_0933A.md` |

Copies bytes-per-row spans into segment 0xA000. The destination starts at
the low 16 bits of cs:[0x2C] times the row, plus x, and advances by that
stride each row. The source far pointer is packed. 0xA000 and the stride
were not changed. A row count of 0 does not terminate: dec bx wraps and
jne is taken. The image has one copy of these 66 bytes.
## 2026-12-14 — fn_0A172 mode_x_getpixel

| | |
|---|---|
| Functions | `fn_0A172` `0x0A172`, named `mode_x_getpixel` |
| File | `src/recomp/mode_x_getpixel.c` |
| Status | `named` |
| Test | `fn_0A172_test`, 2540 cases, in `make test` |
| Docs | `docs/examples/fn_0A172.md` |

Reads one Mode X pixel. The offset is the low 16 bits of (x >> 2) plus
y times cs:[0x2C]. The window segment is cs:[(index << 1) + 0x2E]. The
read-map select is x & 3. Graphics-controller index 5 is read from port
0x3CF and written back with mask 0xF4. 0x3CE, the mask, the shift, and
the stride were not changed. fn_0F033 stores 091D:0FA2 at ds:[0xA28A].
The image has one copy of these 83 bytes.
## 2026-12-15 — fn_096C6 clear_mode_x_rows

| | |
|---|---|
| Functions | `fn_096C6` `0x096C6`, named `clear_mode_x_rows` |
| File | `src/recomp/clear_mode_x_rows.c` |
| Status | `named` |
| Test | `fn_096C6_test`, 740 cases, in `make test` |
| Docs | `docs/examples/fn_096C6.md` |

Clears an inclusive row span in the window segment. The byte count is the
low 16 bits of cs:[0x2C] times the span. The start offset is the low 16
bits of the stride times the signed-lower row. Graphics-controller index 5
is read from port 0x3CF and written back with mask 0xFC. The map mask is
0x0F02 and the bit mask is 0xFF08. Those words and the stride were not
changed. The image's jl lands on a nop before the xchg; the nop changes
nothing, so the cleaned body swaps directly. fn_0F033 stores 091D:04F6 at
ds:[0xA296]. The image has one copy of these 99 bytes.
## 2026-12-15 — fn_0FD31 clear_fullscreen

| | |
|---|---|
| Functions | `fn_0FD31` `0x0FD31`, named `clear_fullscreen` |
| File | `src/recomp/clear_fullscreen.c` |
| Status | `named` |
| Test | `fn_0FD31_test`, 245 cases, in `make test` |
| Docs | `docs/examples/fn_0FD31.md` |

Clears rows 0 through 0xC7 through slot ds:[0xA296]. When ds:[0xA27E] is
nonzero it stores 0 at ds:[0x4292] and calls that slot for windows 0, 1,
and 2. When the mode word is zero it calls the slot once for window 0,
then calls slot ds:[0xA292] with the far pointer at ds:[0xA0C3]/ds:[0xA0C5]
and the words 0 and 0xC7, and again with ds:[0xA0BF]/ds:[0xA0C1] when those
two words are not both zero. 0xC7 was not widened. The image has one copy
of these 144 bytes. fn_0CCD7 and fn_0CDDB are the direct callers. What
ds:[0xA292] does is still unnamed.

Deviations: none.

### Open questions

- The host re-check slices are still unmerged, each on its own branch:
  `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows.
- Next lifted leaf on the widescreen list is `fn_09429` (rank 2). It
  writes the same stride and programs the CRTC, so it is a separate
  slice. A widescreen behavior change still stops for Paul.
## 2026-12-15 — fn_0920E copy_window_to_vga

| | |
|---|---|
| Functions | `fn_0920E` `0x0920E`, named `copy_window_to_vga` |
| File | `src/recomp/copy_window_to_vga.c` |
| Status | `named` |
| Test | `fn_0920E_test`, 1737 cases, in `make test` |
| Docs | `docs/examples/fn_0920E.md` |

Copies a window rectangle into segment 0xA000. The source segment is
cs:[(window index << 1) + 0x2E]. The source offset is the low 16 bits of
y * cs:[0x2C] plus x >> 2. Each row copies the width, plus 4 when the low
two bits are set, then shifted right by 2. Destination rows at 0xA000 are
packed. Sequencer port 0x3C4 is written with 0x0F02. The graphics
controller byte is masked with 0xFC and then ORed with 1. 0xA000, the
stride, 0x0F02, and that mask were not changed. The image has one copy of
these 117 bytes. The byte before them is 0x00, so the unreachable paste
inside fn_0912E stays. Cursor restore calls slot ds:[0xA2C6].
## 2026-12-15 — fn_09283 copy_vga_to_window

| | |
|---|---|
| Functions | `fn_09283` `0x09283`, named `copy_vga_to_window` |
| File | `src/recomp/copy_vga_to_window.c` |
| Status | `named` |
| Test | `fn_09283_test`, 1737 cases, in `make test` |
| Docs | `docs/examples/fn_09283.md` |

Copies packed bytes from segment 0xA000 into a window. The destination
segment is cs:[(window index << 1) + 0x2E]. The destination offset is the
low 16 bits of y * cs:[0x2C] plus x >> 2. Each row copies the width, plus
4 when the low two bits are set, then shifted right by 2. Source rows at
0xA000 are packed. Sequencer port 0x3C4 is written with 0x0F02. The
graphics controller byte is masked with 0xFC and then ORed with 1.
0xA000, the stride, 0x0F02, and that mask were not changed. The image has
one copy of these 117 bytes, immediately after fn_0920E's retf. Cursor
save calls slot ds:[0xA2C2].
## 2026-12-15 — fn_0A2D2 linear_blit

| | |
|---|---|
| Functions | `fn_0A2D2` `0x0A2D2`, named `linear_blit` |
| File | `src/recomp/linear_blit.c` |
| Status | `named` |
| Test | `fn_0A2D2_test`, 780 cases, in `make test` |
| Docs | `docs/examples/fn_0A2D2.md` |

Copies bitmap rows into segment 0xA000. The word at the source far
pointer is the stride. The copy starts 4 bytes past that pointer, plus
the x byte offset, plus the source row times the stride. A carry out of
that 16-bit add is dropped, then the pointer is normalized to a paragraph.
The destination offset is y shifted left six times, plus y with its bytes
swapped, plus x. When y is below 256 that is y * 0x140. Each row copies
the width shifted right by 1 as words, so an odd width drops its last
byte. The next destination row advances by 0x140 minus the width. 0x140
and 0xA000 were not changed. The image has one copy of these 122 bytes.
No direct caller and no far call of 091D:1102 were found.
## 2026-12-15 — fn_0995A copy_mode_x_rect

| | |
|---|---|
| Functions | `fn_0995A` `0x0995A`, named `copy_mode_x_rect` |
| File | `src/recomp/copy_mode_x_rect.c` |
| Status | `named` |
| Test | `fn_0995A_test`, 806 cases, in `make test` |
| Docs | `docs/examples/fn_0995A.md` |

Copies a rectangle between two Mode X window segments. Both segments
come from cs:[(window << 1) + 0x2E]. Each offset is the low 16 bits of
y * cs:[0x2C] plus x shifted right twice. The stride is copied to
cs:[0x2A], width >> 2 to cs:[0x1C], and the row count to cs:[0x1E].
Before the copy, port 0x3C4 is written with 0x0F02 and graphics
controller index 5 is read, masked with 0xFC, and ORed with 1. Bit 0
of the mode word selects one packed rep movsb of row_count * stride.
Clear, which is what fn_0FDC1 pushes, copies width >> 2 bytes per row
and then skips the stride gap. A row count of 0 on that path does not
terminate. DF is honored. The stride was not rewritten. The image has
one copy of these 182 bytes. fn_0F033 and fn_0F0C5 install 091D:078A
at ds:[0xA29E] when ds:[0x3C4A] is 4. fn_0FDC1 is the slot caller. It
drops the nine argument words and does not read a register.
## 2026-12-15 — fn_09A10 copy_wide_to_mode_x

| | |
|---|---|
| Functions | `fn_09A10` `0x09A10`, named `copy_wide_to_mode_x` |
| File | `src/recomp/copy_wide_to_mode_x.c` |
| Status | `named` |
| Test | `fn_09A10_test`, 406 cases, in `make test` |
| Docs | `docs/examples/fn_09A10.md` |

Copies rows from window 2 into a destination window. Source rows step
by cs:[0x2C]. The high half of source y times that stride is added to
the source segment, and a carry on a later row add bumps DS by 0x1000.
Destination rows step by the fixed 0x50. The height stored at
cs:[0x1E] is replaced with 0xC8 minus dest y when the signed sum of
height and dest y is greater than 0xC8. Width >> 2 is stored at
cs:[0x1C]. A height of 0 does not terminate. DF is honored. 0xC8,
0x50, 0x1000, and the stride were not changed. The image has one copy
of these 187 bytes. fn_10176 is the one caller. It sets the stride
from 0x280 first, drops the seven argument words, and does not read a
register.

Deviations: none. The opening mov ds/es, 0x3020 is omitted because both
segments are overwritten before any load or store, and the full memory
compare matched.
## 2026-12-15 — fn_0A41E xor_hline

| | |
|---|---|
| Functions | `fn_0A41E` `0x0A41E`, named `xor_hline` |
| File | `src/recomp/xor_hline.c` |
| Status | `named` |
| Test | `fn_0A41E_test`, 300 cases, in `make test` |
| Docs | `docs/examples/fn_0A41E.md` |

XORs a horizontal span. The two x endpoints are ordered unsigned, and the
inclusive span is (higher - lower) + 1 in 16 bits, so 0 and 0xFFFF draw
nothing. A segment argument of 0 selects the screen: DS is the first
window segment at cs:[0x2E], and the offset is the lower x plus the low
16 bits of y * 0x140. A nonzero segment selects a bitmap. The word at
the far pointer is the stride. If y * stride has a nonzero high word,
DS gains 0x1000 once. The low word is paragraph-normalized, then the
lower x plus the pointer offset is added to the nibble without a second
normalize. Only the pattern's low byte is used, duplicated into both
bytes of the XOR. An odd span XORs one trailing byte. 0x140 was not
widened. The image has one copy of these 162 bytes. No direct caller
and no far call of 091D:124E were found.
## 2026-12-15 — fn_0A379 draw_hline

| | |
|---|---|
| Functions | `fn_0A379` `0x0A379`, named `draw_hline` |
| File | `src/recomp/draw_hline.c` |
| Status | `named` |
| Test | `fn_0A379_test`, 302 cases, in `make test` |
| Docs | `docs/examples/fn_0A379.md` |

Paints a horizontal span. The two x endpoints are ordered unsigned, and
the inclusive span is (higher - lower) + 1 in 16 bits, so 0 and 0xFFFF
draw nothing. A segment argument of 0 selects the screen: ES is the
first window segment at cs:[0x2E], and the offset is the lower x plus
the low 16 bits of y * 0x140. The span is rep stosb of the color's low
byte. A nonzero segment selects a bitmap. The word at the far pointer
is the stride. If y * stride has a nonzero high word, ES gains 0x1000
once. The low word is paragraph-normalized, then the lower x plus the
pointer offset is added to the nibble without a second normalize. An
odd span writes one leading byte, then the remaining pairs are rep
stosw. stosb and stosw honor DF. 0x140 was not widened. The image has
one copy of these 165 bytes. fn_0F7A8 and fn_0F905 are the two callers.
Each drops the six argument words and does not read a register.

Deviations: none. The opening mov ds/es, 0x3020 is omitted because both
segments are overwritten before any load or store, and the full memory
compare matched. An unreachable nop between the high-word test and the
DS bump is omitted; both branches jump over it.
ES bump is omitted; both branches jump over it.

## 2026-12-15 — fn_0016A empty_far_proc

| | |
|---|---|
| Functions | `fn_0016A` `0x0016A`, named `empty_far_proc` |
| File | `src/recomp/empty_far_proc.c` |
| Status | `named` |
| Test | `fn_0016A_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0016A.md` |

A lone retf. fn_015AD reaches it with push cs / call 0xEBBD and reads
nothing back. This PR also adds the shared fidelity harness
src/recomp/test/harness.h (recording port, int, dispatch and far-slot
stubs, an optional fn_031FF stub, random seeding of two CPUs and two
memory images, and a full compare that reports the first difference).

Deviations: none.

## 2026-12-15 — fn_026B9 io_delay

| | |
|---|---|
| Functions | `fn_026B9` `0x026B9`, named `io_delay` |
| File | `src/recomp/io_delay.c` |
| Status | `named` |
| Test | `fn_026B9_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_026B9.md` |

A lone near ret. fn_025D8 and fn_026BA call it between PIT accesses
(out 0x43 / in 0x40), the I/O-delay idiom. The call sites are unchanged.

Deviations: none.

## 2026-12-15 — fn_02C4B jump_via_7B5A

| | |
|---|---|
| Functions | `fn_02C4B` `0x02C4B`, named `jump_via_7B5A` |
| File | `src/recomp/jump_via_7B5A.c` |
| Status | `named` |
| Test | `fn_02C4B_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_02C4B.md` |

A tail jump through the near pointer at ds:[0x7B5A]. Callers fn_01DBD
and fn_01DED build a string at [bp-0x45] after it. Open question: what
installs ds:[0x7B5A].

Deviations: none.

## 2026-12-15 — fn_002B5 ail_call_0689

| | |
|---|---|
| Functions | `fn_002B5` `0x002B5`, named `ail_call_0689` |
| File | `src/recomp/ail_call_0689.c` |
| Status | `named` |
| Test | `fn_002B5_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_002B5.md` |

AIL thunk: mov ax, 0x0689 / int 0x66 / retf. Named by function
number until there is an AIL function table.

Deviations: none.

## 2026-12-15 — fn_0033A ail_call_068F

| | |
|---|---|
| Functions | `fn_0033A` `0x0033A`, named `ail_call_068F` |
| File | `src/recomp/ail_call_068F.c` |
| Status | `named` |
| Test | `fn_0033A_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0033A.md` |

AIL thunk: mov ax, 0x068F / int 0x66 / retf. Named by function
number until there is an AIL function table.

Deviations: none.

## 2026-12-15 — fn_00530 ail_call_0705

| | |
|---|---|
| Functions | `fn_00530` `0x00530`, named `ail_call_0705` |
| File | `src/recomp/ail_call_0705.c` |
| Status | `named` |
| Test | `fn_00530_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_00530.md` |

AIL thunk: mov ax, 0x0705 / int 0x66 / retf. Named by function
number until there is an AIL function table.

Deviations: none.

## 2026-12-15 — fn_09848 blit_bitmap_to_mode_x

| | |
|---|---|
| Functions | `fn_09848` `0x09848`, named `blit_bitmap_to_mode_x` |
| File | `src/recomp/blit_bitmap_to_mode_x.c` |
| Status | `named` |
| Test | `fn_09848_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_09848.md` |

Slot ds:[0xA2A2] blit: a rectangle of a width-prefixed linear bitmap into
a Mode X window, plane by plane. Destination rows step by the stride
copied from cs:[0x2C] to cs:[0x2A]; no 320/200 constant. Adds
src/recomp/x86ops.h, flag-exact one-instruction helpers for cleaned bodies.

Deviations: none.

## 2026-12-15 — fn_0A648 draw_rle_sprite

| | |
|---|---|
| Functions | `fn_0A648` `0x0A648`, named `draw_rle_sprite` |
| File | `src/recomp/draw_rle_sprite.c` |
| Status | `named` |
| Test | `fn_0A648_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0A648.md` |

Clipped, optionally mirrored RLE sprite draw into a linear buffer or the
screen (segment 0 = A000 with the plane stride). The bottom clip is the
hardcoded row 0xC7 (199), kept. The early exits inline the pops in
fn_09ACB; when the stream ends during the top-row skip they are one word
off, as in the image.
## 2026-12-15 — fn_0AF6F blit_sprite_mode_x

| | |
|---|---|
| Functions | `fn_0AF6F` `0x0AF6F`, named `blit_sprite_mode_x` |
| File | `src/recomp/blit_sprite_mode_x.c` |
| Status | `named` |
| Test | `fn_0AF6F_test`, 600 cases, in `make test` |
| Docs | `docs/examples/fn_0AF6F.md` |

Mode X sprite blit: per row, four planes from 1 << (dest_x & 3), Map
Mask per plane, every fourth source byte, zero bytes skipped or stored
by flags bit 1, recolor by flags bit 0. Row step is the global plane
stride cs:[0x2C] (copied to cs:[0x2A]). No screen constants.

Deviations: none.

## 2026-12-15 — fn_1EC32 shift_objects_d_e_by_viewport

| | |
|---|---|
| Functions | `fn_1EC32` `0x1EC32`, named `shift_objects_d_e_by_viewport` |
| File | `src/recomp/shift_objects_d_e_by_viewport.c` |
| Status | `named` |
| Test | `fn_1EC32_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_1EC32.md` |

Objects 0xD and 0xE (looked up with fn_0BACC) moved by one viewport:
flag set and x > 0x140 -> x, x2 -= 0x140; flag clear and x - DG_SCROLL
< 0x140 -> x, x2 += 0x140. The 0x140 viewport width is kept
(VIEWPORT_W).
## 2026-12-15 — fn_0F905 fill_rect_rows

| | |
|---|---|
| Functions | `fn_0F905` `0x0F905`, named `fill_rect_rows` |
| File | `src/recomp/fill_rect_rows.c` |
| Status | `named` |
| Test | `fn_0F905_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0F905.md` |

Rectangle fill as ds:[0x4293] horizontal lines: the Mode X slot
ds:[0xA258] when ds:[0xA27E] is set, else draw_hline into a far buffer
picked by the mode byte. Mode 2 sets the stride to 0x280 (640) before and
0x140 (320) after; both kept. Adds FID_FAR_STUB to the test harness.

Deviations: none.

## 2026-12-15 — fn_0FB30 blit_rect_to_window

| | |
|---|---|
| Functions | `fn_0FB30` `0x0FB30`, named `blit_rect_to_window` |
| File | `src/recomp/blit_rect_to_window.c` |
| Status | `named` |
| Test | `fn_0FB30_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0FB30.md` |

Routes a bitmap-rectangle blit by a mode byte: Mode X slot ds:[0xA2A2]
with a window index from the cs:[0x0BC5] jump table (mode 2 sets the
stride to 0x280 before and 0x140 after), or the buffer slot ds:[0xA2B2].
The lifted body ran past its last retf into the jump-table bytes and the
bodies of fn_0FC7D and fn_0FD31; that unreachable tail is not repeated.

Deviations: none.

## 2026-12-15 — fn_09ACB draw_rle_sprite_mode_x

| | |
|---|---|
| Functions | `fn_09ACB` `0x09ACB`, named `draw_rle_sprite_mode_x` |
| File | `src/recomp/draw_rle_sprite_mode_x.c` |
| Status | `named` |
| Test | `fn_09ACB_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_09ACB.md` |

Mode X RLE sprite: run stream (bit 7 row start, bit 6 draw count, else
skip), row skip, left/right column clip, mirror, bottom clip
min(y + height, 0xC7). Spans go to fn_09DC7. Test masks AF (undefined
after OR AL,AL at the exit).
## 2026-12-15 — fn_06B67 restore_cursor_flip

| | |
|---|---|
| Functions | `fn_06B67` `0x06B67`, named `restore_cursor_flip` |
| File | `src/recomp/restore_cursor_flip.c` |
| Status | `named` |
| Test | `fn_06B67_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_06B67.md` |

Cursor restore with page alternation: height cut at 0xC8 (200, kept);
Mode X restores through slot ds:[0xA2C2] and swaps ds:[0x7B86]/[0x7B88];
otherwise slot ds:[0xA244] when ds:[0x4295] is 0. Then takes the pending
rectangle 0xB1..0xB5 and recomputes ds:[0x4295] through fn_07A43.

Deviations: none.

## 2026-12-15 — fn_0F7E9 fill_rect_cols

| | |
|---|---|
| Functions | `fn_0F7E9` `0x0F7E9`, named `fill_rect_cols` |
| File | `src/recomp/fill_rect_cols.c` |
| Status | `named` |
| Test | `fn_0F7E9_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0F7E9.md` |

Rectangle fill as ds:[0x4293] vertical lines: the Mode X slot
ds:[0xA254] when ds:[0xA27E] is set (window from the cs:[0x084D] jump
table, now a switch), else linear_vline into a far buffer picked by the
mode byte. Mode 2 sets the stride to 0x280 (640) before and 0x140 (320)
after; both kept.
## 2026-12-15 — fn_17D62 redraw_dirty_tile

| | |
|---|---|
| Functions | `fn_17D62` `0x17D62`, named `redraw_dirty_tile` |
| File | `src/recomp/redraw_dirty_tile.c` |
| Status | `named` |
| Test | `fn_17D62_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_17D62.md` |

Dirty tile redraw: flag at 0x91DB + map*0x208 + row*0x28 + col; if set,
clear and copy the 16x16 tile from the wide buffer at (col*16 -
DG_SCROLL, row*16), clipped left at 0 and right at 0x140.

Deviations: none.

## 2026-12-15 — fn_0C1F6 refresh_back_window

| | |
|---|---|
| Functions | `fn_0C1F6` `0x0C1F6`, named `refresh_back_window` |
| File | `src/recomp/refresh_back_window.c` |
| Status | `named` |
| Test | `fn_0C1F6_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_0C1F6.md` |

Hidden-window refresh: w = !ds:[0x4292]; stride 0x280 on entry, 0x140 on
exit. If the window's saved scroll ds:[0x3D13 + 2w] differs from
DG_SCROLL: fn_0C2C3(w), copy_wide_rect_to_screen(DG_SCROLL, 0, w, 0, 0,
0x140, 0xC8) and save the scroll; else the tile slot ds:[0x97DF] for 13
rows x up to 21 columns from DG_SCROLL >> 4, capped at column 0x28.
## 2026-12-15 — fn_0BCB4 layout_bottom_icon_bar

| | |
|---|---|
| Functions | `fn_0BCB4` `0x0BCB4`, named `layout_bottom_icon_bar` |
| File | `src/recomp/layout_bottom_icon_bar.c` |
| Status | `named` |
| Test | `fn_0BCB4_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0BCB4.md` |

Bottom icon bar: panel at y = 0xC8 - ds:[0x95F5] - 1, a
0xFFFF-terminated word list passed to fn_0BBF0, then icons centered on
x 0xA0 (+ DG_SCROLL) placed with fn_0BA53. Screen height 0xC8 and
center 0xA0 kept.

Deviations: none.

## 2026-12-15 — fn_290BC reset_park_session_state

| | |
|---|---|
| Functions | `fn_290BC` `0x290BC`, named `reset_park_session_state` |
| File | `src/recomp/reset_park_session_state.c` |
| Status | `named` |
| Test | `fn_290BC_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_290BC.md` |

Park session reset: words to 0/0xFFFF, 22 memset clears plus
memset(ds:0xBB24, 1, 0x14), dword copies from the record at far
ds:[0xBFC7], the 20-byte records at ds:0x438E, a 200-byte fn_04FB8
copy, and fn_0C596. The survey's 0xC8 is that copy length.

Deviations: none.

## 2026-12-15 — fn_08FB5 play_sound_effect

| | |
|---|---|
| Functions | `fn_08FB5` `0x08FB5`, named `play_sound_effect` |
| File | `src/recomp/play_sound_effect.c` |
| Status | `named` |
| Test | `fn_08FB5_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_08FB5.md` |

Sound effect start: if DG_SFX_HW and ds:[0x46E], fold 0x3C..0x44 onto
0x3B and call fn_0037E. The lifted tail past the retf (entries 0x08FF0,
0x09035, 0x09054) is not part of this body. Survey's mode-set hits now
live in fn_09078.

Deviations: none.

## 2026-12-15 — fn_10606 draw_sprite_clipped

| | |
|---|---|
| Functions | `fn_10606` `0x10606`, named `draw_sprite_clipped` |
| File | `src/recomp/draw_sprite_clipped.c` |
| Status | `named` |
| Test | `fn_10606_test`, 6000 cases, in `make test` |
| Docs | `docs/examples/fn_10606.md` |

Clipped sprite draw: clips against ds:0xA282..0xA288 (top, left,
bottom, right), locks the sprite data (fn_2F498), draws through Mode X
slots 0xA29A/0xA25C or linear slots 0xA2B6/0xA260, unlocks (fn_2F5A7).
Page 2 sets the stride to 0x280; the Mode X path sets it back to 0x140.

Deviations: none.

### Open questions

- The earlier slices are still unmerged, each on its own branch from
  main: `decomp/longmath`, `decomp/fn_09626`, `decomp/fn_13712`,
  `decomp/fn_115FC`, `decomp/fn_129CD`, `decomp/fn_05BE8`,
  `decomp/fn_00419`, `decomp/fn_02FA6`, `decomp/fn_02A04`,
  `decomp/fn_0B099`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows.
- On this branch the ledger still lists `fn_0B099` first, because that
  slice lives on `decomp/fn_0B099` and is not merged. The next unstarted
  widescreen leaf is `fn_0765B` (order 2 here, 15 insns, 5 callers). It
  is a separate slice. A widescreen behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists `fn_0B099` and `fn_09429`
  first for that reason.
- Next unstarted widescreen leaf is `fn_0FDC1` (order 3 here, 128 insns,
  rank 4, zero direct callers). It is a separate slice. A widescreen
  behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`. Opening them
  needs `gh` auth. This slice is branched from main, so the ledger here
  still lists those three widescreen rows first.
- Next unstarted row in that order is `fn_0A34C` (25 insns, rank 6, no
  direct callers). Rank 5 `fn_17C46` is deeper and is not the next row.
  A widescreen behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists `fn_0B099`, `fn_09429`,
  `fn_0765B`, and `fn_0FDC1` first for that reason.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_06A12` (order 5 here, 43 insns, 12 callers, rank 7). It is a
  separate slice. A widescreen behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_09078` (order 6 here, 50 insns, 2 callers, rank 8, port I/O).
  It is a separate slice. A widescreen behavior change still stops
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_0A4C0` (order 7 here, 78 insns, 1 caller, rank 9). It is a separate
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`. Opening them needs `gh` auth. This slice is branched
  from main, so it does not contain those ledger rows. On this branch the
  ledger still lists those functions first.
- Next unstarted widescreen row, once those branches are skipped, is
  `fn_0C434` (order 8 here, 78 insns, 7 callers, rank 10). It is a separate
  slice, branched from main. A widescreen behavior change still stops
  for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_27075`
  (order 9, 13 insns, 0 callers, widescreen B, not top 10). Widescreen
  rank 5, `fn_17C46`, is still lifted at depth 11, so the depth-first
  order reaches `fn_27075` first. It is a separate slice, branched from
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_18952`
  (order 10, 15 insns, 0 callers, widescreen D, not top 10). Widescreen
  rank 5, `fn_17C46`, is still lifted at depth 11, so the depth-first
  order reaches `fn_18952` first. It is a separate slice, branched from
  main. A widescreen behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On this
  branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_18C2B`
  (order 11, 15 insns, 0 callers, widescreen D, not top 10). It is a
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_18E2B`
  (order 12, 16 insns, 0 callers, widescreen D, not top 10). It is a
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_0A1C5`
  (order 13, 35 insns, 0 callers, widescreen A, not top 10). It is a
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`. Opening them needs `gh` auth. This slice is branched
  from main, so it does not contain those ledger rows. On this branch the
  ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_092F8`
  (order 14, 36 insns, 0 callers, widescreen A, not top 10). It is a
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`. Opening them needs `gh` auth. This
  slice is branched from main, so it does not contain those ledger rows.
  On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_0933A`
  (order 15, 36 insns, 0 callers, widescreen A, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first.
- Next unstarted row, once those branches are skipped, is `fn_0A172`
  (order 16, 42 insns, 0 callers, widescreen A, not top 10, port or
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On this
  branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_096C6`
  (order 17, 52 insns, 0 callers, widescreen A, not top 10, port or
  interrupt). It is a separate slice, branched from main. A widescreen
  behavior change still stops for Paul.
  `decomp/fn_0B099`, `decomp/fn_09429`, `decomp/fn_0765B`,
  `decomp/fn_0FDC1`, `decomp/fn_0A34C`, `decomp/fn_06A12`,
  `decomp/fn_09078`, `decomp/fn_0A4C0`, `decomp/fn_0C434`,
  `decomp/fn_27075`, `decomp/fn_18952`, `decomp/fn_18C2B`,
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
- Next unstarted row, once those branches are skipped, is `fn_0FD31`
  (order 18, 57 insns, 2 callers, widescreen C, not top 10). It is a
  separate slice, branched from main. A widescreen behavior change still
  stops for Paul.
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first. The first Next-40 row with no branch is `0x0920E`.
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`. Opening them needs `gh` auth. This slice is branched
  from main, so it does not contain those ledger rows. On this branch the
  ledger still lists those functions first. The first Next-40 row with no
  branch is `0x09283` (order 20).
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first. The
  first Next-40 row with no branch is `0x0A2D2` (order 21).
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists those
  functions first. The first Next-40 row with no branch is `0x0A41E`
  (order 22).
  `decomp/fn_18E2B`, `decomp/fn_0A1C5`, `decomp/fn_092F8`,
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`,
  `decomp/fn_0A2D2`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On this
  branch the ledger still lists those functions first. The first Next-40
  row with no branch is `0x0A379` (order 23).
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`,
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`. Opening them needs `gh` auth.
  This slice is branched from main, so it does not contain those ledger
  rows. On this branch the ledger still lists those functions first.
  The first Next-40 row with no branch is `0x0995A` (order 24).
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`,
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`, `decomp/fn_0A379`. Opening them
  needs `gh` auth. This slice is branched from main, so it does not
  contain those ledger rows. On this branch the ledger still lists
  those functions first. The first Next-40 row with no branch is
  `0x09A10` (order 25).
  `decomp/fn_0933A`, `decomp/fn_0A172`, `decomp/fn_096C6`,
  `decomp/fn_0FD31`, `decomp/fn_0920E`, `decomp/fn_09283`,
  `decomp/fn_0A2D2`, `decomp/fn_0A41E`, `decomp/fn_0A379`,
  `decomp/fn_0995A`. Opening them needs `gh` auth. This slice is
  branched from main, so it does not contain those ledger rows. On
  this branch the ledger still lists those functions first. The first
  Next-40 row with no branch is `0x09570` (order 26).

## 2026-12-15 — fn_0A207 blit_bitmap_clipped

| | |
|---|---|
| Function | `fn_0A207` `0x0A207`, clipped bitmap blit into segment 0xA000 |
| File | `src/recomp/blit_bitmap_clipped.c` |
| Status | `named` (inferred) |
| Test | `fn_0A207_test`, 982 cases, in `make test` |
| Docs | `docs/examples/fn_0A207.md` |

The image copy is 203 bytes at file offset 0xEA07, one copy, previous byte the `retf` of `fn_0A1C5`. Destination segment `0xA000`, the `0x140` row step, and the signed clip against `0xC8` were not changed. The high half of source y times the stride adds `0x1000` to DS once per unit. Deviations: none.

## 2026-12-15 — fn_11049 draw_text

| | |
|---|---|
| Functions | `fn_11049` `0x11049`, named `draw_text` |
| File | `src/recomp/draw_text.c` |
| Status | `named` |
| Test | `fn_11049_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_11049.md` |

Text draw: up to N characters of a far string at (x, y) through the glyph
routine ds:[0xA28E] (091D:1B6B for modes -2/-1), target by mode (jump table
at cs:[0x0791], now a switch), font locked through fn_2F498 / fn_2F5A7.
Drawn only when -8 < x < 0x280 - width; returns the end x. Mode 2 sets the
stride to 0x280 and back to 0x140. All constants kept.

Deviations: none.

### Open questions

- `decomp/fn_09570` is already pushed and is still lifted on this branch (Next-40 order 1).
- The first Next-40 row with no branch is `0x0B0C3` (order 2, 98 insns, 0 callers, widescreen A). It is a separate slice, branched from main. A widescreen behavior change still stops for Paul.
## 2026-12-15 — playbook PR rule and old-code comments restored

Docs and comments only; no behavior change.

- Playbook: new "Branches, PRs and merges" rule in section 3 and decision 7
  (2026-12-15, Paul): one branch per function, rebase on `origin/main`,
  `make ledger`, `make test`, open a PR, merge it yourself. Conflict rules
  for the generated ledger and for GLOBALS.md (keep both sides' notes).
  Decision 8 records the status rule for re-checked host bodies: `named`
  if the body already has a name, otherwise `cleaned-verified`.
- Restored the commented old lifted code above 19 cleaned bodies: the 18
  listed plus `linear_vline`, which was also missing it.
- `cleanup-log.md` header now says oldest first, newest last, matching the
  playbook's "read the last entry".
- `dino_impl.c` comment now points at `src/recomp/fn_05BE8_test.c`.

## 2026-12-15 — fn_0B0C3 blit_transparent_to_bitmap

| | |
|---|---|
| Functions | `fn_0B0C3` `0x0B0C3`, named `blit_transparent_to_bitmap` |
| File | `src/recomp/blit_transparent_to_bitmap.c` |
| Status | `named` |
| Test | `fn_0B0C3_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0B0C3.md` |

Transparent blit (source byte 0 skipped) into a bitmap addressed with the plane stride cs:[0x2C], with a mirror flag. Leaf, reached only through dispatch. No screen-size constant; stride read three times.

Deviations: none.

## 2026-12-15 — fn_0A905 draw_rle_sprite_unclipped

| | |
|---|---|
| Functions | `fn_0A905` `0x0A905`, named `draw_rle_sprite_unclipped` |
| File | `src/recomp/draw_rle_sprite_unclipped.c` |
| Status | `named` |
| Test | `fn_0A905_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0A905.md` |

Run-length sprite decoder into a bitmap or the screen (literal segment 0xA000, row width = stride copy cs:[0x2A]). Top-row skip and mirror flag. The unbalanced exit when the stream ends inside the skip is kept.

Deviations: none.

## 2026-12-15 — fn_1D0A0 save_period_snapshot

| | |
|---|---|
| Functions | `fn_1D0A0` `0x1D0A0`, named `save_period_snapshot` |
| File | `src/recomp/save_period_snapshot.c` |
| Status | `named` |
| Test | `fn_1D0A0_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_1D0A0.md` |

Copies a dword into the cash total ds:0xBAD4, a word into ds:0xBA96 and four blocks through fn_04FB8, unless ds:[0x3C5E] == 5. The survey's 0xC8 is a 200-byte copy length, not a screen height.

Deviations: none.

## 2026-12-15 — fn_07488 init_mouse

| | |
|---|---|
| Functions | `fn_07488` `0x07488`, named `init_mouse` |
| File | `src/recomp/init_mouse.c` |
| Status | `named` |
| Test | `fn_07488_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_07488.md` |

int 33h mouse setup through int86/int86x: range 0..0x27F x 0..0xC7, position (0x140, 0x64), sensitivity; mouse-present flag ds:[0x7BAC] returned in AX. Widescreen: mouse x range and centre are tied to 320 px here. The dead tail past the retf is fn_075AA/fn_075D2 (separate entries).

Deviations: none.


## 2026-12-15 — play-balance survey (docs only)

| | |
|---|---|
| Functions | none changed; 65 flagged `balance` in the ledger |
| Files | `docs/balance-survey.md`, `tools/ledger/balance.csv`, `tools/ledger/gen_ledger.py` |
| Status | 64 still `lifted`; fn_1D0A0 is already `named` (save_period_snapshot) |
| Test | `make test` unchanged |

Balance lives in VARS.DAT (91 int32 read in place through ds:0xBFC7), in static DGROUP tables (species ds:0x453A, pen price ds:0x5A3E, food ds:0x5EB9, wages ds:0x5D49, store ds:0x6875/0x687D/0x6885), and in scattered constants. The ledger `order` now puts balance rows right after widescreen rows within a depth. Open questions are at the end of the survey.

## 2026-12-15 — fn_0B299 flush_keys_reset_cursor

| | |
|---|---|
| Functions | `fn_0B299` `0x0B299`, named `flush_keys_reset_cursor` |
| File | `src/recomp/flush_keys_reset_cursor.c` |
| Status | `named` |
| Test | `fn_0B299_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0B299.md` |

Polls fn_07BA2 until the key queue is empty, then fn_071BA(160, 100) and set_cursor_rect(0, 0, 320, 200). Widescreen: centre and screen size are literal 320x200 values.

Deviations: none.

## 2026-12-15 — fn_0FA1E fill_rect_on_page

| | |
|---|---|
| Functions | `fn_0FA1E` `0x0FA1E`, named `fill_rect_on_page` |
| File | `src/recomp/fill_rect_on_page.c` |
| Status | `named` |
| Test | `fn_0FA1E_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0FA1E.md` |

Filled rectangle on a page: Mode X draws one ds:[0xA258] hline per row (page 2 under stride 0x280, then forced back to 0x140); linear mode calls fn_0F7A8 with the screen, ds:[0xA0BF] or ds:[0xA0C3]. Widescreen: the 0x140 restore is a literal.

Deviations: none.

## 2026-12-15 — fn_1127F wrap_text_lines

| | |
|---|---|
| Functions | `fn_1127F` `0x1127F`, named `wrap_text_lines` |
| File | `src/recomp/wrap_text_lines.c` |
| Status | `named` |
| Test | `fn_1127F_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_1127F.md` |

In-place word wrap against a pixel width (default and hard limit 0xC8 = 200 px, a text width, not the screen height). Dead tail past the final retf (0x113E9, no entry anywhere) dropped as a declared deviation.

Deviations: 2 declared (dead tail past retf at 0x113E9 dropped; two unreachable jmps), no observable effect.

## 2026-12-15 — fn_12D5F draw_bevel_panel

| | |
|---|---|
| Functions | `fn_12D5F` `0x12D5F`, named `draw_bevel_panel` |
| File | `src/recomp/draw_bevel_panel.c` |
| Status | `named` |
| Test | `fn_12D5F_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_12D5F.md` |

Raised panel: fill_rect_on_page (0xF7) plus two-pixel dark (0xF8) right/bottom and light (0xF6) left/top edges. Page 2 under stride 0x280, then forced to 0x140.

Deviations: none.

## 2026-12-15 — fn_13336 show_message_box

| | |
|---|---|
| Functions | `fn_13336` `0x13336`, named `show_message_box` |
| File | `src/recomp/show_message_box.c` |
| Status | `named` |
| Test | `fn_13336_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_13336.md` |

Message box: copy, wrap (wrap_text_lines), centre the box, lines and buttons on (0xA0, 0x64), run_dialog, result in ds:[0x42A6]. Widescreen: all centring uses literal 160/100.

Deviations: none.

## 2026-12-15 — fn_0C4EE draw_centred_image3

| | |
|---|---|
| Functions | `fn_0C4EE` `0x0C4EE`, named `draw_centred_image3` |
| File | `src/recomp/draw_centred_image3.c` |
| Status | `named` |
| Test | `fn_0C4EE_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_0C4EE.md` |

Centred image: image 3 of the ds:0x57C table (0x19-byte entries, width word +0, height byte +2) drawn at (0xA0 - w/2, 0x64 - h/2) under stride 0x140, dirty rect at DG_SCROLL + x. Tail past retf = fn_0C596..fn_0C5DF (case b).

Deviations: none.

## 2026-12-17 — fn_0ACEC blocked (timing)

Update 2026-12-29: Paul approved this cleanup with the wait unchanged; see
the 2026-12-29 fn_0ACEC entry at the end of this log.

| | |
|---|---|
| Function | `fn_0ACEC` `0x0ACEC` (widescreen slice 3, rank 7) |
| Status | `blocked` |

Docs only; no code change. fn_0ACEC uploads a DAC palette range and
busy-waits on port 0x3DA (vertical retrace) before writing. Retrace polls
are a stop-and-ask case (playbook section 7), so it stays lifted.

The bytes after its retf are a separate entry point with its own dispatch
entry. That entry sets cs:[0x1C] = 0x140 when the destination segment is
0, so it holds a scroll/screen width of 320.

## 2026-12-17 — fn_10E25 blit_buffer_clamped_to_screen

| | |
|---|---|
| Functions | `fn_10E25` `0x10E25`, named `blit_buffer_clamped_to_screen` |
| File | `src/recomp/blit_buffer_clamped_to_screen.c` |
| Status | `named` |
| Test | `fn_10E25_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_10E25.md` |

Clamped buffer blit: refreshes a cached far pointer (fn_10DBC), clamps
(x, y) so the ds:[0xA2E8] buffer fits 320x200 (0x140/0xC8, named
SCREEN_W_320 / SCREEN_H_200), blits it with fn_0FB30 and marks
(x + DG_SCROLL, y, w, h) dirty with fn_0C3F6 or fn_0C434.
## 2026-12-17 — fn_24DF9 draw_page2_message_panel

| | |
|---|---|
| Functions | `fn_24DF9` `0x24DF9`, named `draw_page2_message_panel` |
| File | `src/recomp/draw_page2_message_panel.c` |
| Status | `named` |
| Test | `fn_24DF9_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_24DF9.md` |

Page 2 message panel: fill_rect_on_page(2, 334, 161, 200, 27, 0xFA),
optional string (fn_1101A, result of fn_10FD9 in ds:[0xBB0E], else 1),
optional image (fn_10224), dirty rect (fn_0C33E). The survey's 0xC8 is
the panel width; x 334 is a page-2 coordinate.
## 2026-12-15 — fn_10224 draw_shape_clipped

| | |
|---|---|
| Functions | `fn_10224` `0x10224`, named `draw_shape_clipped` |
| File | `src/recomp/draw_shape_clipped.c` |
| Status | `named` |
| Test | `fn_10224_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_10224.md` |

Clipped shape draw: record N (0x19 bytes) of the DG_FONT table at (x, y),
optional mirror, clipped against ds:[0xA282..0xA288] (top, left, bottom,
right). Mode 2 sets the right edge to 0x27F and the stride to 0x280; the
Mode X path restores 0x140 and 0x13F (the no-driver path leaves 0x27F).
Locks the record's data around one of four draw slots.
## 2026-12-17 — fn_06A8D draw_mouse_cursor

| | |
|---|---|
| Functions | `fn_06A8D` `0x06A8D`, named `draw_mouse_cursor` |
| File | `src/recomp/draw_mouse_cursor.c` |
| Status | `named` |
| Test | `fn_06A8D_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_06A8D.md` |

Mouse cursor draw: rectangle top/height from ds:0x7BBC/0x7BC0/0x7BC3
cut at 200 rows (0xC8, named SCREEN_H_200), left/width cut at
ds:[0x7BCC]; saves under it through slot 0xA2C6 (Mode X) or 0xA24C
(linear), draws with fn_072B0(3), stores the rect at ds:0xB1..0xB5.
Keeps the settings_paint_under_cursor host hook.
## 2026-12-17 — fn_17C46 update_scroll_arrows_and_target

| | |
|---|---|
| Functions | `fn_17C46` `0x17C46`, named `update_scroll_arrows_and_target` |
| File | `src/recomp/update_scroll_arrows_and_target.c` |
| Status | `named` |
| Test | `fn_17C46_test`, 6000 cases, in `make test` |
| Docs | `docs/examples/fn_17C46.md` |

Scroll control update: step 0/8/16 from ds:0x9AAF/0x9AB9 and the
argument, direction from mouse x < 160 (0xA0, CENTER_X_160), arrow
state through fn_071EF, scroll target ds:0x3C58 = DG_SCROLL -/+ step
within 0..0x140 (SCROLL_MAX_320).

Deviations: none.

## 2026-12-17 — fn_1EA48 update_object_animations

| | |
|---|---|
| Functions | `fn_1EA48` `0x1EA48`, named `update_object_animations` |
| File | `src/recomp/update_object_animations.c` |
| Status | `named` |
| Test | `fn_1EA48_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_1EA48.md` |

Object animation update: per object (ds:0x5D1F, 0x36 bytes) a
four-state machine (random wait, frame loop, still, one-shot run with
per-frame sounds), drawn with fn_0C392 on page 3. Jump table cs:0x1B8A
replaced by a switch. The survey's 0x140 hits are in fn_1EC32 past
the retf.
## 2026-12-15 — fn_1E47D draw_centered_caption

| | |
|---|---|
| Functions | `fn_1E47D` `0x1E47D`, named `draw_centered_caption` |
| File | `src/recomp/draw_centered_caption.c` |
| Status | `named` |
| Test | `fn_1E47D_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_1E47D.md` |

Centred caption: colour by fn_0C5D0, clip rectangle set to (0, 0, 0xC7,
0x27F) and then (0, 0, 0xC7, 0x13F), caption copied to a local buffer,
centred as x + (width - text width) / 2 and drawn with fn_1101A, then
fn_0C434 marks the span at x + DG_SCROLL.

Deviations: none.

## 2026-12-15 — fn_0E7F5 load_picture

| | |
|---|---|
| Functions | `fn_0E7F5` `0x0E7F5`, named `load_picture` |
| File | `src/recomp/load_picture.c` |
| Status | `named` |
| Test | `fn_0E7F5_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0E7F5.md` |

Picture load: open, read the tag, seek through the index, read raw data
to the end of the work buffer (tag ds:[0x4112]) or report an unknown tag,
close; then width, height, optional palette, header and decode into
ds:[0xA240] + 4, optional copy to a destination. Ends with a flag-only
cmp of the height against 0xC8 (200) when there is no Mode X driver.
## 2026-12-17 — fn_24ECF assign_slot_item

| | |
|---|---|
| Functions | `fn_24ECF` `0x24ECF`, named `assign_slot_item` |
| File | `src/recomp/assign_slot_item.c` |
| Status | `named` |
| Test | `fn_24ECF_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_24ECF.md` |

Slot item assignment: add/remove/swap the item in a 20-byte record at
ds:0xB91C, messages 0x68/0xC8 via show_message_box when refused,
panel redraw via draw_page2_message_panel, fn_1D253(slot). The
survey's 0xC8 is a message number (MSG_SLOT_FULL).

Deviations: none.

## 2026-12-15 — fn_1BA8F start_day_report

| | |
|---|---|
| Functions | `fn_1BA8F` `0x1BA8F`, named `start_day_report` |
| File | `src/recomp/start_day_report.c` |
| Status | `named` |
| Test | `fn_1BA8F_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_1BA8F.md` |

Day report setup: set_plane_stride(0x140), per-record flags, counts over
the park tables, message type 0..6 or none, panel position (centre of a
per-type rect, or x = 0xC8 for type 6) and voice clip, then day/night from
the hour (9..20) with a palette copy by day.
## 2026-12-17 — fn_24646 open_item_screen

| | |
|---|---|
| Functions | `fn_24646` `0x24646`, named `open_item_screen` |
| File | `src/recomp/open_item_screen.c` |
| Status | `named` |
| Test | `fn_24646_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_24646.md` |

Item screen setup: saves DG_SCROLL in ds:0x6870, sets DG_SCROLL and
ds:0x3C58 to 0x140 (SCROLL_MAX_320), creates ten buttons from
ds:0x5B04, disables unavailable ones, lays out the bottom bar and
shows the selected item panel.

Deviations: none.

## 2026-12-17 — fn_256B5 return_to_park_screen

| | |
|---|---|
| Functions | `fn_256B5` `0x256B5`, named `return_to_park_screen` |
| File | `src/recomp/return_to_park_screen.c` |
| Status | `named` |
| Test | `fn_256B5_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_256B5.md` |

Return to park screen: restores the scroll saved in ds:0x6870,
centres x = (320 - w) / 2 into ds:0xBB22 (0x140 named SCREEN_W_320),
installs six handlers, copies the 200-byte slot table back (0xC8 is a
copy length), reloads five resources, draws the first view.

Deviations: none.

## 2026-12-17 — fn_18C96 animate_image_drop

| | |
|---|---|
| Functions | `fn_18C96` `0x18C96`, named `animate_image_drop` |
| File | `src/recomp/animate_image_drop.c` |
| Status | `named` |
| Test | `fn_18C96_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_18C96.md` |

Image drop animation: y += speed++ until y reaches 200 - height
(0xC8 named SCREEN_H_200), sound on landing, then a countdown at
ds:0xBB42 sets ds:0x3C5C = 0xE; draws with fn_0C392 each frame.

Deviations: none.

## 2026-12-17 — fn_1872E update_title_intro_frame

| | |
|---|---|
| Functions | `fn_1872E` `0x1872E`, named `update_title_intro_frame` |
| File | `src/recomp/update_title_intro_frame.c` |
| Status | `named` |
| Test | `fn_1872E_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_1872E.md` |

Title intro frame: counter ds:0xBB1A plays sounds at frames 1 and 25,
draws frame N below 27, layered draw at 27 (ds:0x3C69 = 1), mode
ds:0x3C5C = 0x12 after 360. No screen constant in the body; the
survey's 0xA0 hit is past the retf in place_title_logo.
## 2026-12-15 — fn_1DE25 setup_view_hotspots

| | |
|---|---|
| Functions | `fn_1DE25` `0x1DE25`, named `setup_view_hotspots` |
| File | `src/recomp/setup_view_hotspots.c` |
| Status | `named` |
| Test | `fn_1DE25_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_1DE25.md` |

View hotspot setup: set_plane_stride(0x140), the two hotspot tables
through fn_0B977 (plus button ids 0x1388 + i), page 9 at scroll 0 or page
2 with slot states otherwise, then ds:[0x3C58] = DG_SCROLL. The 0xC8 is a
compare length, not the screen height.

Deviations: none.

## 2026-12-15 — fn_17B50 enter_park_view

| | |
|---|---|
| Functions | `fn_17B50` `0x17B50`, named `enter_park_view` |
| File | `src/recomp/enter_park_view.c` |
| Status | `named` |
| Test | `fn_17B50_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_17B50.md` |

Park view entry: fn_0D885 screen, fn_09429(0x140, 0xC9, 0) window, six
far draw slots at ds:[0x97DF..0x97F5], three resource handles, fn_0B73A,
fn_17198 for slots 0..9, fn_0E659.
## 2026-12-17 — fn_17AA6 handle_scroll_view_event

| | |
|---|---|
| Functions | `fn_17AA6` `0x17AA6`, named `handle_scroll_view_event` |
| File | `src/recomp/handle_scroll_view_event.c` |
| Status | `named` |
| Test | `fn_17AA6_test`, 5000 cases, in `make test` |
| Docs | `docs/examples/fn_17AA6.md` |

Scroll view event handler: fn_0B099(320) stride (0x140 named
SCREEN_W_320), type-3 events by id (>= 1000 to fn_271F1 with the 64-byte
table entry at ds:0xABFA, 2 = mode 1, 100 = mode 0xA), then fn_17C46 and
two fn_2F28C frees when ds:0x3C5C != 0xFFFF. Returns 1.
## 2026-12-17 — fn_18824 start_park_screen

| | |
|---|---|
| Functions | `fn_18824` `0x18824`, named `start_park_screen` |
| File | `src/recomp/start_park_screen.c` |
| Status | `named` |
| Test | `fn_18824_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_18824.md` |

Park screen start: straight-line setup (mode word 3, handler table at
ds:0x97DF, fn_0F033, two resources to ds:0xBA98/0xBA9C, bottom bar,
DG_SCROLL = 0, first view). No screen constant; the survey's 0xA0 hit
is in fn_1872E / fn_189BD.

Deviations: none.

## 2026-12-15 — fn_208E6 enter_picture_view

| | |
|---|---|
| Functions | `fn_208E6` `0x208E6`, named `enter_picture_view` |
| File | `src/recomp/enter_picture_view.c` |
| Status | `named` |
| Test | `fn_208E6_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_208E6.md` |

Picture view entry: screen ds:0x64AC, both windows cleared, six draw
slots, load_picture(ds:0x64B8), set_plane_stride(0x280), full-screen
blit 0x140 x 0xC8 into window 2, set_plane_stride(0x140), DG_SCROLL = 0.

Deviations: none.

## 2026-12-15 — fn_20A2A add_hotspot_list

| | |
|---|---|
| Functions | `fn_20A2A` `0x20A2A`, named `add_hotspot_list` |
| File | `src/recomp/add_hotspot_list.c` |
| Status | `named` |
| Test | `fn_20A2A_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_20A2A.md` |

Hotspot list registration: for i < count (signed) push the seven words
of each 16-byte record and call fn_0B977. The survey's 0x140 / 0xC8 for
this function are the lifted tail of fn_20A85, not part of it.

Deviations: none.

## 2026-12-15 — fn_26398 start_picture_screen

| | |
|---|---|
| Functions | `fn_26398` `0x26398`, named `start_picture_screen` |
| File | `src/recomp/start_picture_screen.c` |
| Status | `named` |
| Test | `fn_26398_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_26398.md` |

Picture screen entry: request block at ds:0xBE46 (0xBE50 = 0xA0), picture
ds:0x6A3F, full 0x140 x 0xC8 blit into window 2, screen ds:0x6A49, text
box via fn_10224 / fn_26C68, draw slots, DG_SCROLL = 0.

Deviations: none.

## 2026-12-15 — fn_189BD step_centered_shape_sequence

| | |
|---|---|
| Functions | `fn_189BD` `0x189BD`, named `step_centered_shape_sequence` |
| File | `src/recomp/step_centered_shape_sequence.c` |
| Status | `named` |
| Test | `fn_189BD_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_189BD.md` |

Centered shape sequence step: step ds:[0xBB1A] through the cs:0x0CCE
table (switch), centring at (0xA0 - w/2, 0x64 - h/2), countdown
ds:[0xBB42] -> ds:[0x3C5C] = 0xE.

Deviations: none observable.

### Open questions

- fn_0ACEC (0x0ACEC): **Resolved 2026-12-29.** Paul approved cleaning up
  fn_0ACEC with its refresh wait kept exactly as is: the same port reads,
  the same order, the same conditions and polling, and the same DAC writes.
  No other timing code is approved. The post-retf routine, including its
  cs:[0x1C] = 0x140 (320) when the destination segment is 0, is preserved
  unchanged. See docs/examples/fn_0ACEC.md.

## 2026-12-15 — fn_1FFA3 update_flyby_critter

| | |
|---|---|
| Functions | `fn_1FFA3` `0x1FFA3`, named `update_flyby_critter` |
| File | `src/recomp/update_flyby_critter.c` |
| Status | `named` |
| Test | `fn_1FFA3_test`, 6000 cases, in `make test` |
| Docs | `docs/examples/fn_1FFA3.md` |

Flyby sprite state machine (0x5EE7 state, 0x5EDD countdown, 0xBA0E/0xBA0C pos, 0xBA02/04 vel, 0xBA06/08 target). Screen constants named: SCREEN_W 0x140, SCREEN_H 0xC8, bounds SCREEN_W+20 / SCREEN_H+20.

Deviations: none.

## 2026-12-15 — fn_06939 save_under_cursor

| | |
|---|---|
| Functions | `fn_06939` `0x06939`, named `save_under_cursor` |
| File | `src/recomp/save_under_cursor.c` |
| Status | `named` |
| Test | `fn_06939_test`, 6000 cases, in `make test` |
| Docs | `docs/examples/fn_06939.md` |

Save under cursor (pairs with restore_cursor). Bottom clip on SCREEN_H 0xC8 (named), right clip from the pointer rect ds:[0x7BCC]. Kept the host hook settings_paint_under_cursor that was patched into the lifted body.

Deviations: none.

## 2026-12-15 — fn_1005A present_page

| | |
|---|---|
| Functions | `fn_1005A` `0x1005A`, named `present_page` |
| File | `src/recomp/present_page.c` |
| Status | `named` |
| Test | `fn_1005A_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_1005A.md` |

Present page. Named SCREEN_W 0x140 / SCREEN_H 0xC8 (full copy) and TILE_COLS 0x14 / TILE_ROWS 0xD (dirty-tile grid; maps are 20 bytes per row, 0x208 bytes each).

Deviations: none.

## 2026-12-15 — fn_06C43 update_cursor

| | |
|---|---|
| Functions | `fn_06C43` `0x06C43`, named `update_cursor` |
| File | `src/recomp/update_cursor.c` |
| Status | `named` |
| Test | `fn_06C43_test`, 8000 cases, in `make test` |
| Docs | `docs/examples/fn_06C43.md` |

Cursor update with hotspot click tracking. Named SCREEN_W 0x140 (stride) and SCREEN_H 0xC8 (both height clips). Double click = same hotspot within 9 ticks (ds:[0x258] dword vs ds:[0xA0]). Two host hooks kept.

Deviations: none.

## 2026-12-15 — fn_10AE8 load_font

| | |
|---|---|
| Functions | `fn_10AE8` `0x10AE8`, named `load_font` |
| File | `src/recomp/load_font.c` |
| Status | `named` |
| Test | `fn_10AE8_test`, 1500 cases, in `make test` |
| Docs | `docs/examples/fn_10AE8.md` |

Font loader: 0x92-byte records at ds:0xA2EE, glyph sheet W,H + 8x8 cells, width = rightmost set column + 1. No screen constant; the survey hit belongs to fn_10C86.

Deviations: none.
## 2026-12-15 — fn_10C86 init_text_system
| Functions | `fn_10C86` `0x10C86`, named `init_text_system` |
| File | `src/recomp/init_text_system.c` |
| Test | `fn_10C86_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_10C86.md` |
Text init. The survey's 0xC8 is the 200x10 text scratch bitmap width (TEXT_BMP_W), not the screen height.

Deviations: none.

## 2026-12-15 — fn_17777 setup_park_screen

| | |
|---|---|
| Functions | `fn_17777` `0x17777`, named `setup_park_screen` |
| File | `src/recomp/setup_park_screen.c` |
| Status | `named` |
| Test | `fn_17777_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_17777.md` |

Park screen setup. Hotspot x2 = WORLD_RIGHT 0x27F (640-wide world - 1), world coordinates.

Deviations: none.
## 2026-12-15 — fn_18D26 start_park_view
| Functions | `fn_18D26` `0x18D26`, named `start_park_view` |
| File | `src/recomp/start_park_view.c` |
| Test | `fn_18D26_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_18D26.md` |
Park view entry. No screen constant; DG_SCROLL reset to 0. Callback table ds:0x97DF..0x97F5 set.
## 2026-12-15 — fn_1E2C1 start_period_view
| Functions | `fn_1E2C1` `0x1E2C1`, named `start_period_view` |
| File | `src/recomp/start_period_view.c` |
| Test | `fn_1E2C1_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_1E2C1.md` |
Period view entry. Named WORLD_W 0x280 (stride), SCREEN_W 0x140 (stride), SCROLL_MAX 0x140 (DG_SCROLL/0x3C58 right end).
## 2026-12-15 — fn_1F360 start_view3
| Functions | `fn_1F360` `0x1F360`, named `start_view3` |
| File | `src/recomp/start_view3.c` |
| Test | `fn_1F360_test`, 2000 cases, in `make test` |
| Docs | `docs/examples/fn_1F360.md` |
View-entry sibling 3. No screen constant in body; survey stride hits are in fn_1F47F (past retf).

Deviations: none.

## 2026-12-15 — fn_0CDDB run_game_state_machine

| | |
|---|---|
| Functions | `fn_0CDDB` `0x0CDDB`, named `run_game_state_machine` |
| File | `src/recomp/run_game_state_machine.c` |
| Status | `named` |
| Test | `fn_0CDDB_test`, 3000 cases, in `make test` |
| Docs | `docs/examples/fn_0CDDB.md` |

Top-level state machine; jump table (21 words at cs:0x8AB) became a switch. Full-screen rect SCREEN_RIGHT 0x13F / SCREEN_BOTTOM 0xC7 to fn_10032.

Deviations: none observable (jump table at cs:0x8AB as a switch over the same constant entries; unreachable duplicate jmp at 0x12E not represented).
## 2026-12-15 — fn_271F1 run_picker_screen
| Functions | `fn_271F1` `0x271F1`, named `run_picker_screen` |
| File | `src/recomp/run_picker_screen.c` |
| Test | `fn_271F1_test`, 4000 cases, in `make test` |
| Docs | `docs/examples/fn_271F1.md` |
Picker screen. DG_SCROLL = SCROLL_MAX 0x140 (right half of the 640-wide world) when no selection; tail past retf is fn_2742F.

Deviations: none.

## 2026-12-15 — fn_20A85 setup_screen_hotspots

| | |
|---|---|
| Functions | `fn_20A85` `0x20A85`, named `setup_screen_hotspots` |
| File | `src/recomp/setup_screen_hotspots.c` |
| Status | `named` |
| Test | `fn_20A85_test`, 1500 cases, in `make test` |
| Docs | `docs/examples/fn_20A85.md` |

Screen control setup. set_cursor_rect(0, 0, SCREEN_W 0x140, SCREEN_H 0xC8).

Deviations: none.
## 2026-12-15 — fn_28C00 state10_hotspot_handler
| Functions | `fn_28C00` `0x28C00`, named `state10_hotspot_handler` |
| File | `src/recomp/state10_hotspot_handler.c` |
| Test | `fn_28C00_test`, 6000 cases, in `make test` |
| Docs | `docs/examples/fn_28C00.md` |
State-10 hotspot handler; jump table (8 words at cs:0x125C) became a switch. 0xC8 is a copy length (TABLE_BYTES), not screen height. Open question: 27B0:126C (linear 0x28D6C), the handler fn_28DF1 puts in slot 0x97F3, has no dispatch entry; the lift misdecodes it as fn_28C00's tail.
Deviations: none observable (jump table at cs:0x125C as a switch; unreachable duplicate jmps and the misdecoded tail of the separate handler 27B0:126C not represented).

## 2026-12-15 — fn_1C6F8 park_tick_and_click

| | |
|---|---|
| Functions | `fn_1C6F8` `0x1C6F8`, named `park_tick_and_click` |
| File | `src/recomp/park_tick_and_click.c` |
| Status | `named` |
| Test | `fn_1C6F8_test`, 8000 cases, in `make test` |
| Docs | `docs/examples/fn_1C6F8.md` |

Park tick/click handler; strip right clip SCREEN_W 0x140 (x3); 0xC7 is a message number (false positive); jump table (4 words at cs:0x14BB) became a switch.

Deviations: none observable (jump table at cs:0x14BB as a switch over the same constant entries; unreachable duplicate jmps not represented).

## 2026-12-29 — fn_0ACEC load_palette_retrace

| | |
|---|---|
| Functions | fn_0ACEC 0x0ACEC, named load_palette_retrace (inferred) |
| File | src/recomp/load_palette_retrace.c |
| Status | named |
| Test | fn_0ACEC_test, 4000 cases, in make test |
| Docs | docs/examples/fn_0ACEC.md |

Approved by Paul on 2026-12-29: clean up fn_0ACEC with the refresh wait
kept exactly as is. The port 0x3DA polling loops, their conditions and
ticks, and the DAC writes are unchanged. No other timing code is approved.
The separate routine after the retf is kept verbatim, including
cs:[0x1C] = 0x140.

Deviations: none.

## 2026-12-29 — core helpers batch 31 (recomp_009.c)

Cleaned 8 functions: fn_13780 dim_dialog_palette, fn_13898 restore_dialog_palette,
fn_13C59 advance_pen_field_a, fn_13CA7 build_pen_ground_tables,
fn_13E1C free_pen_ground_tables, fn_13E5D place_dino_hotspot,
fn_140D1 draw_pen_overlays, fn_14177 animate_pen_records (names inferred).
Each has a 4000-case full-state fidelity test. Deviations: none.

fn_13638 left lifted and marked blocked: its inner loop waits on the BIOS
tick count ds:[0x25A]:ds:[0x258] against ds:[0x3C69] (timing busy-wait).

Open questions: may fn_13638 be cleaned with its tick wait kept exactly as is?

## 2026-12-29 — fn_13638 dialog park loop (recomp_009.c)

Cleaned fn_13638 as dialog_park_loop (inferred), with a 4000-case full-state
fidelity test. The BIOS tick wait is unchanged. Paul approved on 2026-12-29
cleaning timing waits without asking when the timing stays exactly the same;
changing any timing still needs him (playbook section 7). This resolves the
fn_13638 open question from batch 31.

Deviations: none.
Open questions: none for this function.

## Optional guided opening tutorial (port behavior)

| | |
|---|---|
| Files | src/recomp/tutorial.c, tutorial.h, tutorial_test.c; hooks in tick_walkers.c, start_day_report.c, park_tick_and_click.c, land_screen_handler.c, store_screen_handler.c, handle_object_panel_control.c, dinomart_screen_handler.c, food_shop_handler.c, reset_park_session_state.c, read_save_game.c, settings.c |
| Switch | Options row TUTORIAL, env DINO_TUTORIAL, port.cfg `tutorial`, default on |
| Test | tutorial_test |

With the tutorial on, the bank loan message at New Game is followed by
"Take the guided opening tutorial?". OK starts the guided opening: the mall
opens one shop at a time (Real Estate, General Store, Department of
Employment, Dino City, Dino Diner) and the mall speech bubble names the step.
Wrong choices are blocked with an explanation: Plains or Marsh, a second
plot, non-fence catalog tabs and fences other than Wood, staff other than a
Tour Guide and a second guide, species other than Ornithomimus and a second
dinosaur, and food other than Grass & Flowers on the Plants tab. When all
five are done the bubble reads "Park ready! Click PARK to open." and the
guide ends. Cancel skips it: every shop is open and nothing is blocked.
With TUTORIAL off, no prompt appears and the original tutorial behavior is
unchanged; every hook returns early. A new game resets the guide state to
pending; loading a save sets it inactive.

Guided picks: Desert ($500), Wood fence ($1,000), Tour Guide, Ornithomimus
($1,250, cash $2,250 after purchase), Grass & Flowers ($18).

Deviations: port behavior only; original code paths unchanged when off.

## 2026-12-29 — core helpers batch 32 (recomp_010.c)

Cleaned 11 functions: fn_1863E title_intro_click_handler, fn_1898A screen_mode_2_click_handler,
fn_18C63 park_view_intro_click_handler, fn_19158 step_title_screen, fn_19224 start_title_screen,
fn_193A8 enter_credits_screen, fn_193CE credits_click_handler, fn_193F2 fade_credits_palette,
fn_19509 run_exit_sequence, fn_19840 reset_all_object_records, fn_1A649 run_object_script_command
(names inferred). Each has a 4000-case full-state fidelity test. Deviations: none.
No timing busy-waits in this batch. fn_19224 widescreen hook and fn_19509 enhancements hook kept.
## 2026-12-29 — core helpers batch 33 (recomp_009.c)

Cleaned 8 functions: fn_14211 draw_draw_list, fn_14326 update_actor_slots,
fn_14AB3 plan_actor_path, fn_1555C init_park_actors,
fn_15615 update_park_actor_sprites, fn_15764 step_dino_ai_4a3a,
fn_15BE6 step_dino_ai_4ca2, fn_15CBF step_dino_ai_4cde (names inferred).
Also cleaned the two species handlers folded into lifted tails:
0x1590A step_dino_ai_4ab2 (Allosaurus) and 0x15E16 step_dino_ai_4d56
(Diplodocus). They were not added to the dispatch table then (947 entries). They were added later with the park-open fix; the table is now 955 entries.
Each has a 4000-case full-state fidelity test. Deviations: none.

The fn_15CBF test initially did not seed the jump table cs:0x21BE, so both
copies took the switch default. After seeding it, the test found that the
cleaned state 3 case had dropped `mov word es:[bx+0x28], dx`. Restored.
The fn_15764 and fn_1590A tests now seed their tables too.

fn_13638 was handled separately (now dialog_park_loop) and was not touched by this batch.
## 2026-12-29 — core helpers batch 36 (recomp_009.c)

Cleaned 8 functions: fn_15F9E step_dino_ai_4e0a, fn_161C8 step_dino_ai_4edc,
fn_16692 step_dino_ai_5062, fn_169B3 step_dino_ai_51e8, fn_16B49 step_dino_ai_52ba,
fn_17118 load_pens_picture, fn_17167 randomize_pen_frame_offsets,
fn_17751 clear_pen_record_marks (names inferred).
Also cleaned four species handlers folded into lifted tails:
0x160F9 step_dino_ai_4ea0 (Panaplosaurus), 0x163B8 step_dino_ai_4f72 (Saurolophus),
0x16897 step_dino_ai_5116 (Triceratops), 0x16A9A step_dino_ai_529c (Hypsilophodon).
They were not added to the dispatch table then (947 entries). They were added later with the park-open fix; the table is now 955 entries.
Each has a 4000-case full-state fidelity test. Deviations: none.

The generated species handlers first returned through an early `far_return`
without a C `return`, so the init path fell through and ran a second epilogue.
A `return;` was added after each early `far_return`.

No timing busy-waits in this batch.

## 2026-12-29 — core helpers batch 35 (recomp_012.c)

Cleaned 11 functions: fn_20319 draw_cash_caption, fn_2078E picture_view_click_handler,
fn_20817 enter_picture_view_screen, fn_20BF0 draw_report_year_buttons, fn_20E28 draw_triple_line,
fn_21A8F draw_quarterly_admission_columns, fn_21CAC draw_pen_selection_marker,
fn_228FB enter_office_screen, fn_22964 office_help_key_handler, fn_229E8 office_screen_draw_hook,
fn_22A4B plural_suffix (names inferred). Each has a 4000-case full-state fidelity test.
Deviations: none. No timing busy-waits in this batch. Giants fn_20E95 and fn_21F3B left lifted.
## 2026-12-29 — core helpers batch 34 (recomp_011.c)

Cleaned 8 functions: fn_1B1C4 mirror_object_frame_rows, fn_1B2AC
decode_object_script_command, fn_1B5D1 show_key_help_message, fn_1D1A4
draw_land_slot_border, fn_1D656 show_land_screen_help, fn_1D786
step_land_sprite_0, fn_1E556 load_panel_object_view, fn_1E6DB
update_staff_hire_icons (names inferred). Each has a 4000-case full-state
fidelity test. No timing waits in these functions. Deviations: none.

Open questions: none.

## 2026-12-29 — core helpers batch 37 (recomp_012.c)

Cleaned 13 functions: fn_23514 store_help_key_handler, fn_23AAE enter_store_screen,
fn_24532 setup_store_screen, fn_24626 reload_blueprint_picture,
fn_247FA draw_dinomart_species_picture, fn_24896 position_dinocity_banner,
fn_25019 species_has_pen_space, fn_258BB draw_centered_money_box,
fn_26197 enter_picture_text_screen, fn_261C0 picture_screen_click_handler,
fn_26290 picture_text_draw_hook_noop, fn_262A0 unreferenced_noop_hook,
fn_26319 picture_text_help_key_handler (names inferred). Each has a 4000-case
full-state fidelity test. Deviations: none. No timing busy-waits in this batch.
The jump table cs:0xFD of fn_23514 became a switch. Tails after the retf of
fn_23514 (jump table data, then fn_235BF), fn_247FA (fn_24896) and fn_262A0
(fn_262B0) are unreachable and kept only in the commented lifts. fn_262A0 has no
caller found in the EXE. Giants fn_20E95, fn_21F3B and fn_25FE2 left lifted.
## Core helpers batch 39 (recomp_014.c), 2026-12-29

Cleaned 12 functions: fn_2D2FC format_count_or_article, fn_2D34A
plural_suffix_for_name, fn_2D760 clear_species_pool, fn_2D772
add_species_to_pool, fn_2D79A take_random_species_from_pool, fn_2D808
species_pool_count, fn_2E598 end_park_session, fn_2E5C1 show_memory_error,
fn_2F041 find_heap_paragraphs, fn_2F0C3 compact_heap_far, fn_2F55B
lock_resident_handle, fn_2F576 handle_block_size (names inferred). Each has
a 4000-case full-state fidelity test. No timing waits. Deviations: none.

Open questions: none.

## 2026-12-29 — core helpers batch 38 (recomp_013.c)

Cleaned 13 functions: fn_266F3 theories_screen_enter_hook, fn_2709F picker_screen_draw_hook,
fn_2710D picker_screen_event_handler, fn_2742F evol_screen_enter_hook, fn_2744B evol_screen_draw_noop,
fn_274F1 enter_evol_screen, fn_2763E enter_ages_picture_screen, fn_2768D ages_types_draw_noop,
fn_2782A enter_types_picture_screen, fn_27879 enter_types_screen, fn_2796E enter_whatare_picture_screen,
fn_27B0F reset_auction_state, fn_27B4F clear_auction_removed_flags (names inferred).
Each has a 4000-case full-state fidelity test. Deviations: none. No timing busy-waits in this batch.
The lifted cs = SEG_2619 of the split-tail entries in segment 2742 is kept as lifted.

## 2026-12-29 — core helpers batch 40 (recomp_015.c)

Cleaned 12 functions: fn_2FB3E probe_ems_driver, fn_2FB80 init_swap_file_loader,
fn_2FB90 close_swap_file, fn_2FB9B store_block_in_swap_file, fn_2FC0D
load_block_from_swap_file, fn_2FC9C open_swap_file, fn_2FCAB
misaligned_init_xms_loader, fn_2FCF9 free_xms_block, fn_2FD04 store_block_in_xms,
fn_2FDAF load_block_from_xms, fn_2FE4B probe_xms_driver, fn_2FE69
misaligned_init_extmem_loader (names inferred). Each has a 4000-case full-state
fidelity test that compares every register, the flags and carry. Deviations: none.
No timing busy-waits in this batch. fn_2FCAB and fn_2FE69 are lifted one byte
before the real entries 0x2FCAC and 0x2FE6A that the loader descriptors name;
they are cleaned as lifted and the missing real entries are an open question.
fn_2FF5F, fn_2FF76, fn_2FFE7, fn_3007A, fn_30132 and fn_301F5 left lifted.

Open questions: the real XMS and extended-memory loader init entries 0x2FCAC and
0x2FE6A are not lifted and not in the dispatch table (see todo.md).

## 2026-12-29 — core helpers batch 42 (recomp_013.c)

Cleaned 9 functions: fn_27764 enter_ages_screen, fn_279A7 whatare_screen_click_handler,
fn_27A52 enter_whatare_screen, fn_27C6A mark_auction_species_removed, fn_27D79 draw_centered_text_lines,
fn_27E7E auction_bidding_continues, fn_28025 disable_auction_icons, fn_2994D read_save_slot_name,
fn_2C7E2 shift_ledger_entries (names inferred).
Each has a 4000-case full-state fidelity test. Deviations: none. No timing busy-waits in this batch.
The lifted body of fn_27764 runs past its retf into fn_2782A, and that of fn_279A7 into fn_27A52 and
fn_27B0F; nothing before the retf jumps there, so the cleaned bodies stop at the retf.
fn_279A7's lifted cs = SEG_2619 is kept as lifted. Comment fix: ds:0x6BED is "whatare.pic" (draw_types_page).

## Core helpers batch 41 (recomp_011.c), 2026-12-29

Cleaned the last 6 lifted functions in recomp_011.c: fn_1BDA2
update_mall_scene, fn_1F5FF food_shop_help_key_handler, fn_1FB8B
draw_food_stock_counts, fn_1FE28 place_flyby_critter, fn_201E8
start_food_shop_screen, fn_202CA show_buy_screen_help (names inferred).
Each has a 4000-case full-state fidelity test. No timing waits.
Deviations: none.

Screen constants: fn_1FE28 placement bounds 0x13A and 0xB1; fn_1BDA2 box
0xA4, 0x74, 0x19 by 7, centred on 0xB0. Recorded in todo.md, unchanged.

Open questions: none.
