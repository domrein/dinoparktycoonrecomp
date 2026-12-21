# fn_29FEE — write_save_game (inferred)

Linear address 0x29FEE (28FF:0FFE). Far call. Arguments: far pointer to the open save file at ss:[bp+6]:[bp+8], far pointer to the save name at ss:[bp+0xA]:[bp+0xC].

## Behavior

- Zeroes a 100-byte scratch block, copies the save name and writes the 31-byte name field; copies the 5-byte version string ds:0x706C ("V1.1 ") and writes it.
- Writes a fixed sequence of game-state blocks with fwrite (fn_197AD): date, quarter flags, monthly history arrays, cash, pens ds:0x4384 and saved pen table ds:0xB91C (0xC8 bytes each), staff, food, loans, events, visitors and more; finally the zeroed 100-byte block.
- Returns 1. The caller fn_2A6EC builds "dinosg.%03d" and opens it for writing.
- The 0xC8 sizes are 200-byte copy sizes, not screen heights.

## Test

src/recomp/fn_29FEE_test.c, 4000 cases. Random file and name pointers; stack check sometimes triggered. The stack is at 8000:F000. Full CPU (including flags), full memory image and event logs compared.

## Deviations from original

None.

## Name

write_save_game, inferred from behavior. fn_29FEE stays as a one-line shim.
