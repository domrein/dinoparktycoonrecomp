# fn_2EA5D — check_network_use_stamp (inferred)

Linear address 0x2EA5D.

## Behavior

Far, entry 2E79:02CD. No arguments. Reads the current date and time and
compares them with the 4-byte DOS stamp ds:0xCD60. Returns 1 if the stamp year
is 0 or the stamp date is not today; otherwise returns 0 if the current time
minus the stamp time (in minutes since midnight) is below 30 (unsigned), else
1. The callers refresh the stamp with write_network_use_stamp when this
returns nonzero.

Widescreen: none.

## Test

src/recomp/fn_2EA5D_test.c, 4000 cases. fn_01673 / fn_01686 fill the date and time; the stamp is built to hit year 0, same day, date mismatches and ages below and above 30 minutes. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

check_network_use_stamp, inferred from behavior. fn_2EA5D stays as a one-line shim in check_network_use_stamp.c.
