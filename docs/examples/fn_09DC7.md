# fn_09DC7 — draw_mode_x_run (inferred)

Linear address 0x09DC7.

## Behavior

Mode X span drawer: draws BL pixels of a run at x = CX into the Mode X planes, plane by plane through the map mask, copying every 4th source byte forward, or backward when the mirror flag cs:[0x14] is set, using the compiled blit loops.

## Test

src/recomp/fn_09DC7_test.c, 4000 cases. Register arguments; lengths 0..40; mirror flag set on half the cases; port writes recorded by the harness. The lifted copy includes the unreachable unrolled blit tables after the ret. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

draw_mode_x_run, inferred from behavior. fn_09DC7 stays as a one-line shim in draw_mode_x_run.c.
