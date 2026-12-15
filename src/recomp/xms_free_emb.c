/*
 * xms_free_emb.c - cleaned body of fn_2FCF9 (linear 0x2FCF9).
 *
 * The name xms_free_emb is inferred from behavior. fn_2FCF9 is a
 * one-line shim.
 *
 * Near, SEG_2EE1:0x0EE9. Four instructions: load the XMS handle from
 * ds:[DG_XMS_HANDLE], set AH to 0x0A (free extended-memory block), call
 * the driver through the far pointer at ds:[DG_XMS_ENTRY], near ret.
 * AL is left as it arrived. The driver's register results are the
 * function's results; this body does not read them.
 *
 * The far pointer is read after the two pushes, matching the lift.
 * The pushed return IP is 0xFFFF, the lift's stand-in. dispatch_far
 * drops those four bytes on a miss; a hit's retf drops them.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_015.c), kept for review:
//
// void fn_2FCF9(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FCF9");
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7498)); /* mov dx, word ds:[0x7498] */
//     cpu->ah = (uint8_t)(0xA);                /* mov ah, 0xA */
//     { uint16_t _o=0x749C; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x749C] */
//     cpu->sp += 2; return;                    /* ret */
// }

/* XMS function 0x0A: free the extended-memory block whose handle is in DX.
 * AH is set with a byte move, so AL survives into the driver. The near
 * ret drops the caller's return word and leaves IP where the caller
 * planted it. */
void xms_free_emb(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("xms_free_emb");
    cpu->dx = mem_read16(cpu, cpu->ds, DG_XMS_HANDLE);
    cpu->ah = 0x0A;
    push16(cpu, SEG_2EE1);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu,
        mem_read16(cpu, cpu->ds, (uint16_t)(DG_XMS_ENTRY + 2)),
        mem_read16(cpu, cpu->ds, DG_XMS_ENTRY));
    cpu->sp += 2;
}

void fn_2FCF9(CPU *cpu) { xms_free_emb(cpu); }
