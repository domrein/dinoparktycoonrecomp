/*
 * empty_stack_frame.c - cleaned body of fn_26290 (linear 0x26290).
 *
 * Far, SEG_234B, no argument. push bp runs before the stack check, so
 * the compare sees entry SP minus 2. pop bp restores the caller's BP.
 * Nothing else is written.
 *
 * The name empty_stack_frame is inferred from behavior.
 * fn_26290 is a one-line shim.
 *
 * src/recomp/fn_26290_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_26290(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_26290");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26290_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26290_00000E:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_234B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

void empty_stack_frame(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("empty_stack_frame");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_26290(CPU *cpu) { empty_stack_frame(cpu); }
