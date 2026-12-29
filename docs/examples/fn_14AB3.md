# fn_14AB3 — plan_actor_path (inferred)

Linear address 0x14AB3.

## Behavior

Near call (push cs / call near), entry 13C5:0E63. One word argument ss:[bp+6] (actor index). BP, SI and DI saved; 0x16 bytes of locals. Stack check. Called by update_park_actor (fn_14CFC).

Actor = far ds:[0xA5EE] + index * 0x30; type entry = ds:0x4744 + actor word +6 * 0xC. Current position is actor words +0/+2.

- Target x: if actor word +0xE < type[+4] - type[+0] (signed), target x = rand % (type[+4] - type[+0] - 1 - actor word +0xE) + type[+0]; else target x = type[+0].
- Target y: target y = rand % (type[+6] - type[+2]) + type[+2].
- If actor word +0 == 0xFFFF (unplaced), current position = target.
- Step signs: actor word +0x26 = -1 if current x > target x, else 1; actor word +0x28 = 1 if target y > current y, else -1.
- Bresenham setup: dx = target x - current x, dy = target y - current y. If |dy| > |dx|: actor +0x24 = 1, +0x22 = 0, major = dx, minor = dy; else +0x24 = 0, +0x22 = 1, major = dy, minor = dx. Then +0xE and major/minor made absolute; +0x20 = 2|minor| - |major|; +0x2A = 2(|major| - |minor|); +0x2C = 2|major|. +0x22 *= +0x26 and +0x24 *= +0x28 (signed). +0x1E = max(|dx|, |dy|). Actor +0/+2 = current position (which may have been set to the target).

The name plan_actor_path is inferred from behavior. fn_14AB3 is a one-line shim.

Widescreen: none. No 320/200/4:3 constants. No timing wait.

## Callers checked

- update_park_actor calls it. Also in the dispatch table, so the test compares the full exit state.

## Test

Actor index 0..31; type 0..0x3F; type bounds small, sometimes equal or reversed so the divisors are zero or negative (the divide-by-zero path calls recomp_div0 in both copies). Actor word +0 is 0xFFFF on a quarter. The rand stub returns a scripted AX.
The stack is at 8000:F000. ds:[0x3DE4] is 0xFFFF or 0x0100. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy across 4000 cases.

Coverage (llvm-cov): every if taken both ways. No unexecuted lines.

## Deviations from original

none
