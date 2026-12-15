/*
 * font_line_height.c - cleaned body of fn_10F4A (linear 0x10F4A).
 *
 * Far, no arguments. Entry 10AE:046A. Loads the font far pointer at
 * ds:[DG_TEXT_FONT] and returns the word at offset 0x10 in AX.
 * les and mov do not change flags. Both reads are after the
 * stack-check pushes. The add of 0x10 wraps in 16 bits.
 *
 * The name font_line_height is inferred from behavior. fn_10F4A is a one-line shim.
 *
 * src/recomp/fn_10F4A_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10F4A(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10F4A");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F4A_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F4A_00000B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2DA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2DA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void font_line_height(CPU *cpu)
{
    uint16_t font_off;
    uint16_t font_seg;

    cpu->cs = SEG_10AE;
    RECOMP_ENTER("font_line_height");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
    font_off = mem_read16(cpu, cpu->ds, DG_TEXT_FONT);
    font_seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_TEXT_FONT + 2));
    cpu->bx = font_off;
    cpu->es = font_seg;
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10));
    far_return(cpu);
}

void fn_10F4A(CPU *cpu) { font_line_height(cpu); }
