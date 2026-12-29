/*
 * enter_ages_picture_screen.c - cleaned body of fn_2763E (linear 0x2763E).
 *
 * Far, no arguments, no frame. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 2742:021E by the ages screen (fn_27764).
 * The lifted body of show_picture_page (fn_275D2) runs past its retf into this
 * entry, so its labels carry the name fn_275D2.
 *
 *   ds:[0xA8B8] = 1
 *   set_icon_state(6, 0) (fn_0BF31)
 *   picture file ds:[0xBE48]:ds:[0xBE46] = ds:0x6BD1 "ages.pic"; ds:[0xBE56] = 0x4 (page count)
 *   fade_out_palette() (fn_0F5C8)
 *   show_picture_page(0) (fn_275D2, near call)
 *   ds:[0x3C58] = ds:[0x3DEE] = 0 (scroll)
 *   refresh_back_window() (fn_0C1F6)
 *   returns 0
 *
 * The name enter_ages_picture_screen is inferred from the "ages.pic" file name it sets.
 * fn_2763E is a one-line shim.
 *
 * src/recomp/fn_2763E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2763E(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2763E");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_275D2_000077;   /* ja 0x0077 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_275D2_000077:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
//     mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BD1)); /* mov word ds:[0xBE46], 0x6BD1 */
//     mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x4)); /* mov word ds:[0xBE56], 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_275D2(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PAGE_DIRTY    0xA8B8
#define PAGE_FILE_OFF 0xBE46
#define PAGE_FILE_SEG 0xBE48
#define PAGE_COUNT    0xBE56
#define PIC_NAME      0x6BD1  /* "ages.pic" */
#define SCROLL_X      0x3C58
#define DG_SCROLL     0x3DEE

/* Linear 0x2763E. */
void enter_ages_picture_screen(CPU *cpu)
{
    cpu->cs = SEG_2619;                       /* as lifted (the entry is 2742:021E) */
    RECOMP_ENTER("fn_2763E");
    stack_check(cpu, SEG_2619);
    mem_write16(cpu, cpu->ds, PAGE_DIRTY, 0x1); /* mov word ds:[0xA8B8], 0x1 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x6;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_2619, fn_0BF31);          /* set_icon_state */
    pop_args(cpu, 0x4);
    mem_write16(cpu, cpu->ds, PAGE_FILE_SEG, cpu->ds);
    mem_write16(cpu, cpu->ds, PAGE_FILE_OFF, PIC_NAME);
    mem_write16(cpu, cpu->ds, PAGE_COUNT, 0x4);
    far_call(cpu, SEG_2619, fn_0F5C8);          /* fade_out_palette */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, SEG_2619);                      /* push cs */
    near_call(cpu, fn_275D2);                /* show_picture_page */
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    mem_write16(cpu, cpu->ds, SCROLL_X, cpu->ax);
    mem_write16(cpu, cpu->ds, DG_SCROLL, cpu->ax);
    far_call(cpu, SEG_2619, fn_0C1F6);          /* refresh_back_window */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    far_return(cpu);
}

/* 0x2763E: address shim for existing call sites. */
void fn_2763E(CPU *cpu) { enter_ages_picture_screen(cpu); }
