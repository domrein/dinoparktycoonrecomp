# fn_1F5FF — food_shop_help_key_handler (inferred)

Linear address 0x1F5FF.

## Behavior

Far (retf), entry 1D0A:255F. One word argument ss:[bp+6]: the hovered
object id. SI saved. Stack check. Installed as the help key handler
ds:[0x97F3] = 1D0A:255F by start_food_shop_screen (fn_201E8); park_frame
calls it for key 0x35.

Picks a strings.dat help text from the hovered id: 0 gives 0x3F if the
food page ds:[0x5EE1] is 0xFFFF, else 0x45 if the food item ds:[0x5EDF]
is 0xFFFF, else 0x46; 0x71 gives 0x40; 0x72 gives 0x41; 0x73 gives 0x42;
0x74, 0x75 and 0x76 give 0x43 through jump table cs:0x25FD; 0x67 and
0x68 give 0x44; anything else gives none. If a text was chosen:
show_message_box(get_string(SI, 0, 0, 0), 0, 0, 0).

The bytes after the retf are the jump table, decoded as instructions and
followed by a fallthrough into food_purchase_affordability. They are
unreachable, as is the duplicate jmp after SI = 0x46; both stay only in
the commented lifted copy. The jump table default (dispatch on the table
word) is unreachable while the table holds its EXE contents.

## Callers checked

Installed as the help handler 1D0A:255F by start_food_shop_screen (linear 0x2028D).

## Test

src/recomp/fn_1F5FF_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The id cycles through every case of the compare tree and all four jump table entries. The jump table is poked with its EXE words. Uncovered: the jump table default and the fn_1F5FF shim.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1F5FF shim, which the test does not call, and the unreachable jump table default.

## Deviations from original

None.

## Name

food_shop_help_key_handler, inferred from behavior. fn_1F5FF stays as a one-line shim in food_shop_help_key_handler.c.
