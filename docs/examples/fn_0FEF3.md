# fn_0FEF3 — replace_sprite_colour (inferred)

Linear address 0x0FEF3.

## Behavior

Far call. Arguments: far pointer to a sprite record [bp+6]:[bp+8], old colour byte [bp+0xA], new colour byte [bp+0xC]. Locks the handle at +0x15/+0x17 (fn_2F498), stores DX:AX at +0xF:+0xD, adds word +0x11 to word +0xD, then for SI = 0 while word +0x13 > SI (unsigned) replaces bytes equal to the old colour with the new one, and unlocks (fn_2F5A7). Record layout as in draw_sprite_clipped (fn_10606).

## Callers checked

No direct call in the image; dispatch table only, so everything is compared.

## Test

`src/recomp/fn_0FEF3_test.c`, 4000 cases: DS 0x2000; callees and fn_031FF recording stubs. Length 0 (loop skipped), matches and mismatches, offset wrapping near 0xFFFF, lock stub rewriting +0x11/+0x13 after the call; both stack-check paths. All branches reachable. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Screen constants

None in this function.

## Deviations from original

none

## Name

`replace_sprite_colour`, inferred from behavior. `fn_0FEF3` stays as a one-line shim in `replace_sprite_colour.c`.
