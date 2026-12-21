# fn_181AB — save_top_ten (inferred)

Linear address 0x181AB.

## Behavior

Far routine (`13C5:455B`), argument `table` (`ss:[bp+6]:[bp+8]`). Calls `check_save_path(2)` (`fn_0CCD7`), opens `"topten.dat"` (`ds:0x56C4`) in mode `ds:0x56CF` (`"wb"`) via `open_file` (`fn_196CF`), calls `fatal_exit` (`fn_0F4FE`) with `ds:0x56D3` on NULL, writes 250 (`0xFA`) bytes via `write_file` (`fn_197AD`), closes via `close_file` (`fn_1972E`), and calls `check_save_path(1)`.

## Test

`src/recomp/fn_181AB_test.c`, 4000 cases. Random table far pointers. The `fn_196CF` (`open_file`) stub returns NULL (`AX=0, DX=0`) on a quarter of cases so the `fatal_exit` branch is exercised. `ds:[0x3DE4]` is `0` on a quarter of the cases else `0xFFFF`. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

save_top_ten, inferred from behavior. fn_181AB stays as a one-line shim in save_top_ten.c.
