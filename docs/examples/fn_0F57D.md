# fn_0F57D — blackout_palette (inferred)

Linear address 0x0F57D.

## Behavior

Far, entry 0F0B:04CD. No arguments. BP saved; 0x300 bytes of locals: a palette buffer at [bp-0x300]. Stack check.

Turns the screen black at once, unless it already is:
- if byte ds:[0x3DF2] (faded flag) == 0:
  - memset(ss:bp-0x300, 0, 0x300) (fn_05000);
  - set palette slot ds:[0xA2AA](ss:bp-0x300, 0, 0xFF);
  - byte ds:[0x3DF2] = 1.

The name blackout_palette is inferred from behavior. fn_0F57D is a one-line shim.

Widescreen: none. No 320/200/4:3 constants (0x300 is the palette size, 0xFF the last colour index).

## Callers checked

- fade_out_palette.c (fn_0F5C8): near call 0xFFB5, when the palette colour count is not 0x100.
- show_fatal_error.c and play_mecc_card.c: far calls 0F0B:04CD (linear 0x0EB92 and others).
- fn_17E58: far call at linear 0x17E6B.
- Dispatch table entry 0x0F57D.

## Test

Fidelity test for blackout_palette (fn_0F57D). fn_031FF and fn_05000 recording stubs; fn_05000 fills the destination like memset. The set palette slot is recorded by the harness dispatch_far; the body's mov sp, bp discards its frame on both sides. Byte ds:[0x3DF2] 0, 1 or random. Stack check both ways. Return IP 0xFFFF, 0 and a real IP.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: already faded (skip) and not faded (blackout); stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

blackout_palette, inferred from behavior. fn_0F57D stays as a one-line shim in blackout_palette.c.
