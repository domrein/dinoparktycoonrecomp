/*
 * set_rect_fill_rows.c - cleaned body of fn_1092C (linear 0x1092C).
 *
 * Far, entry 0F0B:187C. One word argument ss:[bp+6]. No saved registers,
 * no locals. Stack check.
 *
 * Stores the argument into word ds:[0x4293] (the line/row count used by
 * fill_rect_rows fn_0F905 and fill_rect_cols fn_0F7E9).
 *
 * The name set_rect_fill_rows is inferred from behavior. fn_1092C is a
 * one-line shim.
 *
 * src/recomp/fn_1092C_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_ROWS        0x6
#define DG_RECT_ROWS    0x4293  /* line count for fill_rect_rows / fill_rect_cols */


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1092C(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_1092C");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1092C_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1092C_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x4293, (uint16_t)(cpu->ax)); /* mov word ds:[0x4293], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void set_rect_fill_rows(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_1092C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    stack_check(cpu, SEG_0F0B);

    cpu->ax = bp16(cpu, ARG_ROWS);           /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, DG_RECT_ROWS, cpu->ax); /* mov word ds:[0x4293], ax */

    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1092C(CPU *cpu) { set_rect_fill_rows(cpu); }
