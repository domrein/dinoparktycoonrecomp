# fn_1EA48 (linear 0x1EA48)

Cleaned body of 1D0A:1948. For each object record (0x36 bytes at ds:0x5D1F) it steps a four-state animation machine (wait with a random countdown, loop a frame sequence, still frame, one-shot run), draws the current frame with fn_0C392 on page 3, and for the one-shot state brackets the draw with fn_0DC3F/fn_0DC76 and starts the sounds listed for that frame (fn_08AB8). The jump table becomes a switch. The name update_object_animations is inferred from behavior, as are the field names. fn_1EA48 stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 59: survey category B, but every 0x140 hit the survey lists (recomp_011.c:7702..7746) lies past this body's retf, in fn_1EC32 (shift_objects_d_e_by_viewport, PR #65). Depth 12; callees fn_031FF, fn_01B4D, fn_0DC3F, fn_0C392, fn_0DC76, fn_08AB8, fn_06C43, fn_1E440, all stubbed.

## Behavior

Far, no arguments. Loop di = 0 .. ds:[0x5E63] - 1 (signed), record far ds:(0x5D1F + di*0x36), row ds:0x5C67 + di*32.

- Skip when row +0 == 0 and state (+0x30) == 3.
- x, y = +4, +6. State 0: frame = +8; +0x32 == 0 gives +0x32 = fn_01B4D() % 50 (signed idiv by 0x32) and state 1, else +0x32 decrements. State 1: frame = +8 + word +0xA[+0x34]; +0x34 + 1 == +0x1E wraps it to 0 (state written 1). State 2: frame/x/y = +0x20/+0x22/+0x24. State 3: x/y = +0x22/+0x24, frame = +0x26 + +0x34. States above 3: frame stays what [bp-6] held.
- Then state 3: fn_0DC3F(row +0x16), fn_0C392(frame, 3, x, y, 0), fn_0DC76(); +0x34 + 1 == +0x28 sets +0x34 = 0 and state 2; each row entry +2+2k (until 0xFFFF) equal to the frame calls fn_08AB8(far ds:[row(+0xC+2k) * 4 - 0x4568]). Other states: fn_0C392(frame, 3, x, y, 0).
- fn_06C43() per object; fn_1E440() after the loop.
- The jump table cs:0x1B8A holds 0x1A0E, 0x1A44, 0x1A7B, 0x1A95 for states 0..3 in the executable (code segment, never written); the switch uses the state directly. The lift's default (dispatch to another table value) cannot happen with those bytes.
- Exit: flags from the last cmp di, ds:[0x5E63].

## Callers checked

- No direct callers (survey and grep -n "fn_1EA48(cpu)" src/recomp/gen/*.c); reached only through its dispatch entry. The test compares everything.

## Test

src/recomp/fn_1EA48_test.c, 3000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for the seven callees (address and every argument word, scripted AX, BX, CX, DX, ES). The jump table bytes are poked as in the executable. Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

update_object_animations, inferred: a per-object animation state machine with frame draws and per-frame sounds. Which park objects these are is not traced.

Widescreen: no screen constant in this body. The survey's 0x140 hits belong to fn_1EC32, past the retf.
