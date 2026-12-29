/*
 * park_view_intro_click_handler.c - cleaned body of fn_18C63 (linear 0x18C63, 17E5:0E13).
 *
 * Far. Two word arguments from the click callback slot ds:[0x97EB]:
 * hotspot id ss:[bp+6] (unused) and event ss:[bp+8] (1 pointer over,
 * 2 pointer left, 3 click). BP saved, no locals. Stack check.
 * Installed as ds:[0x97EB] = 17E5:0E13 by start_park_view (state 17).
 *
 * Event 3 (click): ds:[0xBB42] = 1 (countdown), and if ds:[0xBB1A] < 0x19
 * (signed) ds:[0xBB1A] = 0x19. Other events do nothing. AX = 0.
 * The body is identical to fn_1898A (screen_mode_2_click_handler).
 *
 * The name park_view_intro_click_handler is inferred from behavior. fn_18C63 is a one-line shim.
 *
 * src/recomp/fn_18C63_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_18C63(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_18C63");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_18C63_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_18C63_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_18C63_000018;   /* je 0x0018 */
//     goto L_fn_18C63_00002F;                  /* jmp 0x002F */
// L_fn_18C63_000018:;
//     goto L_fn_18C63_00001A;                  /* jmp 0x001A */
// L_fn_18C63_00001A:;
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x1)); /* mov word ds:[0xBB42], 0x1 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
//     if (cc_ge(cpu)) goto L_fn_18C63_00002F;  /* jge 0x002F */
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x19)); /* mov word ds:[0xBB1A], 0x19 */
//     goto L_fn_18C63_00002F;                  /* jmp 0x002F */
// L_fn_18C63_00002F:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_EVENT 0x8   /* hotspot event: 1 pointer over, 2 pointer left, 3 click */

/* Linear 0x18C63. */
void park_view_intro_click_handler(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18C63");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_17E5);

    /* Only a click (event 3) does anything. */
    cpu->ax = bp16(cpu, ARG_EVENT);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (cc_e(cpu)) {
        /* End the countdown on the next tick, and skip ahead to step 0x19 if still before it. */
        mem_write16(cpu, cpu->ds, 0xBB42, 0x1);
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19);
        if (!cc_ge(cpu))
            mem_write16(cpu, cpu->ds, 0xBB1A, 0x19);
    }

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);   /* xor ax, ax: returns 0 */
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x18C63: address shim for existing call sites. */
void fn_18C63(CPU *cpu) { park_view_intro_click_handler(cpu); }
