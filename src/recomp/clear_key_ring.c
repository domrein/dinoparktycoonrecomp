/*
 * clear_key_ring.c - cleaned body of fn_07C26 (linear 0x07C26).
 *
 * The name clear_key_ring is inferred from behavior. fn_07C26 is a
 * one-line shim.
 *
 * Far, SEG_07AC, no arguments. Zeroes the scancode-ring producer index
 * (DG_KEY_TAIL, ds:0x144) and the consumer index (DG_KEY_HEAD, ds:0x146)
 * with DS set to DGROUP 0x3020, then restores the caller's DS. Equal
 * indices mean the ring is empty. The 16-byte buffer at 0x148 and the
 * held-key bytes at 0x158 are not touched.
 *
 * Two far callers, fn_13638 and text_edit (recomp_009.c). Neither reads
 * AX or the flags. Dispatch can still enter, so the test compares
 * everything.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_07C26(CPU *cpu)
// {
//     cpu->cs = SEG_07AC;
//     RECOMP_ENTER("fn_07C26");
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
//     mem_write16(cpu, cpu->ds, 0x144, (uint16_t)(cpu->ax)); /* mov word ds:[0x144], ax */
//     mem_write16(cpu, cpu->ds, 0x146, (uint16_t)(cpu->ax)); /* mov word ds:[0x146], ax */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void clear_key_ring(CPU *cpu)
{
    uint16_t saved_ds;

    cpu->cs = SEG_07AC;
    RECOMP_ENTER("clear_key_ring");
    push16(cpu, cpu->ds);
    cpu->ax = 0x3020;
    cpu->ds = cpu->ax;
    cpu->ax = 0;
    mem_write16(cpu, cpu->ds, DG_KEY_TAIL, cpu->ax);
    mem_write16(cpu, cpu->ds, DG_KEY_HEAD, cpu->ax);
    saved_ds = pop16(cpu);
    cpu->ds = saved_ds;
    far_return(cpu);
}

void fn_07C26(CPU *cpu) { clear_key_ring(cpu); }
