# fn_0F5C8 — fade_out_palette (inferred)

Linear address 0x0F5C8.

## Behavior

Far, entry 0F0B:0518. No arguments. SI, DI saved; 0x304-byte frame.

Fades the screen to black unless byte ds:[0x3DF2] is already set:
  - word ds:[0xA280] == 0x100: copy palette ds:0x9DBF (0x300 bytes) to the
    stack; for level 16 down to 0 scale every component by level / 16 and set
    the palette through far ds:[0xA2AA](copy, 0, 0xFF);
  - otherwise fn_0F57D();
  - byte ds:[0x3DF2] = 1.

The lifted body continues after the retf with fn_0F659 (restore palette), a
separate dispatch entry; it is not reached from this entry and stays in the
commented lifted copy.

## Test

src/recomp/fn_0F5C8_test.c, 4000 cases. fn_031FF, fn_04FB8 (copies the bytes)
and fn_0F57D are stubs; the palette slot is recorded by dispatch_far.
ds:[0x3DF2] and ds:[0xA280] vary. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none (unreachable fn_0F659 copy after the retf kept only in the commented lifted copy)

## Name

fade_out_palette, inferred from behavior. fn_0F5C8 stays as a one-line shim in fade_out_palette.c.
