/*
 * picture_text_draw_hook_noop.c - cleaned body of fn_26290 (linear 0x26290).
 *
 * Far, entry 2619:0100. BP saved. Stack check. Does nothing else.
 * Screen draw hook installed as ds:[0x97E3] = 2619:0100 by
 * start_picture_screen and enter_text_screen.
 *
 * Name inferred from behavior. fn_26290 is a one-line shim.
 *
 * src/recomp/fn_26290_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_26290(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_26290");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26290_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26290_00000E:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x26290. */
void picture_text_draw_hook_noop(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_26290");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_234B);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x26290: address shim for existing call sites. */
void fn_26290(CPU *cpu) { picture_text_draw_hook_noop(cpu); }
