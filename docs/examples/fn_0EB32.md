# fn_0EB32 (linear 0x0EB32)

Cleaned body of the routine that shows a fatal error message, waits for a key, resets the screen and ends through `fn_028C2(1)`. The name `show_fatal_error` is inferred from behavior. `fn_0EB32` stays as a one-line shim.

## Why this function

Widescreen slice 1, rank 49 (survey category C: the `0xC7` row count passed to fn_0FC7D), depth 10.

## Behavior

Far, entry `0D88:12B2`. Argument `[bp+6]` error number n, masked to a byte and capped at 12 (signed compare). Locals: `[bp-0x3E]` 60-byte text buffer, `[bp-2]` the key.

1. `fn_05E79(ss:buf, ds:0x424E)` then `fn_05DCD(ss:buf, far ds:[0x3F6B + n * 4])`: the prefix plus message n (looks like strcpy / strcat).
2. `ds:[0x3F9F] = ss:buf` (line 0 of a 3-line far pointer table at ds:0x3F9F).
3. If byte `ds:[0x3DE6]` is nonzero: `fn_0F57D()`, `fn_0FC7D(3, 0, 0xC7)`, `fn_0F659()`. Otherwise `fn_0527D(ds:0x413E, line i)` for i = 0..2 (looks like printf).
4. Repeat `fn_07BA2()` until it returns nonzero; if it returned 1, `fn_0F4FE(ds:0x3FBC)`.
5. `fn_0FC7D(0, 0, 0xC7)`, `fn_0FC7D(3, 0, 0xC7)`, `fn_028C2(1)`; returns 0 in AX.

## Callers checked

- No direct `fn_0EB32(cpu)` call in the lift (grep of src/recomp/gen); it is reached through dispatch entry 0x0EB32, so the test compares the whole state.

## Test

`src/recomp/fn_0EB32_test.c`, 3000 cases. All nine callees and the stack check are recorded stubs (fn_07BA2 returns 1 in a third of the cases, so the key-1 path runs) (order, SP and pushed words compared). n is 0..15 in a third of the cases and random otherwise; byte ds:[0x3DE6] is zeroed in half the cases. Full CPU, full memory image and event logs compared.

## Widescreen notes

Kept as is (no widescreen change):
- `fn_0FC7D(sel, 0, 0xC7)` three times: rows 0..**199** (0xC7), the 200-line screen height.

## Deviations from original

None.

## Name

`show_fatal_error`, inferred from behavior: message n from a 13-entry table, wait for a key, reset the screen, then `fn_028C2(1)` (looks like exit(1)).

## Open questions

- Is fn_028C2 exit()? Is fn_07BA2 a key read?
- What does key 1 trigger with ds:0x3FBC (fn_0F4FE)?
