# fn_0B40A — animate_view_flyby (inferred)

Linear address 0x0B40A.

## Behavior

Near call (push cs) from run_view_event_loop, once per frame while ds:[0x3C62] != 0. Does nothing while ds:[0x685E] (store busy) != 0. Otherwise steps the flyby animation: x = 0x89 + ((SCREEN_W - 320) >> 1) (widescreen hook kept), plus DG_SCROLL when the screen ds:[0x3C5A] is 8 or 3; counts down ds:[0x91CF] and, when it reaches 0, sets direction ds:[0x3C66] to 1 (frame 0x33) or -1 with frame 0x35; while the countdown is 0 advances frame ds:[0x3C64] by the direction, picking rand()%9+0x36 and countdown 10 at frame 0x36, or countdown rand()%500+1 at frame 0x33; then fn_0DC3F(ds:[0x9AAB]), draw_shape_and_mark_dirty fn_0C392(frame, 3, x, 0, 0), fn_0DC76. The unreachable second jmp after 0x0059 stays only in the commented lifted copy.

## Test

`src/recomp/fn_0B40A_test.c`, 4000 cases: DS 0x2000; fn_01B4D, fn_0DC3F, fn_0C392, fn_0DC76 and fn_031FF recording stubs; fn_01B4D returns random AX (both signs) and sometimes rewrites frame/direction/countdown; fn_0DC3F sometimes rewrites the frame ds:[0x3C64] pushed after it; store busy, screen, countdown, frame and direction varied; stack check both ways; return IP 0xFFFF, 0 and real. Stack at `8000:F000`. Full
CPU (including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

`animate_view_flyby`, inferred from behavior. `fn_0B40A` stays as a one-line shim in `animate_view_flyby.c`.
