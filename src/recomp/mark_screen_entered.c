/*
 * mark_screen_entered.c - cleaned body of fn_266F3 (linear 0x266F3).
 *
 * Far, no arguments. Entry 2619:0563. Stores 1 at ds:[DG_SCREEN_ENTERED]
 * and clears AX. mov does not change flags. xor sets the logic flags
 * and leaves AF as the compare left it. The store is after the
 * stack-check pushes.
 *
 * The name mark_screen_entered is inferred from behavior. fn_266F3 is a one-line shim.
 *
 * src/recomp/fn_266F3_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_266F3(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_266F3");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26544_0001BA:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void mark_screen_entered(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("mark_screen_entered");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_2619);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    mem_write16(cpu, cpu->ds, DG_SCREEN_ENTERED, 1);
    flags_logic16(cpu, 0);
    cpu->ax = 0;
    far_return(cpu);
}

void fn_266F3(CPU *cpu) { mark_screen_entered(cpu); }
