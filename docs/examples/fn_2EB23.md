# fn_2EB23 — read_product_pf (inferred)

Linear address 0x2EB23.

## Behavior

Far (retf), entry 2E79:0393; also reached by near calls that push CS and
0xFFFF. One far pointer argument: pf_info ss:[bp+6..8] (0x15E-byte buffer).
BP and SI saved; no locals. Stack check.

Opens product.pf at ds:0xCD10 (mode 0x8001, perm 0) via fn_050BF; returns
0 if handle == -1. Reads its 4-byte DOS file timestamp into ds:0xCD60 via
fn_016D2, then reads 0x15E bytes into pf_info via fn_05789. Closes handle
via fn_034A5; returns 0 on short read. Sets pf_info->network_ok (+0xC) to
acquire_network_use_stamp() (fn_2E89F) if pf_info->single_user (+0xA) != 0,
else 1. Returns 1.

Name inferred from behavior. fn_2EB23 is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2EB23_test.c, 4000 cases.
Far function, 1 far pointer argument (3000:1000). fn_031FF, fn_016D2,
fn_034A5 and fn_2E89F are recording stubs. fn_050BF returns 0xFFFF about
1/4 of the time; fn_05789 returns 0x015E about 2/3 of the time.
pf_info->single_user (3000:100A) is 0 half the time and nonzero otherwise.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none

## Name

read_product_pf, inferred from behavior. fn_2EB23 stays as a one-line shim in read_product_pf.c.
