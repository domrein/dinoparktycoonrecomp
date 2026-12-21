# fn_1CE0B — animate_mall_object (inferred)

Linear address 0x1CE0B. Far, entry 1B5D:183B. No arguments. Frame of 0x38 bytes: copy of the frame table ds:0x5951 at ss:[bp-0x38], object pointer at ss:[bp-0x4], step record pointer at ss:[bp-0x8], frame byte at ss:[bp-0xA]. SI and DI are saved. Called from the mall animation loop.

## Behavior

- Copy the 0x2D-byte frame table ds:0x5951 to the frame. If the object is inactive (ds:0xA8B8[ds:0xB8E7] == 0) return.
- Object = ds:0x91D1 + ds:0xB8E7 * 0xEA.
- If no step is running (ds:0x597E == 0): start the next step (ds:0x594F++). After step 4: timer ds:0xB8E9[choice] = rand() % 500, deactivate, reset step to -1. Otherwise set up the object from step record ds:0x5921 + step*0xB.
- While running: step kinds 'J' / 'K' compare the object position +0x89 with the step target +0x4 and end the step when reached. Otherwise advance the animation counter ds:0xB8D7, pick a frame from the copied table, restart the sequence on 0xFF (toggling or randomly choosing ds:0x594D) and write the frame to object +0x9A.
- The unreachable tail after the retf (further entry points, including the working-cash restore noted in the ledger) is kept verbatim.

## Test

src/recomp/fn_1CE0B_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

animate_mall_object, inferred from behavior. fn_1CE0B stays as a one-line shim.
