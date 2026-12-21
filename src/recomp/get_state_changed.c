/*
 * get_state_changed.c - cleaned body of fn_0C5D0 (linear 0x0C5D0).
 *
 * Far, entry 0B29:1340. No arguments, no frame (no push bp). Stack check.
 *
 * Returns the state-changed flag word ds:[0x3C60] in AX, the flag set by
 * mark_state_changed (fn_0C596) and cleared by unmark_state_changed
 * (fn_0C5AC). Callers include run_view_event_loop (fn_0B73A) and
 * run_game_state_machine (state 18 loops while it is nonzero).
 *
 * The name get_state_changed is inferred from behavior. fn_0C5D0 is a
 * one-line shim.
 *
 * src/recomp/fn_0C5D0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_STATE_CHANGED 0x3C60 /* word: state-changed flag; saved in save files */
// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C5D0(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C5D0");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C5D0_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C5D0_00000B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C60)); /* mov ax, word ds:[0x3C60] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void get_state_changed(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5D0");
    stack_check(cpu, SEG_0B29);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_STATE_CHANGED); /* mov ax, word ds:[0x3C60] */
    far_return(cpu);                         /* retf */
}

void fn_0C5D0(CPU *cpu) { get_state_changed(cpu); }
