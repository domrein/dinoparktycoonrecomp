# fn_0F6A4 — fade_in_palette (inferred)

Linear address 0x0F6A4.

## Behavior

fade_in_palette.c - cleaned body of fn_0F6A4 (linear 0x0F6A4).

Far, entry 0F0B:05F4. No arguments. SI and DI are saved; an 8-byte
frame holds two far pointers. Stack check.

Fades the screen in from black, only while byte ds:[0x3DF2] says the
palette is faded out (set by fade_out_palette, fn_0F5C8):
  - memset(ds:0x9DBF, 0, 0x300): current palette to black;
  - for level DI = 1..16: for each of the 0x300 components SI,
    current[SI] = source[SI] * DI / 16 (source palette ds:0x9ABF,
    imul / sar 4), then set palette [ds:0xA2AA](ds:0x9DBF, 0, 0xFF);
  - byte ds:[0x3DF2] = 0.
Called from the view event loop (fn_0B73A) and the intro cards
(fn_17E58, fn_180AF) after they draw with the palette faded.

The name fade_in_palette is inferred from behavior. fn_0F6A4 is a
one-line shim.

src/recomp/fn_0F6A4_test.c runs a verbatim lifted copy beside this body.

Widescreen: none.

## Test

Fidelity test for fade_in_palette (fn_0F6A4).
No arguments. fn_031FF (stack check) and fn_05000 (memset) are
recording stubs. Byte ds:[0x3DF2] is 0 on about half the cases (no
fade) and nonzero otherwise. The set-palette slot far ds:[0xA2AA] is
recorded by dispatch_far; it is called once per fade level, 16 times.
The source palette ds:0x9ABF and the current palette ds:0x9DBF are
random. ds:[0x3DE4] is 0 on a quarter of the cases.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

fade_in_palette, inferred from behavior. fn_0F6A4 stays as a one-line shim in fade_in_palette.c.
