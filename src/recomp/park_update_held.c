/*
 * park_update_held.c - cleaned body of fn_0C5D0 (linear 0x0C5D0).
 *
 * Far, no arguments. Entry 0B29:1340. Returns the park-update hold word
 * ds:[DG_UPDATE_HOLD] in AX. The word is not written. mov ax does not
 * change flags, so the flags at exit are the stack-limit compare's flags
 * (or whatever fn_031FF left; the harness stub leaves them).
 *
 * The name park_update_held is inferred from behavior. fn_0C5D0 is a
 * one-line shim.
 *
 * src/recomp/fn_0C5D0_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C5D0(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C5D0");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C5D0_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C5D0_00000B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C60)); /* mov ax, word ds:[0x3C60] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void park_update_held(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("park_update_held");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_0B29);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    cpu->ax = mem_read16(cpu, cpu->ds, DG_UPDATE_HOLD);
    far_return(cpu);
}

void fn_0C5D0(CPU *cpu) { park_update_held(cpu); }
