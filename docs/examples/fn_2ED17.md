# fn_2ED17 — show_network_in_use_error (inferred)

Linear address 0x2ED17.

## Behavior

Far (retf), entry 2E79:0587. One argument: a far pointer to the
product.pf record at ss:[bp+6..bp+8]. BP saved. Stack check.

The startup error shown by verify_product_license (fn_2E79A) when the
license is single-user (pf_info +0xA) and not network-ok (+0xC):
fn_02378 is called, then fn_0527D (printf-like) prints
  ds:0x72EA "PROGRAM IS NOT AVAILABLE\n\n"
  ds:0x7307 "This product is licensed for use by a single computer\n"
  ds:0x733E "at a time.  It is currently being used by someone else\n"
  ds:0x7376 "on the network.\n\n"
  ds:0x7388 "Please try again later.\n\n"
  ds:0x73A2 "The network version of this program may be licensed\n"
  ds:0x73D7 "from MECC.  Please call MECC at %s for\n" with the far
    string at the argument pointer + 0x91,
  ds:0x73FF "details.\n\n"
and press_any_key_and_exit (fn_2EDA3, near call) waits for a key and
exits.

The lifted body continues past its retf into press_any_key_and_exit
(0x2EDA3), the routine at 0x2EDD8 and a copy of init_memory_manager
(0x2EE1A); nothing in this body reaches them. That dead tail is kept
only in the commented lifted copy.

The name show_network_in_use_error is inferred from behavior.
fn_2ED17 is a one-line shim.


Widescreen: none.

## Test

Fidelity test for show_network_in_use_error (fn_2ED17).
Far function, one far pointer argument (product.pf record). fn_031FF
(stack check), fn_02378, fn_0527D (printf-like) and fn_2EDA3
(press_any_key_and_exit) are recording stubs. The dead tail after the
retf is not part of the cleaned body, so its callees (fn_027A6,
fn_0F4FE, fn_050BF, fn_034A5, fn_2F984, fn_2F48A), dispatch_near and
dos_int21 are defined as recording stubs only so the verbatim lifted
copy links; no path reaches them.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy across
4000 cases.

Coverage: every branch of the reachable body is taken both ways (stack check fires and does not). The dead tail after the retf is unreachable.

## Deviations from original

none (unreachable tail after retf kept only in the commented lifted copy)

## Name

show_network_in_use_error, inferred from behavior. fn_2ED17 stays as a one-line shim in show_network_in_use_error.c.
