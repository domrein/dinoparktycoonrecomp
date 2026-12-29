# fn_0ACEC — load_palette_retrace (inferred)

Linear address 0x0ACEC.

## Behavior

Far, entry 091D:1B1C. Arguments: first palette index ss:[bp+6], colour count ss:[bp+8], and the far pointer to RGB bytes ss:[bp+0xA]. Saves BP, ES, SI, DI and DS.

Sets DS and ES to 0x3020, loads the RGB pointer with lds, and computes the byte count as colour count * 3 modulo 65536. Then reads port 0x3DA repeatedly while bit 3 (vertical retrace) is set, and reads it again repeatedly while bit 3 is clear. Each read is followed by the bit test and RECOMP_TICK.

Only after both waits does it read the first index, disable interrupts (cli), write the low byte of the index to DAC port 0x3C8, increment DX to 0x3C9 (preserving CF), and write each byte with lodsb. SI advances by 1, or by -1 when DF is set. A byte count of 0 makes the do-while loop run 65536 times. It then enables interrupts (sti), restores the saved registers and returns with retf.

On 2026-12-29 Paul approved cleaning fn_0ACEC while keeping the refresh wait exactly as is. The port reads, their order, the conditions, the polling and the DAC writes are unchanged. This approval applies only to this function.

This version builds on the unmerged branch decomp/fn_0ACEC from 2026-12-15, checked again against the lifted body and updated to clean_ops.h helpers. Unlike that branch, it also retains the initial DS/ES setup and keeps the post-retf tail as code.

## Caller checked

- set_palette_range (fn_101F0), src/recomp/set_palette_range.c: far_call to fn_0ACEC with (first, last - first + 1, palette + 3 * first). Afterwards pop_args removes the arguments with an add that replaces the flags; the caller restores SI and BP and returns.
- DINOPARK.EXE: one far call at linear 0x10219. The dispatch table has the entry 0x0ACEC.
- The full CPU is compared regardless.

## Code after the return

The first retf always ends the palette upload. The lifted function continues with the size table at cs:[0x1B57] (linear 0x0AD27) and a separate glyph drawing routine at 091D:1B6B (linear 0x0AD3B), which is similar to draw_sheet_cell (fn_0AE54). draw_text and init_graphics_driver refer to that glyph address. The current recomp dispatch table has no entry between 0x0ACEC and 0x0AE54, so no dispatch entry was changed except pointing 0x0ACEC at the new name.

The whole tail is kept verbatim after an explicit return in load_palette_retrace.c, and also appears in the commented lifted copy and the test copy. It still writes cs:[0x1C] = 0x140 when the destination segment is 0. That constant is unchanged for future widescreen work. The palette upload itself has no 320/200/4:3 constants. The reachable palette code and its helpers contain no gotos; the only remaining gotos are in the unchanged tail.

## Test

src/recomp/fn_0ACEC_test.c, 4000 cases, extended from the earlier 113-case test. The entry stack is at 8000:F000. Full CPU, full memory and the full ordered port I/O and dispatch log are compared against a verbatim lifted copy. The whole CPU, including interrupt flags, is also compared at every I/O event. An independent check verifies the expected status reads, DAC index and every DAC data byte.

Scripted 0x3DA values cover immediate exits and repeated polls in both loops, up to 500 repeated reads per loop, with other status bits varied to show that only bit 3 matters. An extra or out-of-order read or an extra write fails the test immediately, so the test cannot hang. Cases cover both DF values, both entry IF values, indices with nonzero high bytes, SI wrapping at 0 and 0xFFFF, palette data overlapping the stack, whole palettes of 256 colours, 16-bit overflow of the byte count, zero counts (65536 bytes), and return IPs of 0, 0xFFFF and real addresses. Alternate cases call the fn_0ACEC shim.

Coverage: every reachable branch of the palette upload is reached. The preserved post-retf tail is unreachable from this entry and is not executed by this test.

## Deviations from original

None.

## Name

load_palette_retrace, inferred from behavior. fn_0ACEC stays as a one-line shim in load_palette_retrace.c.
