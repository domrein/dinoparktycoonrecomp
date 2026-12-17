# fn_1BA8F (linear 0x1BA8F)

Cleaned body of the per-day routine that resets the day flags, picks a report message type from the park state, places the report panel and starts its clip, then sets the day/night flag from the clock and copies a palette entry by day. The name start_day_report is inferred from behavior. fn_1BA8F stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 60 (ledger order 734, depth 12, categories A and C): it calls set_plane_stride(0x140) (the 320 screen width) and places panels with fixed x/y (0xC8 here is the x of the type-6 panel, not the screen height; 0xB4 picks the side).

## Behavior

Far, no arguments; returns AX = 0. Stack check through fn_031FF. See the header comment in start_day_report.c for the eight steps; every condition and constant is kept as in the image.

## Callers checked

- No direct call sites in the lift; reached through the dispatch table entry 0x1BA8F. The test compares every register, flag and memory byte.

## Test

src/recomp/fn_1BA8F_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and eleven callees stubbed. Compared: every CPU field, the whole memory image (all DGROUP writes, the panel record) and the event log.

## Deviations from original

None.

## Name

start_day_report, inferred from behavior: chooses one of seven report messages (or none) and shows it in a panel with a voice clip, then sets day/night (9..20 h). DG_REPORT_TYPE (0x584E) and DG_DAYTIME (0x5848) are inferred names.

## Open questions

- What the seven message types say (and the record tables at 0x438E, 0x6F88, 0x6F94/0x6F9A) is not traced.
- The panel x values (0xC8, centre of a rect, side split at 0xB4) are screen-space positions; a widescreen layout may want them offset, which is a layout (category D) decision, not a constant swap.
