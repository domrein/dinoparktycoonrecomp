# fn_1FFA3 (linear 0x1FFA3)

Per-frame update of a small sprite that now and then flies across the 320x200 screen. It has waiting, moving and perched states, spawns just off a random edge, eases its velocity toward a random target, and despawns once it leaves a 20-pixel margin around the screen. Proposed name `update_flyby_critter` (inferred from behavior). fn_1FFA3 stays as a one-line shim.

## Why this function

Widescreen slice 2, rank 42 (ledger order 609), depth 6, 203 instructions. Category B: spawn edges at x + 0x140 and y + 0xC8, plus the off-screen box 0x154 / 0xDC / -20.

## Behavior

Far, entry 1D0A:2F03, no arguments, SI saved. If DG_ANIM (byte ds:[0x3DFE]) is 0 it returns. State ds:[0x5EE7], countdown ds:[0x5EDD], position ds:[0xBA0E]/[0xBA0C], velocity [0xBA02]/[0xBA04], target velocity [0xBA06]/[0xBA08]. r = fn_01B4D (rand); every "r % n" is cwd / idiv.

- **State 0 (waiting):** decrement the countdown. When it reaches 0:
  - state = 1
  - x = r%20 and y = r%20; velocity = 0; targets = r%10 + 10
  - on r%2 odd, x = -x; on even, x += 0x140 and the x target is negated (the same for y with 0xC8)
  - countdown = r%100 + 1; call fn_1FF1C; then fall into the state checks below.
- **State 2 (perched):** decrement the countdown. When it reaches 0: state = 1, countdown = r%50 + 1, call fn_1FF1C, then move. Otherwise draw frame 4 and return.
- **Moving:**
  - call fn_1FF1C; position += velocity
  - twice per axis: velocity steps one unit toward the target (dec if above, inc if below)
  - a reached target is re-rolled to 10 - r%20
  - off-screen (x > 0x154, x < -20, y > 0xDC or y < -20, signed): state = 0, countdown = r%100 + 1, call fn_08C17, return
  - otherwise draw frame 3 and decrement the countdown; at 0: state = 2, call fn_08C17, countdown = r%100 + 1
- **Draw:** fn_0C392(frame, map, x, y, 0), where map = 1 if byte ds:[0x4292] == 0, else 0 (neg / sbb / inc).

Ghidra (2d0a:2f03, ok) agrees on the state machine.

## Callers checked

One near call (push cs) from fn_1F6A5 at recomp_011.c:8956, plus the dispatch table. The test compares everything.

## Plan

Test first, with stubs:
- fn_01B4D: scripted, including negative values
- fn_1FF1C, fn_0C392, fn_08C17: record SP and arguments
- catz_div0: recorded; it cannot fire here

State, countdown (often 1, so every transition fires), positions near each bound, velocities and targets are all randomised. Clean body: named globals, a state machine, helpers for rand % n, the countdown, drawing and velocity easing, and named screen constants.

## Results

src/recomp/fn_1FFA3_test.c: 6000 cases pass. Full CPU, full memory and the event log match. Three mutations each fail the test: bottom bound +19, perch countdown r%49, perched frame 5.

## Widescreen

- `SCREEN_W` = 0x140 (screen width 320): the right spawn edge.
- `SCREEN_H` = 0xC8 (screen height 200): the bottom spawn edge.
- `SCREEN_W + MARGIN` = 0x154 and `SCREEN_H + MARGIN` = 0xDC: the right and bottom despawn bounds, with MARGIN = 20.

These are screen (viewport) coordinates, not the 640-wide world. A wider viewport needs SCREEN_W to follow it, or the sprite will spawn and despawn inside the visible area. Values unchanged.

## Deviations from original

None.

## Name

`update_flyby_critter`, inferred. What the sprite depicts (a bird or a pterodactyl, in frames 3 and 4 of fn_0C392's set) is unknown. No symbol.

## Open questions

- fn_1FF1C is called before each move (probably erases or restores the old sprite area); fn_08C17 runs on despawn and on perching (a sound?). Neither is traced.
- The 0x140/0xC8 survey hits in fn_1FCA3 likely belong to a twin of this routine.
