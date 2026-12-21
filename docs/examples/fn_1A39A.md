# fn_1A39A — step_level_object_scripts (inferred)

Linear address 0x1A39A.

## Behavior

Far, entry 1984:0B5A. No arguments. Runs the scripts of the current view
level's objects (cur = ds:[0x3F62]), si = ds:0xA1AA[cur] .. ds:0xA1AA[cur] +
ds:0xA16E[cur] - 1. For each object whose 0xEA-byte record ds:0xA8F8[si] has
byte +0xE9 == 0: a stack word array[si] = 0; if byte +0x93 != 0, array[si] = 1;
else ds:[0x580E] = si and, unless the object's script starts with byte 3,
array[si] = step_object_script fn_1A4EA(1) repeatedly until nonzero, then byte
+0x93 = 1. A second pass sets result = 1 if any such object has array[si] == 1.
ds:[0x580E] is restored; AX = result.

Widescreen: none.

## Test

src/recomp/fn_1A39A_test.c, 4000 cases. fn_1A4EA (far) and fn_031FF are recording stubs; the fn_1A4EA stub returns a value forced nonzero on every fourth call of that side, so the wait-until-nonzero loop ends. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

step_level_object_scripts, inferred from behavior. fn_1A39A stays as a one-line shim in step_level_object_scripts.c.
