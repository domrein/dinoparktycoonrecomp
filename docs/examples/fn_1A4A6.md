# fn_1A4A6 — set_item_records_byte (inferred)

Linear address 0x1A4A6.

## Behavior

Far, entry 1984:0C66. Arguments: id ss:[bp+6], byte value ss:[bp+8].
SI is saved. Stack check.

For cx = 0 .. ds:[0x580C] - 1 (signed compare), record =
ds:0xA8F8 + cx * 0xEA (0xEA-byte item records):
  if word record[+0x9B] == id, or id == -1,
      byte record[+0xE9] = value
Callers (office_screen_handler, dinomart_screen_handler,
setup_dinomart_screen) pass (-1, 0), clearing +0xE9 of every record.

Widescreen: none.

## Test

src/recomp/fn_1A4A6_test.c, 4000 cases. Two arguments: id (FFFF = all, or 0..5) and a byte value. ds:[0x580C] is 0..8, sometimes 0 or negative. Each record's +0x9B word is 0..5 or random. fn_031FF is the harness stub. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

set_item_records_byte, inferred from behavior. fn_1A4A6 stays as a one-line shim in set_item_records_byte.c.
