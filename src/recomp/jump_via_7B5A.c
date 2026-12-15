/*
 * jump_via_7B5A.c - cleaned body of fn_02C4B (linear 0x02C4B).
 *
 * Near. The whole routine is jmp word ds:[0x7B5A]: a tail jump through a
 * near code pointer in DGROUP. The lift hands the target to recomp_dispatch
 * with CS = SEG_0000 and returns; the target's own ret pops the caller's
 * return address.
 *
 * Callers: fn_01DBD and fn_01DED (recomp_002.c), each push ax / call /
 * then push ss / pop es / lea di, [bp-0x45], building a string on the stack.
 *
 * Behavior: one word read at ds:0x7B5A, one dispatch. No register, flag or
 * other memory change here.
 *
 * The name jump_via_7B5A is inferred from behavior (no symbols or debug info).
 * fn_02C4B is a one-line shim.
 *
 * src/recomp/fn_02C4B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_02C4B(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_02C4B");
//     recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7B5A)); return; /* jmp word ds:[0x7B5A] */
// }

void jump_via_7B5A(CPU *cpu)
{
    uint16_t target;

    cpu->cs = SEG_0000;
    RECOMP_ENTER("jump_via_7B5A");
    target = mem_read16(cpu, cpu->ds, 0x7B5A);
    recomp_dispatch(cpu, SEG_0000, target);
}

void fn_02C4B(CPU *cpu) { jump_via_7B5A(cpu); }
