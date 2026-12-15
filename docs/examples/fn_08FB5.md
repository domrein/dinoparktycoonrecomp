# fn_08FB5 (linear 0x08FB5)

Cleaned body of 0862:0995. When sound hardware is flagged (DG_SFX_HW) and the driver word ds:[0x46E] is set, it maps sound numbers 0x3C..0x44 to 0x3B and starts the sound through fn_0037E. The name play_sound_effect is inferred from behavior. fn_08FB5 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 31: survey category A, but only because the old lifted body ran on into the mode 13h code that is now fn_09078 (see Behavior). Depth 4; callees fn_031FF and fn_0037E.

## Behavior

Far. One argument [bp+6], a sound number.

- byte DG_SFX_HW == 0, or word ds:[0x46E] == 0: nothing is called.
- Otherwise: numbers 0x3C..0x44 (signed) become 0x3B, then fn_0037E(number) (far, the caller pops one word).
- Exit: AX = the DG_SFX_HW byte when nothing was called, else fn_0037E's AX. Flags from or ax, ax / cmp word ds:[0x46E], 0 / add sp, 2. SI and BP popped.
- The lifted body ran past its retf into the bytes of the entry points 0x08FF0, 0x09035 and 0x09054. Each has its own dispatch entry and its own lifted body, and nothing before the retf jumps into those bytes, so the cleaned body stops at the retf (playbook section 4, case b). This is not a behavior change: that code was unreachable from this entry.

## Callers checked

- Direct callers: recomp_005.c (fn_08BDF, fn_08C17 and the fn_08FF0 entry) and recomp_011.c (fn_1BDA2 and fn_1CD27, far calls 0862:0995); they pass a sound number and do not read a result we could rule out, so the test compares everything.

## Test

src/recomp/fn_08FB5_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF and a recording fn_0037E stub. Compared: every CPU field, the whole memory image and the event log. Cases cover DG_SFX_HW and ds:[0x46E] zero and non-zero, sound numbers 0x38..0x47 and random.

## Deviations from original

None.

## Name

play_sound_effect, inferred: it gates on DG_SFX_HW (traced: set while sound starts) and a driver word, folds a range of sound numbers onto 0x3B, and hands the number to fn_0037E.

Widescreen: no screen constant in the current body. The survey's mode 13h hits (old recomp_005.c:3301 int 0x10, :3327 mov ax, 0xA000) were in the tail that is now fn_09078.

## Open questions

- What ds:[0x46E] is (likely "digital sound driver loaded"); and why sounds 0x3C..0x44 are folded onto 0x3B.
