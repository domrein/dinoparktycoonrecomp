/*
 * clear_draw_list.c - cleaned body of fn_141ED (linear 0x141ED).
 *
 * Far, entry 13C5:059D. No arguments, no frame (no push bp).
 *
 * memset(far ds:[0xA490], 0xFF, 0x960). The list at far ds:[0xA490] holds
 * 10-byte entries; fn_1426B finds a free entry (word +0 == 0xFFFF) and
 * fn_14211 walks 0xDC entries drawing those in use, so filling with 0xFF
 * marks every entry free.
 *
 * The name clear_draw_list is inferred from behavior. fn_141ED is a
 * one-line shim.
 *
 * src/recomp/fn_141ED_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_DRAW_LIST_OFF 0xA490 /* far pointer: draw list */
#define DG_DRAW_LIST_SEG 0xA492
#define DRAW_LIST_BYTES  0x960  /* 240 entries of 10 bytes */


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_141ED(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_141ED");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_141ED_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_141ED_00000B:;
//     cpu->ax = (uint16_t)(0x960);             /* mov ax, 0x960 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA492)); /* push word ds:[0xA492] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA490)); /* push word ds:[0xA490] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void clear_draw_list(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_141ED");
    stack_check(cpu, SEG_13C5);

    /* memset(far ds:[0xA490], 0xFF, 0x960): every 10-byte entry starts 0xFFFF (free) */
    cpu->ax = (uint16_t)(DRAW_LIST_BYTES);   /* mov ax, 0x960 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_DRAW_LIST_SEG)); /* push word ds:[0xA492] */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_DRAW_LIST_OFF)); /* push word ds:[0xA490] */
    far_call(cpu, SEG_13C5, fn_05000);        /* call 0000:5000 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    far_return(cpu);                         /* retf */
}

void fn_141ED(CPU *cpu) { clear_draw_list(cpu); }
