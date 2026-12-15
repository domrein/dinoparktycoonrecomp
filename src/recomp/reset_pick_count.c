/*
 * reset_pick_count.c - cleaned body of fn_2D760 (linear 0x2D760).
 *
 * Far, no arguments. Entry 28FF:4770. Stores 0 at ds:[DG_PICK_COUNT].
 * mov word does not change flags, so the flags at exit are the
 * stack-limit compare's flags. The store is after the stack-check
 * pushes, so a push that lands on the word is overwritten with 0.
 *
 * The name reset_pick_count is inferred from behavior. fn_2D760 is a
 * one-line shim.
 *
 * src/recomp/fn_2D760_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D760(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D760");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D760_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D760_00000B:;
//     mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(0x0)); /* mov word ds:[0x6FDC], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void reset_pick_count(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("reset_pick_count");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_28FF);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    mem_write16(cpu, cpu->ds, DG_PICK_COUNT, 0);
    far_return(cpu);
}

void fn_2D760(CPU *cpu) { reset_pick_count(cpu); }
