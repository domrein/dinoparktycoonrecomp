# fn_247FA — draw_dinomart_species_picture (inferred)

Linear address 0x247FA.

## Behavior

Far, entry 234B:134A. One word argument ss:[bp+6]: species. Frame of
0xA bytes: record far pointer [bp-4], font record far pointer [bp-8],
y [bp-0xA]. SI (species) and DI (x) saved. Stack check.

Called from setup_dinomart_screen for each species with byte
ds:0xBB24[si] == 0, and from animate_dinomart_scene at step 0xE.

  record = find_object_by_id(0x64 + species)
  font record = DG_FONT + 0x190 (record 0x10)
  x = record.x + 8; y = record.y + 9
  draw_shape_clipped(0x10, 2, x, y, 0)
  mark_dirty_rect_both(x, y, font record width, font record height)
  update_hotspot(0x64 + species, -1, -1, 0)

The routine after the retf is fn_24896 (its own entry); it cannot run
from here and stays only in the commented lift.

Name inferred from behavior. fn_247FA is a one-line shim.

src/recomp/fn_247FA_test.c runs a verbatim lifted copy beside this body.

Widescreen: none changed. See todo.md for any recorded constants.

## Callers checked

- setup_dinomart_screen calls it for each species with byte ds:0xBB24[si] == 0; animate_dinomart_scene calls it at step 0xE. Reached indirectly or through the shim, so the test compares the full exit state.

## Test

src/recomp/fn_247FA_test.c: 4000 cases, stack at 8000:F000, full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy. Callees are recording stubs; stubs of callees whose globals are re-read afterwards rewrite those globals on some cases.

Coverage (llvm-cov line counts): Stack check both ways; single path. The tail after the retf is fn_24896 and is unreachable. The address shim is not called by the test.

## Deviations from original

none

## Name

draw_dinomart_species_picture, inferred from behavior. fn_247FA stays as a one-line shim in draw_dinomart_species_picture.c.
