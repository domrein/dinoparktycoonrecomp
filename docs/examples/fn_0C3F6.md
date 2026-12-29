# fn_0C3F6 — mark_dirty_rect_other_map (inferred)

Linear address 0x0C3F6.

## Behavior

Far, entry 0B29:1166; also reached by near calls that push CS and 0xFFFF (set_icon_state). Arguments x, y, width, height. BP saved. Stack check. Callers: blit_buffer_clamped_to_screen (mode word 0) and set_icon_state (park view).

Flips the dirty-map select byte ds:[0x4292] (neg / sbb / inc), calls mark_dirty_tiles (fn_0C434) with the four arguments, and flips the byte back. So the rectangle is marked only in the map that was not selected on entry. (mark_dirty_rect_both, fn_0C33E, marks both maps.)

The name mark_dirty_rect_other_map is inferred from behavior. fn_0C3F6 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants.

## Callers checked

- set_icon_state.c: near call 0x04C5 (push cs).
- blit_buffer_clamped_to_screen.c: far call 0B29:1166.
- DINOPARK.EXE: one near call at linear 0x0C01D and one far call at 0x10EC9.

## Test

Fidelity test for mark_dirty_rect_other_map (fn_0C3F6). The stub for fn_0C434 sometimes changes ds:[0x4292]; select byte 0, 1 and random; stack check fires on some cases; real and sentinel return addresses.
The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage: both select-byte values, callee writes of the select byte, stack check both ways. Every branch and exit reached.

## Deviations from original

none

## Name

mark_dirty_rect_other_map, inferred from behavior. fn_0C3F6 stays as a one-line shim in mark_dirty_rect_other_map.c.
