/*
 * start_month_widget_animation (inferred) - linear 0x0B342 (0B29:00B2).
 *
 * Far call, no BP frame, no arguments. Stack check.
 *
 * Stores 0 in the month widget animation frame word ds:[0x3C6F].
 * draw_month_widget (fn_0B37E) skips the animation while that word is -1;
 * otherwise it draws sprite frame + 0x21, increments it, and stores -1 once
 * it reaches 6. Called once, from daily_simulation_step (fn_2DC93) at the
 * end of a month, after the month is incremented.
 *
 * An older unmerged branch (origin/decomp/fn_0B342) named it
 * reset_frame_index; the behavior was re-checked against the lifted code.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_006.c (verbatim): */
// void fn_0B342(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B342");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B342_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B342_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0x0)); /* mov word ds:[0x3C6F], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define DG_MONTH_ANIM  0x3C6F   /* word: month widget animation frame, -1 = none */

/* Linear 0x0B342. */
void start_month_widget_animation(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B342");
    stack_check(cpu, SEG_0B29);

    /* Start the month widget animation at frame 0 (draw_month_widget then
     * steps it 0..5 and stores -1). */
    mem_write16(cpu, cpu->ds, DG_MONTH_ANIM, 0x0);
    far_return(cpu);
}

/* 0x0B342: address shim for existing call sites. */
void fn_0B342(CPU *cpu) { start_month_widget_animation(cpu); }
