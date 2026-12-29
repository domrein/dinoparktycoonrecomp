/*
 * fade_credits_palette.c - cleaned body of fn_193F2 (linear 0x193F2, 17E5:15A2).
 *
 * No frame, no arguments. Stack check. Called by a near call (push cs)
 * from step_credits_slide (fn_1941C) once per frame while the slide
 * countdown ds:[0xBA90] is non-zero.
 *
 * One fade step of palette entries 0x27..0xEF:
 *   step_palette_toward(ds:0x9ABF current, ds:0xBB44 target, 0x27, 0xEF, 1)
 * step_credits_slide first saves the palette ds:0x9ABF to ds:0xBB44, then
 * writes the new slide's colours into entries 0x27..0xEF of ds:0x9ABF, so
 * each call moves those entries one step back toward the saved palette.
 *
 * The name fade_credits_palette is inferred from behavior. fn_193F2 is a
 * one-line shim.
 *
 * src/recomp/fn_193F2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_193F2(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_193F2");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_193F2_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_193F2_00000B:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xEF);              /* mov ax, 0xEF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x27);              /* mov ax, 0x27 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB44);            /* mov ax, 0xBB44 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_26707(cpu);                           /* call 2619:0577 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x193F2. */
void fade_credits_palette(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_193F2");
    stack_check(cpu, SEG_17E5);

    cpu->ax = 0x1;                  /* step */
    push16(cpu, cpu->ax);
    cpu->ax = 0xEF;                 /* last entry */
    push16(cpu, cpu->ax);
    cpu->ax = 0x27;                 /* first entry */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0xBB44;               /* target palette */
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0x9ABF;               /* current palette */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_17E5, fn_26707);   /* step_palette_toward */
    pop_args(cpu, 0xE);
    far_return(cpu);
}

/* 0x193F2: address shim for existing call sites. */
void fn_193F2(CPU *cpu) { fade_credits_palette(cpu); }
