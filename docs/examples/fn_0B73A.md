# fn_0B73A — run_view_event_loop (inferred)

Linear address 0x0B73A (0B29:04AA). Far call. Arguments: mode at ss:[bp+6], level at ss:[bp+8]. SI is saved.

## Behavior

- The event loop of the view screens (38 callers). Saves the state ds:[0x3C5C] to ds:[0x97F7], ds:[0x3C5A], ds:[0x3C5E]; sets the view parameter from the level table ds:0xA204; clears the scroll step/target.
- Sets the full-screen clip rectangle fn_10032(0, 0, SCREEN_BOTTOM, SCREEN_RIGHT), starts the mode's music if it differs, sets state 0xFFFF and draws the first frame through the callbacks at ds:[0x97E3] / ds:[0x97E7].
- While state == 0xFFFF: draw, wait for ds:[0x3C69] timer ticks, animate (fn_19D34), scroll callback, present, fn_0B4E7; count frames and every ds:[0x3C4C] frames advance the day, running end_quarter when ds:[0xBFDD] is set; fn_08BDF.
- Then waits for keys to be released; if DG_SCAN == 1 and mode == 0, state = 0x63 (quit); ds:[0x3C62] = 0.
- Widescreen: the full-screen rectangle uses SCREEN_RIGHT 0x13F / SCREEN_BOTTOM 0xC7.

## Test

src/recomp/fn_0B73A_test.c, 4000 cases. Arguments: mode ss:[bp+6], level ss:[bp+8]. fn_08BDF keeps state 0xFFFF with probability 3/4; fn_07BA2 returns nonzero with probability 1/4; timer values make the frame wait run 0..3 turns. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared.

## Deviations from original

The lifted code has an unreachable duplicate "jmp 0x015D" after the fn_0B40A call in the loop; it is not represented.

## Name

run_view_event_loop, inferred from behavior. fn_0B73A stays as a one-line shim.
