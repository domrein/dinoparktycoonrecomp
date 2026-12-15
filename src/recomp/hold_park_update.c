/*
 * hold_park_update.c - cleaned body of fn_0C596 (linear 0x0C596).
 *
 * Far, no arguments. Entry 0B29:1306. Stores 1 at ds:[DG_UPDATE_HOLD]
 * and increments ds:[DG_HOLD_COUNT]. mov does not change flags. inc
 * sets the arithmetic flags and then restores the carry from before
 * the increment. Both writes are after the stack-check pushes.
 *
 * The name hold_park_update is inferred from behavior. fn_0C596 is a one-line shim.
 *
 * src/recomp/fn_0C596_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C596(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C596");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C596_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C596_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3D17] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void hold_park_update(CPU *cpu)
{
    int saved_cf;
    uint16_t count;

    cpu->cs = SEG_0B29;
    RECOMP_ENTER("hold_park_update");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    mem_write16(cpu, cpu->ds, DG_UPDATE_HOLD, 1);
    saved_cf = cf(cpu);
    count = (uint16_t)flags_add16(cpu, mem_read16(cpu, cpu->ds, DG_HOLD_COUNT), 1);
    mem_write16(cpu, cpu->ds, DG_HOLD_COUNT, count);
    if (saved_cf)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
    far_return(cpu);
}

void fn_0C596(CPU *cpu) { hold_park_update(cpu); }
