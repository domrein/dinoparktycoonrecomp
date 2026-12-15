/*
 * reset_frame_index.c - cleaned body of fn_0B342 (linear 0x0B342).
 *
 * Far, SEG_0B29, entry 0B29:00B2, no arguments. The prologue calls
 * fn_031FF when ds:[DG_STACK_LIM] is at or below SP. Then it stores 0
 * at ds:[DG_FRAME_INDEX]. One caller, fn_2DC93, does not read AX.
 *
 * The name reset_frame_index is inferred from behavior. fn_0B342 is a
 * one-line shim.
 *
 * src/recomp/fn_0B342_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B342(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B342");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B342_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B342_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0x0)); /* mov word ds:[0x3C6F], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void reset_frame_index(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("reset_frame_index");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    mem_write16(cpu, cpu->ds, DG_FRAME_INDEX, 0);
    far_return(cpu);
}

void fn_0B342(CPU *cpu) { reset_frame_index(cpu); }
