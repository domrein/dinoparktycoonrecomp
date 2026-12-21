/*
 * dialog_leave_noop.c - cleaned body of fn_135AA (linear 0x135AA).
 *
 * Far, entry 10AE:2ACA, 1 word argument at ss:[bp+0x6] (ignored).
 * Installed by run_dialog (dialog.c) into the screen handler slot at
 * ds:[0x97E3]; fn_0B6CD (recomp_006.c) calls that slot with one word
 * derived from ds:[0x4292], and fn_13638 (recomp_009.c) calls it directly.
 * Checks the stack and returns with every register unchanged (AX is not
 * set).
 *
 * The name dialog_leave_noop is inferred from behavior (no symbols or debug
 * info); the role of slot ds:[0x97E3] is not fully traced. fn_135AA is a
 * one-line shim.
 *
 * src/recomp/fn_135AA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_135AA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_135AA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_135AA_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_135AA_00000E:;
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x135AA. */
void dialog_leave_noop(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("dialog_leave_noop");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x135AA: address shim for existing call sites. */
void fn_135AA(CPU *cpu) { dialog_leave_noop(cpu); }
