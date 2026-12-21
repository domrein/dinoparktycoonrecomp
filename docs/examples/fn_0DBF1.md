# fn_0DBF1 — select_view_level (inferred)

Linear address 0x0DBF1.

## Behavior

Far (retf), entry 0D88:0371; also reached by near calls that push CS and 0xFFFF. Argument: view level ss:[bp+6]. Stack check.

Makes a view level current. If it equals ds:[0x3F62] nothing changes; otherwise ds:[0x3F62] = level, DG_FONT (far ds:[0x97F9]) = ds:0x057C + ds:0xA204[level] * 0x19, and far ds:[0x91D1] = ds:0xA8F8 + ds:0xA1AA[level] * 0xEA.

Widescreen: none.

## Test

src/recomp/fn_0DBF1_test.c, 4000 cases. fn_031FF is a recording stub. Level equals the current level, 0..7, negative or random; index tables small or random. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

select_view_level, inferred from behavior. fn_0DBF1 stays as a one-line shim in select_view_level.c.
