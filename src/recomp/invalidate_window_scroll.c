/*
 * invalidate_window_scroll.c - cleaned body of fn_0C1E1 (linear 0x0C1E1).
 *
 * Far, SEG_0B29, no arguments. Stores 0xFFFF in both saved
 * window-scroll words and leaves that value in AX. The stores are
 * movs, so the flags left by the stack check survive.
 *
 * The name invalidate_window_scroll is inferred from behavior.
 * fn_0C1E1 is a one-line shim.
 *
 * src/recomp/fn_0C1E1_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0C1E1(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C1E1");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C1E1_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C1E1_00000B:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
//     mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

void invalidate_window_scroll(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("invalidate_window_scroll");
    stack_check(cpu);
    cpu->ax = 0xFFFF;
    mem_write16(cpu, cpu->ds, (uint16_t)(DG_WINDOW_SCROLL + 2), cpu->ax);
    mem_write16(cpu, cpu->ds, DG_WINDOW_SCROLL, cpu->ax);
    far_return(cpu);
}

void fn_0C1E1(CPU *cpu) { invalidate_window_scroll(cpu); }
