# fn_176EC — mark_table_records_for_id (inferred)

Linear address 0x176EC.

## Behavior

mark_table_records_for_id.c - cleaned body of fn_176EC (linear 0x176EC).

Far, entry 13C5:3A9C. One word argument: id ss:[bp+6] (DI). SI and DI
are saved; a 4-byte frame holds a far pointer. Stack check.

Walks the ds:[0x4524] records of 0xC bytes at ds:0x4458. For each
record whose byte +4 or byte +5 equals the id (compared as unsigned
bytes against the whole argument word):
  word +8 = 1
  word +0xA = rand() % 9            (fn_01B4D)
Called from tally_table_changes (fn_1DD42) with the index of a
0x14-byte entry whose +0xC just became 0, and from fn_1DBE5.

The lifted body continues after the retf with the next routine (clear word
+8 of every record), which has no dispatch entry of its own. It
is not reached from this entry and stays unchanged in the commented
lifted copy.

The name mark_table_records_for_id is inferred from behavior.
fn_176EC is a one-line shim.

src/recomp/fn_176EC_test.c runs a verbatim lifted copy beside this body.

Widescreen: none.

## Test

Fidelity test for mark_table_records_for_id (fn_176EC).
One word argument (id), 0..0x20 or a random word (including values
above 0xFF, which a zero-extended byte never equals). fn_031FF (stack
check) and fn_01B4D (rand) are recording stubs. ds:[0x4524] (record
count) is 0..40. Records of 0xC bytes at ds:0x4458 have random bytes
+4 and +5, sometimes equal to the id. ds:[0x3DE4] is 0 on a quarter
of the cases.
The stack is at 8000:F000. Full CPU (including flags), full memory
image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

mark_table_records_for_id, inferred from behavior. fn_176EC stays as a one-line shim in mark_table_records_for_id.c.
