# fn_0FF69 — clip_blit_rect (inferred)

Linear address 0x0FF69.

## Behavior

Far call. Arguments: far pointer to two out words [bp+6] (skip x at +0, skip y at +2, both zeroed first), x [bp+0xA], y [bp+0xC], far pointer to width [bp+0xE], far pointer to height [bp+0x12], flip flag [bp+0x16]. Clips against ds:[0xA282] top, ds:[0xA284] left, ds:[0xA286] bottom, ds:[0xA288] right with signed compares. x < left: flip != 0 shrinks *width by left - x, flip == 0 stores left - x in out+2. x + *width > right: flip != 0 stores the excess in out+2, flip == 0 shrinks *width. y < top: out+0 = top - y. y + *height > bottom: *height shrinks by the excess.

## Callers checked

No direct call in the image; dispatch table only, so everything is compared.

## Test

`src/recomp/fn_0FF69_test.c`, 4000 cases: DS 0x2000; callees and fn_031FF recording stubs. Each edge inside/outside, flip zero and nonzero, negative coordinates, width pointer aliasing out+2; both stack-check paths. All branches reachable. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Screen constants

None in this function.

## Deviations from original

none

## Name

`clip_blit_rect`, inferred from behavior. `fn_0FF69` stays as a one-line shim in `clip_blit_rect.c`.
