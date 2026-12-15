/*
 * return_zero.c - cleaned body of fn_127EA (linear 0x127EA).
 *
 * Far, no arguments. Entry 10AE:1D0A. Stack check, then xor ax, ax, then
 * retf. AX is 0. The logic flags replace the compare's flags. The gen
 * file calls this a screen enter the lifter first left after fn_127BB's
 * retf. That tail stays in fn_127BB; it does not run.
 *
 * The name return_zero is inferred from behavior. fn_127EA is a one-line
 * shim.
 *
 * src/recomp/fn_127EA_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_127EA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_127EA");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_127BB_00003A;   /* ja 0x003A */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_127BB_00003A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void return_zero(CPU *cpu)
{
    uint16_t zero;
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("return_zero");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    zero = (uint16_t)(cpu->ax ^ cpu->ax);
    flags_logic16(cpu, zero);
    cpu->ax = zero;
    far_return(cpu);
}

void fn_127EA(CPU *cpu) { return_zero(cpu); }
