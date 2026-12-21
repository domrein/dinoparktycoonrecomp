# fn_1FCA3 — setup_critter_screen (inferred)

Linear address 0x1FCA3.

## Behavior

Far, entry 1D0A:2C03. SI is saved. Sets up the critter/flyby screen.

  - ds:[0x3C69] = 1, ds:[0x5EDF] = 0xFFFF; calls fn_0BB0B;
  - registers the ds:[0x5C2A] hotspot records at ds:0x5BA4 (stride
    0x10) with fn_0B977;
  - fn_0BCB4(1, 4, 2, -1); disables hotspots 0x76, 0x75, 0x74, 0x68
    and 0x67 with fn_0BA53; refresh_selection_panel;
  - reads the brush start; if that fails, ds:[0x5C2E] = 0 and
    fn_0BF31(2, 0);
  - fn_08F75; loads "sploit22.abt" (ds:0x6105) into ds:0xBA54 and
    "beezd.abt" (ds:0x6157) into ds:0xBA50; ds:[0xBA92] = the +0xA word
    of the beezd resource;
  - ds:[0x5EDD] = random 1..100; ds:[0x5EE7] = 0; ds:[0xBA90] = 0;
    returns 0.

The lifted body continues after the retf with more routines (the
flyby critter placement and movement, which hold the SCREEN_W /
SCREEN_H wrap). None of them is reached from this entry: the retf
always returns, no jump in the body goes there, and the executable
has no near call, jump or relocated far pointer to 0x1FCA4..0x1FE27.
They are kept unchanged in the commented lifted copy below.

The name setup_critter_screen is inferred from behavior. fn_1FCA3 is
a one-line shim.

## Test

src/recomp/fn_1FCA3_test.c, 4000 cases. Stubs fn_031FF (stack check) and the callees with recording stubs. ds:[0x5C2A] (hotspot count) is 0..12. fn_04F90 returns 0 or nonzero. fn_08C5A returns a pointer to 4500:0100. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

The lifted body continues after its retf with more routines (flyby critter placement/movement, including the SCREEN_W/SCREEN_H wrap). They are unreachable from this entry: the retf always returns, no jump in the body reaches them, and the executable has no near call, jump or relocated far pointer into 0x1FCA4..0x1FE27. They are kept unchanged in the commented lifted copy; the cleaned body ends at the retf.

## Name

setup_critter_screen, inferred from behavior. fn_1FCA3 stays as a one-line shim in setup_critter_screen.c.
