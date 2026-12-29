# 0x15F9E — step_dino_ai_4e0a (inferred)

Linear address 0x15F9E.

## Behavior

Far call. One far pointer argument: dinosaur instance record. SI saved. Stack check. Edmontosaurus species handler (species table ds:0x453A entry 8).

The lifted body continues after its retf with the jump table at cs:0x249F decoded as code. One table word decodes as `in al, dx`, which is why the ledger marks port_int; the function does not access a port. The tail also holds the separate Panaplosaurus handler 0x160F9, cleaned in step_dino_ai_4ea0.c.

Jump table cs:0x249F: 2419, 2441, 23FC, 2468, 23F0. The switch default dispatches to the table entry and is unreachable while the state is bounded by the preceding unsigned compare.

The name step_dino_ai_4e0a is inferred from behavior. fn_15F9E is a one-line shim.

Widescreen: no 320/200/4:3 screen constants changed. No timing wait.

## Test

src/recomp/fn_15F9E_test.c runs the verbatim lifted copy beside this body. The stack is at 8000:F000. Inputs are bounded. Jump tables, where present, are seeded from work/image.bin. Callee stubs mutate globals that the caller re-reads. Full CPU, full memory image and event logs are compared across 4000 cases.

Coverage (llvm-cov): every reachable source branch is taken both ways, and every case and exit is reached. Unreachable: the switch default, where a switch exists, because the state is bounded before the jump; the stack-overflow helper internals are not source branches. Arithmetic helper internals (shift count, divide checks) are constant or bounded.

## Deviations from original

none
