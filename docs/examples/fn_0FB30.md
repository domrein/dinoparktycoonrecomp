# fn_0FB30 (linear 0x0FB30)

Cleaned body of the bitmap-rectangle blit that picks a target window from a mode byte and calls the video driver slots ds:[0xA2A2] (Mode X) or ds:[0xA2B2] (buffer). The name blit_rect_to_window is inferred from behavior. fn_0FB30 stays as a one-line shim.

## Why this function

Widescreen slice 0, rank 16 (ledger order 263, depth 1, categories A and C): mode 2 brackets the blit with set_plane_stride(0x280) and set_plane_stride(0x140).

## Behavior

Far, C convention, nine argument words: [bp+6]/[bp+8] far source bitmap, [bp+0xA] and [bp+0xC] (SI, DI), [bp+0xE]..[bp+0x14] passed through, [bp+0x16] mode byte. One local byte at [bp-1] (window index). Stack check through fn_031FF.

Driver present (ds:[0xA27E] != 0): window = table at cs:[0x0BC5] for modes 0..3 (0 -> ds:[0x4292], 1 -> 1, 2 -> 2 plus set_plane_stride(0x280), 3 -> ds:[0x4292] == 0), 2 above 3; call far ds:[0xA2A2] with (src, SI, DI, rect, window); add sp, 0x12; mode 2 then calls set_plane_stride(0x140).

No driver: mode 0 -> ds:[0xA2A2] with window 0; mode 2 -> ds:[0xA2B2] into ds:[0xA0BF]:[0xA0C1] unless the source equals it (then nothing); other modes -> ds:[0xA2B2] into ds:[0xA0C3]:[0xA0C5].

Body boundary: the lift continues past the final retf into the jump-table bytes (decoded as int 0xA / ror) and the bodies of fn_0FC7D and fn_0FD31. No jump in this function reaches them; they are separate dispatch entries, so the cleaned body stops at the retf (case b of the playbook's past-retf rule). Not a behavior change: that code cannot run from this entry.

## Callers checked

- The survey lists 10 call sites in 10 callers (fn_0F033, fn_10E25, fn_1B793, fn_208E6, fn_22A6D, fn_23373, fn_26398, fn_26544 and two more); all push the nine words, call far and clean up; none reads a register after the call. Dispatch entry 0x0FB30 too, so the test compares everything.

## Test

src/recomp/fn_0FB30_test.c, 3000 cases on src/recomp/test/harness.h with fn_031FF and fn_0B099 stubbed. Compared: every CPU field, the whole memory image and the event log (slot segment:offset and SP of every far call, stride arguments, any dispatch).

## Deviations from original

None.

## Name

blit_rect_to_window, inferred from behavior: the same rectangle blit routed to a window or buffer by the mode byte.
