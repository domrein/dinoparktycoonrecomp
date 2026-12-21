/*
 * font_height.c - cleaned body of fn_10F4A (linear 0x10F4A).
 *
 * Far, entry 10AE:046A. No arguments, no frame (no push bp).
 *
 * Returns AX = word +0x10 of the current font record, the far pointer
 * ds:[0xA2DA]:[0xA2DC]. Callers (wrap_text_lines, message_box, list and
 * type-1 controls, ...) use it as the line height of the current font.
 * ES:BX is left pointing at the font record.
 *
 * The name font_height is inferred from behavior. fn_10F4A is a one-line
 * shim.
 *
 * src/recomp/fn_10F4A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_TEXT_FONT  0xA2DA  /* far pointer: current font record */
#define FONT_HEIGHT   0x10    /* font record +0x10: line height */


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

void font_height(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F4A");
    stack_check(cpu, SEG_10AE);

    /* AX = current font record[+0x10] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_TEXT_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_TEXT_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_HEIGHT))); /* mov ax, word es:[bx+0x10] */
    far_return(cpu);                         /* retf */
}

void fn_10F4A(CPU *cpu) { font_height(cpu); }
