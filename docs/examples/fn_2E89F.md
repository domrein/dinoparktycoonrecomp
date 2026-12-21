# fn_2E89F — acquire_network_use_stamp (inferred)

Linear address 0x2E89F.

## Behavior

Far (retf), entry 2E79:010F; also reached by near calls that push CS and
0xFFFF. No arguments. SI saved; no BP frame. Stack check.

Checks whether this machine may run from a single-user network install:
  if default_drive_is_remote() (fn_2EA04) == 0: return 1
  ok = check_network_use_stamp() (fn_2EA5D)
  if ok != 0: write_network_use_stamp() (fn_2E927)
  return ok

The lifted body continues past its retf into the next routine (0x2E8CC),
which nothing in this body reaches. That dead tail is kept only in the
commented lifted copy.

Name inferred from behavior. fn_2E89F is kept as a one-line shim.

Widescreen: none.

## Test

src/recomp/fn_2E89F_test.c, 4000 cases.
Far function, no arguments. fn_031FF, fn_2E927 (and dead-tail symbols)
are recording stubs. fn_2EA04 and fn_2EA5D return 0 half the time and
nonzero otherwise.
The stack is at 8000:F000. Full CPU (including flags), full memory image
and event logs compared against a verbatim lifted copy across 4000 cases.

## Deviations from original

none (unreachable tail after retf kept only in the commented lifted copy)

## Name

acquire_network_use_stamp, inferred from behavior. fn_2E89F stays as a one-line shim in acquire_network_use_stamp.c.
