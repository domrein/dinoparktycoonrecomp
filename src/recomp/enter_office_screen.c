/*
 * enter_office_screen.c - cleaned body of fn_228FB (linear 0x228FB, 202C:263B).
 *
 * Far, no arguments, no frame. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 202C:263B by the office
 * screen setup in office_report_handler (fn_22A6D). Also called near from
 * office_report_handler when control 2 leaves the office screen.
 *
 *   ds:[0x3C69] = 1; office page ds:[0x6254] = 0xFFFF; ds:[0x685E] = 0
 *   setup_screen_hotspots() (fn_20A85, near call)
 *   fn_08F75()
 *   if ds:[0x6256] != 0:
 *     office_screen_handler(9) (fn_2220C, near call)
 *     input mode ds:[0x3C5A] = 0xB; ds:[0x6256] = 0
 *   else:
 *     DG_SCROLL ds:[0x3DEE] = 0
 *   set_item_records_byte(-1, 0) (fn_1A4A6)
 *   select_font(0)
 *   returns 0
 *
 * The name enter_office_screen is inferred from behavior. fn_228FB is a one-line shim.
 *
 * src/recomp/fn_228FB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_228FB(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_228FB");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_228FB_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_228FB_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x6254, (uint16_t)(0xFFFF)); /* mov word ds:[0x6254], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_20A85(cpu);                           /* call 0xE18A */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6256), 0x0); /* cmp word ds:[0x6256], 0x0 */
//     if (cc_e(cpu)) goto L_fn_228FB_000046;   /* je 0x0046 */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2220C(cpu);                           /* call 0xF911 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0x3C5A, (uint16_t)(0xB)); /* mov word ds:[0x3C5A], 0xB */
//     mem_write16(cpu, cpu->ds, 0x6256, (uint16_t)(0x0)); /* mov word ds:[0x6256], 0x0 */
//     goto L_fn_228FB_00004C;                  /* jmp 0x004C */
// L_fn_228FB_000046:;
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
// L_fn_228FB_00004C:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A4A6(cpu);                           /* call 1984:0C66 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define HOTSPOT_MODE  0x3C69
#define OFFICE_PAGE   0x6254
#define CASH_CAPTION  0x685E
#define PAGE_DIRTY    0x6256
#define INPUT_MODE    0x3C5A
#define DG_SCROLL     0x3DEE

/* Linear 0x228FB. */
void enter_office_screen(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_228FB");
    stack_check(cpu, SEG_202C);

    mem_write16(cpu, cpu->ds, HOTSPOT_MODE, 0x1);
    mem_write16(cpu, cpu->ds, OFFICE_PAGE, 0xFFFF);
    mem_write16(cpu, cpu->ds, CASH_CAPTION, 0x0);
    push16(cpu, SEG_202C);                   /* push cs */
    near_call(cpu, fn_20A85);                /* setup_screen_hotspots */
    far_call(cpu, SEG_202C, fn_08F75);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, PAGE_DIRTY), 0x0);
    if (!cc_e(cpu)) {
        cpu->ax = 0x9;
        push16(cpu, cpu->ax);
        push16(cpu, SEG_202C);               /* push cs */
        near_call(cpu, fn_2220C);            /* office_screen_handler(9) */
        pop_args(cpu, 0x2);
        mem_write16(cpu, cpu->ds, INPUT_MODE, 0xB);
        mem_write16(cpu, cpu->ds, PAGE_DIRTY, 0x0);
    } else {
        mem_write16(cpu, cpu->ds, DG_SCROLL, 0x0);
    }
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_1A4A6);        /* set_item_records_byte */
    pop_args(cpu, 0x4);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10F17);        /* select_font(0) */
    pop_args(cpu, 0x2);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    far_return(cpu);
}

/* 0x228FB: address shim for existing call sites. */
void fn_228FB(CPU *cpu) { enter_office_screen(cpu); }
