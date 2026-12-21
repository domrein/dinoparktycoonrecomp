# fn_1AEE6 — eval_act_script_condition (inferred)

Linear address 0x1AEE6.

## Behavior

Far (SEG_1A4E:0A06), ACT script condition handler called from fn_1A649
for the opcodes accepted by is_script_cond_cmd. Arguments: uint8_t cmd at
ss:[bp+6], int16_t op1 at ss:[bp+8], int16_t op2 at ss:[bp+0xA]; a far
pointer to the current object record is kept at [bp-4].

Conditions: 0x17 always true (offset = low byte of op1); 0x5E signed
current frame +0x9A == op1; 0x5F/0x60 flag ds:0xA8B8[op1] == 1 / == 0;
0x66/0x67 X/Y == op1; 0x6B/0x6C X < / > op1; 0x6D/0x6E Y < / > op1;
0x90 flag ds:0xA8B8[op1] == op2; 0xD0 X == op1 || Y == op2;
0xD1 X == op1 && Y == op2; 0xD3/0xD4 the same with <; 0xD5/0xD6 with >.
All but 0x17 and 0xD0..0xD6 store the low byte of op2 in ds:0xB882 (for
0x90 and 0xD0..0xD6 the decoder fn_1B2AC stores the offset there). When
the condition is true, the object's script pointer offset (+0x00) is
adjusted: offset <= 0x7F adds the sign-extended byte, otherwise subtracts
byte - 0x7E. Returns AX = 0.

The original compare tree is kept as nested if/else so its flags match.

Widescreen: none.

## Test

src/recomp/fn_1AEE6_test.c, 4000 cases. fn_031FF is a recording stub; cmd cycles through all 17 condition opcodes
plus random bytes, operands mix small and random values, ds:0xB882 is
random. ds:[0x3DE4] triggers the stack check on a quarter of cases. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a
verbatim lifted copy.

## Deviations from original

none

## Name

eval_act_script_condition, inferred from behavior. fn_1AEE6 stays as a one-line shim in eval_act_script_condition.c.
