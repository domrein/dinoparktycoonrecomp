# fn_2EBB5 — write_product_pf (inferred)

Linear address 0x2EBB5.

## Behavior

Far (retf), entry 2E79:0425; also reached by near calls that push CS and
0xFFFF. One far pointer argument: pf_info ss:[bp+6..8] (0x15E-byte buffer).
BP and SI saved; no locals. Stack check.

If pf_info->writable (+0x8) == 0, returns 0. Opens ds:0xCD10 with mode
0x8004 via fn_050BF; returns 0 if handle == -1. Writes 0x15E bytes from
pf_info via fn_068C1, closes handle via fn_034A5, and returns 1 if 0x15E
bytes were written or 0 otherwise.

The lifted body continues past its retf into the three following error
routines (0x2EC25, 0x2EC83, 0x2ECCD), which nothing in this body reaches.
That dead tail is kept only in the commented lifted copy.

Name inferred from behavior. fn_2EBB5 is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2EBB5_test.c, 4000 cases.
Far function, 1 far pointer argument (3000:1000). fn_031FF, fn_034A5 (and
dead-tail symbols) are recording stubs. pf_info->writable (3000:1008) is
0 about 1/4 of the time; fn_050BF returns 0xFFFF about 1/4 of the time;
fn_068C1 returns 0x015E about 2/3 of the time.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none (unreachable tail after retf kept only in the commented lifted copy)

## Name

write_product_pf, inferred from behavior. fn_2EBB5 stays as a one-line shim in write_product_pf.c.
