# fn_0B2D4 — init_view_entry (inferred)

Linear address 0x0B2D4.

## Behavior

Near, 0B29:0044, called by run_view_event_loop on view entry. ds:[0x91CF] = rand() % 500 + 1; byte ds:[0x4292] = 0; clear_dirty_map(ds:[0x4292]); clear_dirty_map(ds:[0x4292] == 0); memset(ds:0xA8B8, 0, 0x40); calls the screen enter hook [ds:0x97EF].

## Test

`src/recomp/fn_0B2D4_test.c`, 4000 cases: DS 0x2000; fn_01B4D, clear_dirty_map, fn_05000 and fn_031FF are recording stubs; the clear_dirty_map stub sometimes rewrites ds:[0x4292] so the re-read byte is exercised changed and unchanged; stack check both ways. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`init_view_entry`, inferred from behavior. `fn_0B2D4` stays as a one-line shim in `init_view_entry.c`.
