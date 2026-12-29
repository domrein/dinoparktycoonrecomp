/*
 * enter_whatare_picture_screen.c - cleaned body of fn_2796E (linear 0x2796E, 2742:054E).
 *
 * Far, no arguments, no frame. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 2742:054E by the whatare
 * screen (fn_27A52). The lifted body of draw_types_page (fn_27925) runs past
 * its retf into this entry, so its labels carry the name fn_27925.
 *
 *   set_icon_state(6, 0) (fn_0BF31)
 *   ds:[0x6BBC] = 0 (page)
 *   fade_out_palette() (fn_0F5C8)
 *   draw_types_page() (fn_27925, near call)
 *   ds:[0x3C58] = ds:[0x3DEE] = 0 (scroll)
 *   refresh_back_window() (fn_0C1F6)
 *   returns 0
 *
 * The lifted body sets cpu->cs = SEG_2619 although the entry is in segment
 * 2742; kept as lifted (cs is pushed for the stack check and the near call).
 *
 * The name enter_whatare_picture_screen is inferred from the screen that
 * installs it (fn_27A52 loads ds:0x6BED "whatare.pic"). fn_2796E is a one-line shim.
 *
 * src/recomp/fn_2796E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2796E(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2796E");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27925_000054;   /* ja 0x0054 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27925_000054:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(0x0)); /* mov word ds:[0x6BBC], 0x0 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27925(cpu);                           /* call 0x0000 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PAGE       0x6BBC  /* current page, 0-based */
#define SCROLL_X   0x3C58
#define DG_SCROLL  0x3DEE

/* Linear 0x2796E. */
void enter_whatare_picture_screen(CPU *cpu)
{
    cpu->cs = SEG_2619;                       /* as lifted (the entry is 2742:054E) */
    RECOMP_ENTER("fn_2796E");
    stack_check(cpu, SEG_2619);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x6;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0BF31);        /* set_icon_state */
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, PAGE, 0x0);
    far_call(cpu, SEG_2619, fn_0F5C8);        /* fade_out_palette */
    push16(cpu, SEG_2619);                   /* push cs */
    near_call(cpu, fn_27925);                /* draw_types_page */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    mem_write16(cpu, cpu->ds, SCROLL_X, cpu->ax);
    mem_write16(cpu, cpu->ds, DG_SCROLL, cpu->ax);
    far_call(cpu, SEG_2619, fn_0C1F6);        /* refresh_back_window */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    far_return(cpu);
}

/* 0x2796E: address shim for existing call sites. */
void fn_2796E(CPU *cpu) { enter_whatare_picture_screen(cpu); }
