# fn_235BF — draw_store_building_counts (inferred)

Linear address 0x235BF.

## Behavior

Far, entry 202C:330F. No arguments. Frame of 4 bytes: hotspot record far
pointer [bp-0x4]/[bp-0x2]. SI (building index) saved. Called from the
store screen (store_screen_handler, refresh_store_tab,
blink_store_selection) for the buildings tab.

For building i = 0..3, if saved count ds:0xB914[i] != 0:
  record = find_object_by_id(0xCD + i)
  n = count < 3 (signed) ? count : 3
  draw_shape_clipped(3 * i + n + 3, 2, record.x + 2, record.y + 2, 0)
  mark_all_dirty_tiles()
  if count == 3:
    record enabled word (+0xE) = 0
    if selected building ds:[0x6860] == i: ds:[0x6860] = -1

Name inferred from behavior. fn_235BF is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_235BF_test.c, 4000 cases.
No arguments. fn_031FF, draw_shape_clipped fn_10224 and
mark_all_dirty_tiles fn_0C2EF are recording stubs. find_object_by_id
fn_0BACC is a recording stub returning 3000:1000 + 0x20 * (id - 0xCD).
The saved building counts ds:0xB914[0..3] are 0, 1, 2, 3, 4 or random;
the selected building ds:[0x6860] is -1..3 mostly, sometimes any word.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

draw_store_building_counts, inferred from behavior. fn_235BF stays as a one-line shim in draw_store_building_counts.c.
