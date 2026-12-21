# fn_195ED — get_string (inferred)

Linear address 0x195ED.

## Behavior

Far, entry 195E:000D. One word argument: string number at ss:[bp+6].

Reads string n from "strings.dat": open (fn_196CF), seek to index n * 4
(fn_19801), read the 4-byte offset (fn_19767), seek there, read up to 0x100
bytes (fn_040BC) into the buffer far ds:[0xA27A]; if the last byte is '\n'
replace it by 0; close_file; return DX:AX = buffer far ds:[0xA27A].

## Test

src/recomp/fn_195ED_test.c, 4000 cases. All callees are recording stubs;
fn_05EE3 returns 0..0x100. The buffer is 3000:0100. The stack is at
8000:F000. Full CPU (including flags), full memory image and event logs
compared against a verbatim lifted copy.

## Deviations from original

none

## Name

get_string, inferred from behavior. fn_195ED stays as a one-line shim in get_string.c.
