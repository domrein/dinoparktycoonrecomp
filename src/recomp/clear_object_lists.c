/*
 * clear_object_lists.c - cleaned body of fn_0BB0B (linear 0x0BB0B).
 *
 * Far, SEG_0B29, no arguments. Zeros the object-record count and the
 * icon-list count, and sets the current group index to 0xFFFF. The
 * stores are movs, so the flags left by the stack check survive.
 *
 * The name clear_object_lists is inferred from behavior. fn_0BB0B is a
 * one-line shim.
 *
 * src/recomp/fn_0BB0B_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0BB0B(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0BB0B");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0BB0B_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0BB0B_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(0x0)); /* mov word ds:[0x3C54], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(0x0)); /* mov word ds:[0x3C56], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(0xFFFF)); /* mov word ds:[0x95F3], 0xFFFF */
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

void clear_object_lists(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("clear_object_lists");
    stack_check(cpu);
    mem_write16(cpu, cpu->ds, DG_OBJ_COUNT, 0);
    mem_write16(cpu, cpu->ds, DG_ICON_COUNT, 0);
    mem_write16(cpu, cpu->ds, DG_OBJ_GROUP, 0xFFFF);
    far_return(cpu);
}

void fn_0BB0B(CPU *cpu) { clear_object_lists(cpu); }
