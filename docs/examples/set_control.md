# Host re-check: set_control (linear 0x13712)

The body in `src/recomp/dialog.c`. This is the playbook's host re-check
(decision 4), not a new rewrite. The body has been host C since `b14e380`.
The fidelity test is `src/recomp/set_control_test.c`, in `make test`.

The symbol is already `set_control`. The dispatch entry points at it.
There is no `fn_13712` shim.

## Oracle

The lifted function in `b14e380^:src/recomp/gen/recomp_009.c`, copied
verbatim into the test (only the function name differs). The image
prologue at linear `0x13712` is that routine: `55 8B EC 83 EC 08 56`
(`push bp`, `mov bp, sp`, `sub sp, 8`, `push si`).

Far call. On entry SP addresses the return IP. Arguments, which match
`[bp+6]` after `push bp`:

| Slot | Meaning |
|---|---|
| sp+4 | control id |
| sp+6 | value low |
| sp+8 | value high |

`retf` adds 4 to SP. The caller drops the six argument bytes.

`fn_1273E` turns the id into a control index. `0xFFFF` means the id is
not in this dialog: AX:DX comes back 0. Otherwise the control record is
`index * 0x16 + 0xE` bytes into the dialog far pointer at `ds:0xA2D6`
(`DG_DIALOG`). The record's first word is the type. The handler is the
far pointer at `ds:[type * 4 + 0x42A8]` (`DG_CTRLS`). It is called with
message `0x35` and the value dword, and its AX:DX is the result.

### Function boundary

The lifted function does not stop at its `retf`. The next bytes are
another routine (`push si`, a stack check, calls through `fn_2EF2B`),
and the lifter kept them until `fn_13780`. The `retf` returns, so that
tail never runs. The test keeps the tail and fails if a callee in it is
reached. The host ends at the `retf`.

## Callers checked

Thirteen direct calls. Eight are in `fn_0CFCC` (`recomp_007.c`) and five
are in `fn_2954F` (`recomp_013.c`). Every one is followed by `add sp, 6`.
None of them reads AX, DX, or the flags. The next use of a register is a
fresh load, a compare against a DGROUP byte, or a jump. SI, DI, BP, and
DS belong to the caller and both sides return them. The address is also
the dispatch-table entry, so the handler's AX:DX is compared too.

## What the test compares

AX, DX, BX, CX, SI, DI, BP, SP, CS, DS, ES, SS, and the flags except
auxiliary carry. The handler's segment and offset, the five words it
reads off the stack (control offset, dialog segment, message `0x35`,
value low, value high), and the flags it sees except auxiliary carry.
The dialog segment, DGROUP, and the stack window around the frame.
`fn_1273E` and the stack-check call `fn_031FF` are stubs shared by both
sides. A return IP of 0 or `0xFFFF` does not dispatch.

## Results

`set_control fidelity: 90 cases, af-dev 45, failures 0`.

The control address, the handler pointer, the handler's arguments, and
AX:DX match. A missing id returns 0. SP is entry+4. SI, DI, BP, DS, ES,
and SS match, including ES left pointing at the dialog on a hit. The
stack check runs from the same comparison with `ds:0x3DE4`. An index of
`0x8000` keeps the low 16 bits of `index * 0x16`, which is what the
lift's `imul` uses after it overwrites DX with the dialog segment.

## Deviations from original

1. **Auxiliary carry is not updated.** The lift's `add bx, ax`,
   `add bx, 0xE`, and `cmp si, 0xFFFF` leave AF set, and `shl bx, cl`
   does not clear it, so the handler and the not-found return see that
   bit. The host computes the record address in C and tests the index
   with a C comparison, so AF stays whatever the previous flag
   instruction wrote. 45 cases. Every caller replaces the flags with
   `add sp, 6`. An 8086 has no jump on AF, and `dialog.c` has no
   `DAA`, `DAS`, `AAA`, `AAS`, or `LAHF`. CF and OF from the shift,
   which the handler can branch on, match.
