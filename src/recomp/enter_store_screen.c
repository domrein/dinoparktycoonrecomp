/*
 * enter_store_screen.c - cleaned body of fn_23AAE (linear 0x23AAE).
 *
 * Far, entry 234B:05FE. No arguments, no frame. Stack check. Returns 0.
 *
 * Screen enter hook of the store screen: installed as ds:[0x97EF] =
 * 234B:05FE by setup_store_screen (fn_24532). The lifter left it after
 * show_store_tab's retf.
 *
 *   ds:[0x3C69] = 2; ds:[0x686E] = 0; ds:[0x686C] = 0
 *   fn_04FB8(ds:0x6895, ds:0x689D, 8)
 *   show_store_tab(ds:[0x685C]) (push cs / near call)
 *   draw_all_land_slots(); ds:[0x685E] = 0; ds:[0xBA92] = 0; fn_08F75()
 *
 * Name inferred from behavior. fn_23AAE is a one-line shim.
 *
 * src/recomp/fn_23AAE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_23AAE(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_23AAE");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_23936_000183;   /* ja 0x0183 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_23936_000183:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x2)); /* mov word ds:[0x3C69], 0x2 */
//     mem_write16(cpu, cpu->ds, 0x686E, (uint16_t)(0x0)); /* mov word ds:[0x686E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x686C, (uint16_t)(0x0)); /* mov word ds:[0x686C], 0x0 */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6895);            /* mov ax, 0x6895 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x685C)); /* push word ds:[0x685C] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_23936(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D591(cpu);                           /* call 1D0A:04F1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define SCREEN_KIND     0x3C69
#define STORE_SEL_686E  0x686E
#define STORE_SEL_686C  0x686C
#define STORE_TAB       0x685C
#define STORE_BUSY      0x685E
#define BANNER_TIMER    0xBA92
#define PATH_6895       0x6895
#define PATH_689D       0x689D

/* Linear 0x23AAE. */
void enter_store_screen(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_23AAE");
    stack_check(cpu, SEG_202C);

    mem_write16(cpu, cpu->ds, SCREEN_KIND, 0x2);
    mem_write16(cpu, cpu->ds, STORE_SEL_686E, 0x0);
    mem_write16(cpu, cpu->ds, STORE_SEL_686C, 0x0);
    cpu->ax = 0x8;
    push16(cpu, cpu->ax);                            /* 8 */
    push16(cpu, cpu->ds);
    cpu->ax = PATH_689D;
    push16(cpu, cpu->ax);                            /* ds:0x689D */
    push16(cpu, cpu->ds);
    cpu->ax = PATH_6895;
    push16(cpu, cpu->ax);                            /* ds:0x6895 */
    far_call(cpu, SEG_202C, fn_04FB8);
    pop_args(cpu, 0xA);
    push16(cpu, mem_read16(cpu, cpu->ds, STORE_TAB));
    push16(cpu, SEG_202C);                           /* push cs */
    near_call(cpu, fn_23936);                        /* show_store_tab */
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_202C, fn_1D591);               /* draw_all_land_slots */
    mem_write16(cpu, cpu->ds, STORE_BUSY, 0x0);
    mem_write16(cpu, cpu->ds, BANNER_TIMER, 0x0);
    far_call(cpu, SEG_202C, fn_08F75);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);       /* return 0 */
    far_return(cpu);
}

/* 0x23AAE: address shim for existing call sites. */
void fn_23AAE(CPU *cpu) { enter_store_screen(cpu); }
