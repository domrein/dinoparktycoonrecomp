# fn_1B5D1 — show_key_help_message (inferred)

Linear address 0x1B5D1.

## Behavior

Far, entry 1B5D:0001. One word argument: key / control id [bp+6]. SI (the
string index) is saved. Stack check.

- 0x64 -> 0x0F, 0x65 -> 0x10, 0x66 -> 0x11
- 0x67 -> 0x12, 0x68 -> 0x13, 0x69 -> 0x14, 0x6A -> 0x18
- 1 -> 0x15, 3 -> 0x16, 0x0B -> 0x17
- otherwise SI = 0xFFFF

Ids 0x67..0x6A go through the jump table cs:0x9F. That jump was rewritten
as a switch on BX by the earlier fix "Keep fn_1B5D1's key jump inside the
function so its frame is released" (todo.md), and the switch is kept as is.
If a string was chosen, show_message_box(get_string(SI, 0, 0, 0), 0, 0, 0)
is called (fn_195ED, fn_13336).

The bytes after the retf are the jump table; they are unreachable and stay
in the lifted comment.

## Caller checked

No direct call, jump or stored far pointer to this entry was found in
DINOPARK.EXE. It is in the dispatch table.

## Test

src/recomp/fn_1B5D1_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. Ids cover the compare tree and every table entry. fn_195ED and
fn_13336 are recording stubs.

Coverage (llvm-cov): every executable line of the cleaned body except the
switch default and the fn_1B5D1 shim. The default is unreachable: BX is
id - 0x67, and the ja check before the jump only lets 0, 2, 4 and 6 reach
it.

## Deviations from original

None.

## Name

show_key_help_message, inferred from behavior. fn_1B5D1 stays as a one-line
shim in show_key_help_message.c.
