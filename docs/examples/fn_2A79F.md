# fn_2A79F — read_save_game (inferred)

Linear address 0x2A79F (28FF:17AF). Far call. Argument: far pointer to the open save file at ss:[bp+6]:[bp+8]. SI is saved.

## Behavior

- Calls fn_290BC, reads the 31-byte name field and the 5-byte version, compares it with ds:0x706C (result only sets flags), then reads the same fixed sequence of game-state blocks as write_save_game writes.
- Copies the pen table ds:0x4384 to ds:0xB91C, reads ds:0x4384, then for SI = 0 .. ds:[0x444C]-1 copies words +6, +8, +2, +4, +0 of each 0x14-byte record from ds:0xB91C back to ds:0x4384.
- Reads the rest; if ds:[0x3C5E] == ds:[0x3C5A] sets ds:[0x3C5E] = 1; sets ds:[0x6BFE] = 0xFFFF after reading it; reads the 100-byte block; ds:[0xBF63] = year * 4 + quarter.
- Returns 1. The 0xC8 sizes are 200-byte copy sizes, not screen heights.

## Test

src/recomp/fn_2A79F_test.c, 4000 cases. Pen count ds:[0x444C] 0, small, up to 10, sometimes 0xFFFF; ds:[0x3C5E] equal or not to ds:[0x3C5A]. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared.

## Deviations from original

None.

## Name

read_save_game, inferred from behavior. fn_2A79F stays as a one-line shim.
