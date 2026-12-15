# fn_02C4B (linear 0x02C4B)

Cleaned body of a one-instruction trampoline: jmp word ds:[0x7B5A]. The name jump_via_7B5A is inferred from behavior. fn_02C4B stays as a one-line shim.

## Why this function

Ledger order 12, depth 0, not widescreen relevant. Orders 1-9 (the widescreen Mode X leaves) are left to the parallel decomp agent, which is working them in order (decomp/fn_09570 pushed 11:28 MST on 2026-12-15), so this run takes the next rows to avoid doing a function twice.

## Behavior

Reads the word at ds:0x7B5A and dispatches to SEG_0000:that offset through recomp_dispatch, then returns. SP is not changed (the jump target pops the return address). No register, flag or other memory write.

## Callers checked

- fn_01DBD and fn_01DED (recomp_002.c): push ax; call; then push ss / pop es / lea di, [bp-0x45]. What they read after the call depends on the jump target, so the test compares everything.
- Dispatch table entry 0x02C4B.

## Test

src/recomp/fn_02C4B_test.c, 4000 cases on src/recomp/test/harness.h: random registers, stack and memory, so ds:[0x7B5A] holds a random target. Compared: every CPU field, the whole memory image and the dispatch log (segment and offset).

## Deviations from original

None.

## Name

jump_via_7B5A, inferred from behavior. A descriptive name for the slot waits for the code that stores ds:[0x7B5A] (no direct store was found in the lifted code; grep finds only this jump and the same jump at 0x02C4E).

## Open questions

- What installs ds:[0x7B5A]? The callers build a string at [bp-0x45], which looks like a C runtime number-formatting vector, but nothing proves it yet.
