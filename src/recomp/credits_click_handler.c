/*
 * credits_click_handler.c - cleaned body of fn_193CE (linear 0x193CE, 17E5:157E).
 *
 * Far. Two word arguments from the click callback slot ds:[0x97EB]:
 * hotspot id ss:[bp+6] (unused) and event ss:[bp+8] (1 pointer over,
 * 2 pointer left, 3 click). BP saved, no locals. Stack check.
 * Installed as ds:[0x97EB] = 17E5:157E by the exit sequence fn_19509
 * (state 0x13).
 *
 * Event 3 (click): ds:[0x3C5C] = 0x12, the title screen state. Other
 * events do nothing. AX = 0.
 *
 * The lifted body continued past its retf into a copy of fn_193F2
 * (fade_credits_palette), which has its own entry. Nothing jumps there,
 * so the cleaned body stops at the retf; the copy stays in the comment.
 *
 * The name credits_click_handler is inferred from behavior. fn_193CE is a one-line shim.
 *
 * src/recomp/fn_193CE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_193CE(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_193CE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_193CE_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_193CE_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_193CE_000018;   /* je 0x0018 */
//     goto L_fn_193CE_000020;                  /* jmp 0x0020 */
// L_fn_193CE_000018:;
//     goto L_fn_193CE_00001A;                  /* jmp 0x001A */
// L_fn_193CE_00001A:;
//     mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x12)); /* mov word ds:[0x3C5C], 0x12 */
// L_fn_193CE_000020:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_193CE_00002F;   /* ja 0x002F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_193CE_00002F:;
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

#define ARG_EVENT 0x8   /* hotspot event: 1 pointer over, 2 pointer left, 3 click */

/* Linear 0x193CE. */
void credits_click_handler(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_193CE");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_17E5);

    /* Only a click (event 3) does anything. */
    cpu->ax = bp16(cpu, ARG_EVENT);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (cc_e(cpu)) {
        /* Leave the credits: next state 0x12 (the title screen). */
        mem_write16(cpu, cpu->ds, 0x3C5C, 0x12);
    }

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);   /* xor ax, ax: returns 0 */
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x193CE: address shim for existing call sites. */
void fn_193CE(CPU *cpu) { credits_click_handler(cpu); }
