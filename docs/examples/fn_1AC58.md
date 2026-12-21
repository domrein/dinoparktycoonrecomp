# fn_1AC58 — set_act_shape (inferred)

Linear address 0x1AC58.

## Behavior

Far (SEG_1A4E:0778), ACT script command 0x18 handler called from fn_1A649.
Argument: uint8_t shape base at ss:[bp+6]. 4 bytes of locals: far pointer to
the current object at [bp-4] (ds:0xA8F8 + ds:[0x580E] * 0xEA).
  obj+0x88 = shape base
  index = obj+0x88 + ds:0xA204[obj+0x9D] (level's first shape entry)
  obj+0x9F = word ds:0x57C[index * 0x19]      (shape width)
  obj+0xA1 = byte ds:0x57E[index * 0x19]      (shape height)
  if ds:[0x3C4A] == 4: obj+0x9F += 3
  if ds:[0x3C4A] == 1: obj+0x9F += 7
  if ds:[0x3C4A] == 2: obj+0x9F += 1
Returns AX = 1.

Called from the ACT script command dispatcher fn_1A649 for command 0x18.

## Test

`src/recomp/fn_1AC58_test.c`, 4000 cases: all 256 shape bytes, video driver values 0..5 and random bytes, level words, object index, stack-check limit, return address. `ds:[0x3DE4]` is `0` on a quarter of the cases, else `0xFFFF`; fn_031FF is a recording stub. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

set_act_shape, inferred from behavior. fn_1AC58 stays as a one-line shim in set_act_shape.c.
