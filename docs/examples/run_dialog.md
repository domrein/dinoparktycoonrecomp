# Host re-check: run_dialog (linear 0x129CD)

The body in `src/recomp/dialog.c`. This is the playbook's host re-check
(decision 4), not a new rewrite. The body has been host C since `8e6e77b`.
The fidelity test is `src/recomp/run_dialog_test.c`, in `make test`.

The symbol is already `run_dialog`. The dispatch entry points at it.
There is no `fn_129CD` shim.

## Oracle

The lifted function in `8e6e77b^:src/recomp/gen/recomp_008.c`, copied
verbatim into the test (only the function name differs). The image
prologue at linear `0x129CD` (file offset `0x171CD`) is that routine:
`55 8B EC 83 EC 10 56 57` (`push bp`, `mov bp, sp`, `sub sp, 0x10`,
`push si`, `push di`). The next split is `fn_12D38`. The `retf`
returns, so nothing past it runs.

Far call. On entry SP addresses the return IP. Arguments, which match
`[bp+6]` after `push bp`:

| Slot | Meaning |
|---|---|
| sp+4 | dialog offset |
| sp+6 | dialog segment |

`retf` adds 4 to SP. The caller drops those four argument bytes.

A call that arrives while `ds:DG_IN_DIALOG` is already set returns AX 0
and leaves that word set. Otherwise the body paints the dialog, sends
message `0x32` to each control, sends the same message to the callback
with id `0xFFFF`, and calls `fn_13638`. That callee runs the park until
a control sets `ds:DG_RESULT`. AX on the way out is that word.

The dialog record is count, a title far pointer, then x, y, width, and
height. Controls start at byte `0xE`, stride `0x16`.

The mark glyph is `(int16_t)ax % 11 + 0x3F` on the host and `cwd` /
`idiv` with BX 11 on the lift. They agree, including a negative
dividend and `0x8000`. Glyph `0x41` is rewritten to `0x42` on both
sides. The shade byte at `ds:0x4292` turns 0 into 1 and any other value
into 0 on both sides.

## Callers checked

Four call sites. Each pushes a far pointer to a dialog record, calls,
then `add sp, 4`, and reads AX:

- `fn_0D1FE` (the escape menu) in `recomp_007.c` stores AX in SI and
  compares it with `0x64`, `0x65`, and `0x66`.
- `fn_130A0` in `recomp_008.c` stores AX at `bp-0xC` and returns.
- `fn_13336` in `recomp_008.c` stores AX at `ds:0x42A6` (`DG_RESULT`)
  and returns.
- `fn_29A05` in `recomp_013.c` stores AX in DI and tests it with
  `or di, di`.

None of them reads DX, BX, CX, ES, or the flags `run_dialog` left.
`add sp, 4` replaces the flags before the next flag test. The address
is also the dispatch-table entry. A return IP of 0 or `0xFFFF` does not
dispatch.

## What the test compares

AX and DX, SI, DI, BP, SP, CS, DS, and SS. The dialog segment, the font
segment, the mark record, the title segment, and DGROUP. The four
argument bytes the caller still owns. The sequence of callees, the
handler far pointer, and the words those callees read.

`fn_13638` is one call. The park wait lives inside that callee, so the
stub writes `ds:DG_RESULT` and returns, and both sides load AX from
that word. `fn_12F32` returns AX `0xAB00`, so a leftover AH shows up.
`fn_10FD9` returns the title width. `fn_01B4D` returns the random
value. Other callees return a nonzero AX:DX that the body does not
keep, except DX from `fn_06939`, which is still in DX when the function
returns. The reentry path leaves the entry DX.

BX and CX are scratch. The lift uses them for the dialog pointer and
the font, and no caller above reads them before its next load.

ES and the flags are recorded and not required to match. The test
requires each of those differences to show up, and requires the flag
difference to be auxiliary carry alone.

## Results

`run_dialog fidelity: 57 cases, hi-dev 13, es-diff 14, af-dev 9, failures 0`.

AX is 0 on the reentry path and `DG_RESULT` otherwise. SP is entry+4.
SI, DI, BP, and DS come back. CS is `SEG_10AE`. The dialog record, the
installed far pointers, the shade byte, `DG_IN_DIALOG`, `DG_RESULT`,
`DG_PAINTING`, and the per-control scan word match. The stack check
runs from the same comparison with `ds:0x3DE4`.

## Deviations from original

1. **The title argument keeps only its low byte.** When the dialog has
   a title, the lift does `mov al, 0` and pushes AX before `fn_10FD9`,
   while AX is still `fn_12F32`'s return. `add sp, 4` drops the title
   pointer and leaves that word. It is the last argument of the later
   `fn_1101A` call. The host pushes 0. `fn_1101A` loads it with
   `mov al, byte [bp+0x10]` and forwards the byte. 13 cases. The low
   byte is 0 on both sides. A dialog with no title, and the reentry
   return, never take this path.

2. **ES stays as the host left it when the control loop does not run.**
   The lift's `les` of the dialog runs before the count compare, and
   the mark draw loads the font into ES. The host reads those through
   the frame and through `ds:DG_FONT`. `paint_controls` sets ES to the
   dialog segment when the loop runs, so the two sides agree once a
   control is painted. 14 cases. Every caller returns or reloads ES
   before using it.

3. **Auxiliary carry is left as the host wrote it.** `flags_logic16`,
   which the lift uses for `xor` and `or`, does not write AF. The
   host's early tests are C comparisons, so AF stays whatever the stack
   check or an earlier `add` left. 9 cases, and AF (`0x10`) is the only
   flag bit that differs. Every caller replaces the flags with
   `add sp, 4`.
