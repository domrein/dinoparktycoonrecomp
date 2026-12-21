# fn_2FB1A — map_ems_block (inferred)

Linear address 0x2FB1A.

## Behavior

Near, entry 2EE1:0C09. Register argument DX = block index. DX, CX, BX saved.

INT 67h AX=4400 with BX = DX >> 6 and DX = ds:[0x7467]; ES = ds:[0x7469]; DI = (DX & 0x3F) << 8.

## Test

src/recomp/fn_2FB1A_test.c, 4000 cases. DX small, near page boundaries or random. INT 67h recorded by the harness. The stack is at 8000:F000. Full CPU
(including flags), full memory image and event logs compared against a verbatim
lifted copy.

## Deviations from original

none

## Name

map_ems_block, inferred from behavior. fn_2FB1A stays as a one-line shim in map_ems_block.c.
