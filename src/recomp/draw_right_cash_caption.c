/*
 * draw_right_cash_caption.c - cleaned body of fn_1D11F (linear 0x1D11F).
 *
 * Far, entry 1D0A:007F. No arguments, no frame (no push bp).
 *
 * Calls draw_centered_caption (fn_1E47D) with (3, 0xFA, 0xBB, 0x35, 9,
 * 0xFA): the cash caption drawn when the view is scrolled fully right
 * (animate_land_screen calls it when DG_SCROLL == SCROLL_MAX 0x140).
 * Constants are kept as in the image.
 *
 * The name draw_right_cash_caption is inferred from behavior. fn_1D11F is
 * a one-line shim.
 *
 * src/recomp/fn_1D11F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1D11F(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D11F");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D11F_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D11F_00000B:;
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E47D(cpu);                           /* call 0x135E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void draw_right_cash_caption(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D11F");
    stack_check(cpu, SEG_1D0A);

    /* draw_centered_caption(3, 0xFA, 0xBB, 0x35, 9, 0xFA) */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xBB);              /* mov ax, 0xBB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFA);              /* mov ax, 0xFA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    far_call(cpu, SEG_1D0A, fn_1E47D);        /* push cs / call near 0x135E */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */
    far_return(cpu);                         /* retf */
}

void fn_1D11F(CPU *cpu) { draw_right_cash_caption(cpu); }
