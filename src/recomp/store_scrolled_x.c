/*
 * store_scrolled_x.c - cleaned body of fn_24896 (linear 0x24896).
 *
 * The name store_scrolled_x is inferred from behavior. fn_24896 is a
 * one-line shim.
 *
 * Far, SEG_234B, no arguments. Stack check, then
 * es:[bx+0x6EF] = DG_CENTER_X + DG_SCROLL, where bx:es is the far
 * pointer at ds:0x91D1. The add is the 16-bit add, flags included.
 *
 * Three near callers (fn_248B2, fn_2508C, fn_256B5), each push cs
 * first. None reads AX, BX, or ES. fn_256B5's following dec keeps CF.
 * Dispatch can still enter, so the test compares everything.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_24896(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24896");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24896_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24896_00000B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB22)); /* mov ax, word ds:[0xBB22] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6EF], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void store_scrolled_x(CPU *cpu)
{
    uint16_t obj;
    uint16_t obj_seg;

    cpu->cs = SEG_234B;
    RECOMP_ENTER("store_scrolled_x");
    /* Compiler stack check. The overflow call runs when the limit is
     * not above SP. The compare's flags are replaced by the add. */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_234B);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    obj = mem_read16(cpu, cpu->ds, 0x91D1);
    obj_seg = mem_read16(cpu, cpu->ds, 0x91D3);
    cpu->bx = obj;
    cpu->es = obj_seg;
    cpu->ax = mem_read16(cpu, cpu->ds, DG_CENTER_X);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_SCROLL));
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), cpu->ax);
    far_return(cpu);
}

void fn_24896(CPU *cpu) { store_scrolled_x(cpu); }
