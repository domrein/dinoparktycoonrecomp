/*
 * draw_cash_caption.c - cleaned body of fn_20319 (linear 0x20319, 1D0A:3279).
 *
 * Far, no arguments, no frame. Stack check.
 * Called near (push cs / call near) twice from update_coin_counter
 * (fn_205B0): once in state 4 when the counter reaches 10, and once at the
 * end of every call.
 *
 * draw_centered_caption(3, 0x3E, 5, 0x32, 9, 0x49) (fn_1E47D): mode 3,
 * left x 0x3E, y 5, span 0x32, then 9 and 0x49 passed on. That callee draws
 * the formatted cash ds:[0xBAD4] centered in the span.
 *
 * The name draw_cash_caption is inferred from behavior. fn_20319 is a one-line shim.
 *
 * src/recomp/fn_20319_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20319(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_20319");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20319_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20319_00000B:;
//     cpu->ax = (uint16_t)(0x49);              /* mov ax, 0x49 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1E47D(cpu);                           /* call 1D0A:13DD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x20319. */
void draw_cash_caption(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_20319");
    stack_check(cpu, SEG_1D0A);

    cpu->ax = 0x49;
    push16(cpu, cpu->ax);
    cpu->ax = 0x9;
    push16(cpu, cpu->ax);
    cpu->ax = 0x32;
    push16(cpu, cpu->ax);
    cpu->ax = 0x5;
    push16(cpu, cpu->ax);
    cpu->ax = 0x3E;
    push16(cpu, cpu->ax);
    cpu->ax = 0x3;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_1D0A, fn_1E47D);    /* draw_centered_caption */
    pop_args(cpu, 0xC);
    far_return(cpu);
}

/* 0x20319: address shim for existing call sites. */
void fn_20319(CPU *cpu) { draw_cash_caption(cpu); }
