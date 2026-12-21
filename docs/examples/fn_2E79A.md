# fn_2E79A — verify_product_license (inferred)

Linear address 0x2E79A.

## Behavior

Far (retf), entry 2E79:000A. Four arguments: product_id_lo ss:[bp+6],
product_id_hi ss:[bp+8], exit_on_error ss:[bp+0xA] (loaded into SI),
pf_info far pointer ss:[bp+0xC..0xE]. BP and SI saved; no locals.
Stack check.

Validates the MECC "product.pf" license file at ds:0xCD10:
  1. access(ds:0xCD10, 0) == 0 and read_product_pf(pf_info) != 0;
     else show_disk_damaged_error (fn_2EC25) if exit_on_error != 0, else return 0.
  2. If pf_info->check_name (+0x4) != 0 and far_strlen_or_zero(pf_info+0xBA) == 0:
     show_bad_duplication_error (fn_2EC83) if exit_on_error != 0, else return 0.
  3. If (product_id_lo | product_id_hi) != 0 and
     (pf_info->id_hi != product_id_hi || pf_info->id_lo != product_id_lo):
     show_bad_duplication_error (fn_2EC83) if exit_on_error != 0, else return 0.
  4. If pf_info->is_demo (+0x6) != 0:
     if pf_info->demo_uses (+0xE) != 0: decrement and write_product_pf(pf_info) (fn_2EBB5);
     else show_demo_expired_error (fn_2ECCD) if exit_on_error != 0, else return 0.
  5. If pf_info->single_user (+0xA) != 0 and pf_info->network_ok (+0xC) == 0:
     fn_2ED17(pf_info) if exit_on_error != 0, else return 0.
  6. Return 1.

The lifted body continues past its retf into the following two routines
(0x2E89F and 0x2E8CC), which nothing in this body reaches. That dead tail
is kept only in the commented lifted copy.

Name inferred from behavior. fn_2E79A is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2E79A_test.c, 4000 cases.
Far function, 5 word args (product_id_lo, product_id_hi, exit_on_error,
pf_off, pf_seg). pf_info at 3000:1000 is populated with varied flags,
IDs, and demo counters. fn_031FF, fn_2EC25, fn_2EC83, fn_2EBB5, fn_2ECCD,
fn_2ED17 (and dead-tail symbols) are recording stubs; fn_033BB, fn_2EB23
and fn_05EE3 return 0/nonzero with biased distributions to cover all
branches.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none (unreachable tail after retf kept only in the commented lifted copy)

## Name

verify_product_license, inferred from behavior. fn_2E79A stays as a one-line shim in verify_product_license.c.
