# Host re-check: checkbox (linear 0x115FC)

The body in `src/recomp/dialog.c`. This is the playbook's host re-check
(decision 4), not a new rewrite. The body has been host C since `84ae21e`.
The fidelity test is `src/recomp/checkbox_test.c`, in `make test`.

The symbol is already `checkbox`. The dispatch entry points at it.
There is no `fn_115FC` shim.

## Oracle

The lifted function in `84ae21e^:src/recomp/gen/recomp_008.c`, copied
verbatim into the test (only the function name differs). The image
prologue at linear `0x115FC` is that routine: `55 8B EC 56 57`
(`push bp`, `mov bp, sp`, `push si`, `push di`). The next split is
`fn_11856`. The `retf` returns, so nothing past it runs.

Far call. On entry SP addresses the return IP. Arguments, which match
`[bp+6]` after `push bp`:

| Slot | Meaning |
|---|---|
| sp+4 | control offset |
| sp+6 | control segment |
| sp+8 | message |
| sp+10 | value low |
| sp+12 | value high |

`retf` adds 4 to SP. The caller drops the ten argument bytes.

Message 3 forwards the value and the control id to `fn_127BB`.
Message `0x32` sizes the label, records the hit rectangle through
`fn_0B977`, and paints. Message `0x35` paints only. Any other message
returns. The glyph is `0x4B` when the value dword is zero and `0x4C`
otherwise. The low two bits of the flags word place the label: 0 over
the box, 1 to its left, 2 and 3 at the control's x and y.

## Callers checked

The handler table at `ds:DG_CTRLS` (`0x42A8`) is how this function
runs. Two call sites load that far pointer:

- `set_control` in `dialog.c` passes message `0x35`, then `add sp, 0xA`,
  and stores AX:DX. Its thirteen callers (`fn_0CFCC` in `recomp_007.c`,
  `fn_2954F` in `recomp_013.c`) each `add sp, 6` and then load a fresh
  register or return.
- `fn_135BA` in `recomp_008.c` is the same call with the message the
  caller pushed. It `add sp, 0xA` and stores AX:DX. Each of its callers
  then `add sp, 8`. The ones that continue reload ES with `les` or
  return without reading BX, CX, or ES.
- `run_dialog`'s paint loop in `dialog.c` passes message `0x32`, does
  `add sp, 0xA`, and increments its own SI. The lifted loop
  (`8e6e77b^:recomp_008.c`) does the same `add` and then `inc si`.

The address is also the dispatch-table entry. A return IP of 0 or
`0xFFFF` does not dispatch.

## What the test compares

AX and DX (both 0), SI, DI, BP, SP, CS, DS, and SS. The control
record, the font segment, the label segment, and DGROUP. The five
argument words the caller still owns. The sequence of callees and the
words they read. `fn_10FD9` returns the label width, `fn_10F4A` the
line size, and `fn_0DC3F` a value whose high byte is set, so a leftover
AH shows up. Other callees return a nonzero AX that the body does not
keep.

BX and CX are scratch. The lift uses them for the control pointer and
the font, and no caller above reads them before its next load.

## Results

`checkbox fidelity: 82 cases, hi-dev 47, es-diff 82, af-dev 8, failures 0`.

The control's width and height, the hit rectangle, the glyph id, and
AX:DX match. SP is entry+4. SI, DI, BP, and DS come back. The stack
check runs from the same comparison with `ds:0x3DE4`.

## Deviations from original

1. **Two argument words keep only the low byte.** Before `fn_0FA1E`
   the lift does `mov al, 0xF5` and pushes AX, so AH is whatever
   `fn_0DC3F` returned. Before `fn_1101A` it does `mov al, 0` and
   pushes AX, so AH is the leftover of the line size. The host pushes
   `0x00F5` and `0`. `fn_0FA1E` loads the color with `mov al, byte
   [bp+0x10]`. `fn_1101A` loads that word with `mov al, byte [bp+0x10]`
   and forwards the byte. The mode byte pushed to `fn_0FA1E` is
   cleared with `mov ah, 0` on both sides. 47 cases. The low bytes, the
   glyph, and the hit rectangle match.

2. **ES is not reloaded.** The lift's `les` leaves ES at the control
   segment, or at the font after it reads the check glyph. The host
   addresses those through the frame and through `ds:DG_FONT`, and
   leaves ES as it was. 82 cases. `set_control` sets ES from the dialog
   before the call and does not read it after. `fn_135BA`'s callers
   and `run_dialog` each `les` or return before using ES.

3. **Auxiliary carry is not updated.** Both sides finish with
   `xor ax, ax`, and `flags_logic16` does not write AF. The lift's last
   `cmp` does. The host's message tests are C comparisons, so AF stays
   whatever the stack check or an earlier `add` left. 8 cases, and AF
   (`0x10`) is the only flag bit that differs. Every caller replaces
   the flags with `add sp, 0xA`.
