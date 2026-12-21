# fn_0EC2D — load_source_palette (inferred)

Linear address 0x0EC2D.

## Behavior

* load_source_palette.c - cleaned body of fn_0EC2D (linear 0x0EC2D).

Far, entry 0D88:13AD. One far pointer argument ss:[bp+6]:[bp+8].
No saved registers, no locals. Stack check.

Copies a 0x300-byte (256 * RGB) palette from the far argument into the
source palette buffer ds:0x9ABF via memcpy (fn_04FB8), then zeroes the
first entry (3 bytes at ds:0x9ABF) via memset (fn_05000).

The name load_source_palette is inferred from behavior. fn_0EC2D is a
one-line shim.

src/recomp/fn_0EC2D_test.c runs a verbatim lifted copy beside this body.

## Test

* Fidelity test for load_source_palette (fn_0EC2D).
Far routine, one far pointer argument (off, seg). fn_031FF (stack check),
fn_04FB8 (memcpy) and fn_05000 (memset) are recording stubs. Random far
pointer argument, random ds:[0x3DE4] (0 on a quarter of cases else 0xFFFF),
stack at 8000:F000. Full CPU (including flags), full memory image and
event logs compared against the verbatim lifted copy.

## Deviations from original

none

## Name

load_source_palette, inferred from behavior. fn_0EC2D stays as a one-line shim in load_source_palette.c.
