# 0x16A9A — step_dino_ai_529c (inferred)

Linear address 0x16A9A.

## Behavior

Far call. One far pointer argument: dinosaur instance record. SI saved. Stack check. Hypsilophodon species handler (entry 10).

The lifter folded this routine into the tail of fn_169B3. Its push bp was decoded as part of the jump table at cs:0x2E42. The lifted copy in the test is rebuilt from work/image.bin (0x16A9A: 55 8b ec 56).

Was not in the dispatch table when this handler was cleaned (947 entries), so an indirect call through the species pointer missed. It is now a dispatch entry. The table has 955 entries.

The name step_dino_ai_529c is inferred from behavior. fn_16A9A is a one-line shim.

Widescreen: no 320/200/4:3 screen constants changed. No timing wait.

## Test

src/recomp/fn_16A9A_test.c runs the rebuilt lifted copy beside this body. The stack is at 8000:F000. Inputs are bounded. Jump tables, where present, are seeded from work/image.bin. Callee stubs mutate globals that the caller re-reads. Full CPU, full memory image and event logs are compared across 4000 cases.

Coverage (llvm-cov): every reachable source branch is taken both ways, and every case and exit is reached. Unreachable: the switch default, where a switch exists, because the state is bounded before the jump; the stack-overflow helper internals are not source branches. Arithmetic helper internals (shift count, divide checks) are constant or bounded.

## Deviations from original

none
