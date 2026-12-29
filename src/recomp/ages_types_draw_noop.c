/*
 * ages_types_draw_noop.c - cleaned body of fn_2768D (linear 0x2768D, 2742:026D).
 *
 * Far. BP saved, no locals. Stack check.
 * Screen draw hook installed as ds:[0x97E3] = 2742:026D by the ages screen
 * (fn_27764), the types screen (fn_27879) and the whatare screen (fn_27A52).
 * run_view_event_loop calls that slot with one word argument (the page),
 * which this body does not read.
 * Checks the stack and returns with every register unchanged (AX is not set).
 *
 * The lifted body sets cpu->cs = SEG_2619 although the entry is in segment
 * 2742; kept as lifted.
 *
 * The name ages_types_draw_noop is inferred from behavior. fn_2768D is a one-line shim.
 *
 * src/recomp/fn_2768D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2768D(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2768D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2768D_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2768D_00000E:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x2768D. */
void ages_types_draw_noop(CPU *cpu)
{
    cpu->cs = SEG_2619;                       /* as lifted */
    RECOMP_ENTER("fn_2768D");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_2619);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x2768D: address shim for existing call sites. */
void fn_2768D(CPU *cpu) { ages_types_draw_noop(cpu); }
