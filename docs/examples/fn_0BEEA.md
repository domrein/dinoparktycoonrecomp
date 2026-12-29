# fn_0BEEA — enable_dragged_icons (inferred)

Linear address 0x0BEEA.

## Behavior

Far, no arguments. For each of the ds:[0x3C56] 10-byte icon records at ds:0x9139 whose state word (+4) is 2, calls set_icon_state fn_0BF31(id, 1). The count is re-read every iteration. Called from run_dialog before a dialog opens.

## Test

`src/recomp/fn_0BEEA_test.c`, 4000 cases: DS 0x2000; fn_0BF31 and fn_031FF recording stubs; count 0..8 or 0xFFFF; states 2 or random; fn_0BF31 sometimes changes ds:[0x3C56] and record states re-read by later iterations; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`enable_dragged_icons`, inferred from behavior. `fn_0BEEA` stays as a one-line shim in `enable_dragged_icons.c`.
