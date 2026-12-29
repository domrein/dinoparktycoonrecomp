# fn_1E6DB — update_staff_hire_icons (inferred)

Linear address 0x1E6DB.

## Behavior

Far, entry 1D0A:163B, called by draw_staff_hire_summary (fn_1E74D) with
push cs / near call. No arguments. Locals: saved ds:[0x3C5C] at [bp-2].
SI is saved. Stack check.

Save ds:[0x3C5C]; if DG_SCROLL ds:[0x3DEE] == 0, set ds:[0x3C5C] to 1.
count = saved staff ds:0xB9F6[ds:[0x5C2C]] (selected staff type).
set_icon_state(0xD, count < 99) (fn_0BF31). Re-read count.
set_icon_state(0xE, count != 0). Restore ds:[0x3C5C].

## Caller checked

draw_staff_hire_summary, near call at linear 0x1E900.

## Test

src/recomp/fn_1E6DB_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The fn_0BF31 stub mutates ds:[0x5C2C] and ds:[0x3C5C], so the re-read
of the count and the restore are exercised.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1E6DB shim, which the test does not call.

## Deviations from original

None.

## Name

update_staff_hire_icons, inferred from behavior. fn_1E6DB stays as a
one-line shim in update_staff_hire_icons.c.
