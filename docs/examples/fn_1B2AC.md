# fn_1B2AC — decode_object_script_command (inferred)

Linear address 0x1B2AC.

## Behavior

Far, entry 1A4E:0DCC, called by step_object_script (fn_1A4EA) with
push cs / near call. Four far pointer arguments: command out [bp+6],
operand 1 out [bp+0xA], operand 2 out [bp+0xE], script pointer [bp+0x12].
SI (bytes consumed) and DI are saved. Stack check.

SI = 0; *command = script[0]; SI = 1; *op1 = 0; *op2 = 0. Then by command
byte (each range check re-reads the command byte):

- 0x10..0x3F: op1 = signed byte, length 2
- 0x40..0x5B: op1 = read_be16 (fn_0CF75), length 3
- 0x5C..0x65: op1 and op2 = signed bytes, length 3
- 0x67..0x7F: op1 = read_be16, op2 = signed byte, length 4
- 0x80..0x8F: op1 = signed byte, op2 = read_be16, length 4
- 0x90..0xAF: op1 and op2 = signed bytes, ds:[0xB882] = next byte, length 4
- 0xB0..0xCF: op1 and op2 = read_be16, length 5
- 0xD0..0xEF: op1 and op2 = read_be16, ds:[0xB882] = next byte, length 6
- above 0xEF: 0xF7 reads a signed byte into op2 and a signed count into
  op1, then copies count bytes to ds:0xB882; 0xFF does nothing; any other
  value reads a signed count into op1 and copies count + 1 bytes to
  ds:0xB882
- 0x66 and values up to 0x0F take no operands

AX = SI, the command length.

The range-skip gotos became nested ifs and the copy loops became for(;;)
loops with the same exit tests. The code after the retf is
detect_tandy_bios (fn_1B51C) and detect_video_adapter (fn_1B55B), cleaned
separately; it is unreachable from here and stays in the lifted comment.

## Caller checked

step_object_script, near call at linear 0x1A521.

## Test

src/recomp/fn_1B2AC_test.c, 4000 cases, stack at 8000:F000. Full CPU, full
memory and the ordered event log are compared against a verbatim lifted
copy. The command byte cycles through all 256 values; for commands 0xF0 and
above the count bytes are kept small. Outputs are at 4000:0100, 0110 and
0120, the script at 5000:0200. The fn_0CF75 stub records its call.

Coverage (llvm-cov): every executable line of the cleaned body except the
fn_1B2AC shim, which the test does not call.

## Deviations from original

None.

## Constants

No 320/200/4:3 constants. The ledger marks port_int=yes because the
unreachable bytes after the retf decode as port/interrupt instructions;
widescreen=no.

## Name

decode_object_script_command, inferred from behavior. fn_1B2AC stays as a
one-line shim in decode_object_script_command.c.
