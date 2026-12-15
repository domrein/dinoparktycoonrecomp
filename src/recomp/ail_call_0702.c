/*
 * ail_call_0702.c - cleaned body of fn_004F3 (linear 0x004F3).
 *
 * Far, SEG_0000. AX is set to 0x0702, the one argument at [bp+6] is
 * loaded into BX, and int 0x66 runs. The frame is torn down and retf
 * leaves the argument word for the caller.
 *
 * The name ail_call_0702 is inferred from behavior (no symbols or debug
 * info). fn_004F3 is a one-line shim.
 *
 * src/recomp/fn_004F3_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_004F3(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_004F3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ax = (uint16_t)(0x702);             /* mov ax, 0x702 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void ail_call_0702(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("ail_call_0702");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->ax = 0x0702;
    cpu->bx = arg16(cpu, 6);
    int_handler(cpu, 0x66);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_004F3(CPU *cpu) { ail_call_0702(cpu); }
