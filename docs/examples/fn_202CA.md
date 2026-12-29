# fn_202CA — show_buy_screen_help (inferred)

Linear address 0x202CA.

## Behavior

Far (retf), entry 1D0A:322A. One word argument ss:[bp+6]. Frame of 4
bytes. Stack check.

If the argument is 0, the pointer is ds:0x644C, "This screen lets you
see all of the things you can buy for your park at once"; otherwise 0:0.
If the pointer is not 0:0: show_message_box(pointer, 0, 0, 0).

The lifted body continues after the retf with draw_cash_caption
(fn_20319), cleaned in its own file. That tail is unreachable and stays
only in the commented lifted copy.

## Callers checked

None found in DINOPARK.EXE: no near or far call and no relocated far pointer targets 0x202CA. It is in the dispatch table.

## Test

src/recomp/fn_202CA_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The argument is 0 in half the cases. Uncovered: the fn_202CA shim only.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_202CA shim, which the test does not call.

## Deviations from original

None.

## Name

show_buy_screen_help, inferred from behavior. fn_202CA stays as a one-line shim in show_buy_screen_help.c.
