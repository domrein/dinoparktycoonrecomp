/*
 * ail_call_0703.c - cleaned body of fn_00502 (linear 0x00502).
 *
 * The name ail_call_0703 is inferred from behavior. fn_00502 is a
 * one-line shim.
 *
 * Far AIL thunk. AX = 0x0703, BX = ss:[bp+6], CX = ss:[bp+8], then
 * int 0x66. BP is restored. retf pops the return address and does not
 * write CS. The two arguments stay on the stack.
 *
 * No direct caller. Dispatch can still enter, and the interrupt result
 * comes back in the registers, so the test compares everything.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_00502(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_00502");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ax = (uint16_t)(0x703);             /* mov ax, 0x703 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void ail_call_0703(CPU *cpu)
{
    uint16_t bx;
    uint16_t cx;

    cpu->cs = SEG_0000;
    RECOMP_ENTER("ail_call_0703");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    bx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
    cx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8));
    cpu->ax = 0x0703;
    cpu->bx = bx;
    cpu->cx = cx;
    int_handler(cpu, 0x66);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_00502(CPU *cpu) { ail_call_0703(cpu); }
