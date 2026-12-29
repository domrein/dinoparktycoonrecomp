/*
 * office_screen_draw_hook.c - cleaned body of fn_229E8 (linear 0x229E8, 202C:2728).
 *
 * Far. BP saved, no locals. Stack check. The page argument passed by
 * redraw_view_page is not read.
 * Screen draw hook installed as ds:[0x97E3] = 202C:2728 by the office
 * screen setup in office_report_handler (fn_22A6D).
 *
 *   if selected report ds:[0x6338] != 0xFFFF:
 *     office_screen_handler(ds:[0x6338]) (fn_2220C, near call)
 *     ds:[0x6338] = 0xFFFF
 *   if ds:[0xBFDB] != 0:
 *     ds:[0xBFDB] = 0; mark_state_changed();
 *     show_message_box(get_string(0x4A), 0, 0, 0)
 *   if ds:[0x685E] != 0: draw_right_cash_caption() (fn_1D11F)
 *
 * The name office_screen_draw_hook is inferred from behavior. fn_229E8 is a one-line shim.
 *
 * src/recomp/fn_229E8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_229E8(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_229E8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_229E8_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_229E8_00000E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6338), 0xFFFF); /* cmp word ds:[0x6338], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_229E8_000026;   /* je 0x0026 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x6338)); /* push word ds:[0x6338] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2220C(cpu);                           /* call 0xF824 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x6338, (uint16_t)(0xFFFF)); /* mov word ds:[0x6338], 0xFFFF */
// L_fn_229E8_000026:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDB), 0x0); /* cmp word ds:[0xBFDB], 0x0 */
//     if (cc_e(cpu)) goto L_fn_229E8_000055;   /* je 0x0055 */
//     mem_write16(cpu, cpu->ds, 0xBFDB, (uint16_t)(0x0)); /* mov word ds:[0xBFDB], 0x0 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C596(cpu);                           /* call 0B29:1306 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x4A);              /* mov ax, 0x4A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_229E8_000055:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_229E8_000061;   /* je 0x0061 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D11F(cpu);                           /* call 1D0A:007F */
// L_fn_229E8_000061:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define SELECTED_REPORT 0x6338
#define PENDING_MESSAGE 0xBFDB
#define CASH_CAPTION    0x685E

/* Linear 0x229E8. */
void office_screen_draw_hook(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_229E8");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_202C);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SELECTED_REPORT), 0xFFFF);
    if (!cc_e(cpu)) {
        push16(cpu, mem_read16(cpu, cpu->ds, SELECTED_REPORT));
        push16(cpu, SEG_202C);               /* push cs */
        near_call(cpu, fn_2220C);            /* office_screen_handler */
        pop_args(cpu, 0x2);
        mem_write16(cpu, cpu->ds, SELECTED_REPORT, 0xFFFF);
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PENDING_MESSAGE), 0x0);
    if (!cc_e(cpu)) {
        mem_write16(cpu, cpu->ds, PENDING_MESSAGE, 0x0);
        far_call(cpu, SEG_202C, fn_0C596);    /* mark_state_changed */
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        cpu->dx = logic16(cpu, cpu->dx ^ cpu->dx);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->dx);
        cpu->ax = 0x4A;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_195ED);    /* get_string */
        pop_args(cpu, 0x2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_13336);    /* show_message_box */
        pop_args(cpu, 0xA);
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CASH_CAPTION), 0x0);
    if (!cc_e(cpu))
        far_call(cpu, SEG_202C, fn_1D11F);    /* draw_right_cash_caption */

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x229E8: address shim for existing call sites. */
void fn_229E8(CPU *cpu) { office_screen_draw_hook(cpu); }
