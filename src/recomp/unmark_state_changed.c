/*
 * unmark_state_changed.c - cleaned body of fn_0C5AC (linear 0x0C5AC).
 *
 * Far, entry 0B29:131C. No arguments, no frame. Stack check.
 *
 * The inverse of mark_state_changed (fn_0C596): decrements the change
 * count ds:[0x3D17] unless it is 0; when the count is then 0, clears the
 * state-changed flag ds:[0x3C60]. park_tick_and_click calls it in a loop
 * while fn_0C5D0 (which returns ds:[0x3C60]) is nonzero. Both words are
 * saved in save files.
 *
 * The name unmark_state_changed is inferred from behavior. fn_0C5AC is a one-line
 * shim.
 *
 * src/recomp/fn_0C5AC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_STATE_CHANGED 0x3C60 /* word: set to 1 by mark_state_changed; saved in save files */
#define DG_CHANGE_COUNT  0x3D17 /* word: incremented by mark_state_changed; saved in save files */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C5AC(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C5AC");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C5AC_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C5AC_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0C5AC_000016;   /* je 0x0016 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3D17] */
// L_fn_0C5AC_000016:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0C5AC_000023;  /* jne 0x0023 */
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x0)); /* mov word ds:[0x3C60], 0x0 */
// L_fn_0C5AC_000023:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void unmark_state_changed(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5AC");
    stack_check(cpu, SEG_0B29);

    /* Undo one mark_state_changed: decrement the change count unless it is
     * already 0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_CHANGE_COUNT), 0x0); /* cmp word ds:[0x3D17], 0x0 */
    if (!cc_e(cpu))                          /* je 0x0016 */
        mem_write16(cpu, cpu->ds, DG_CHANGE_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, DG_CHANGE_COUNT))); /* dec word ds:[0x3D17] */

    /* No marks left: the state is no longer changed */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_CHANGE_COUNT), 0x0); /* cmp word ds:[0x3D17], 0x0 */
    if (cc_e(cpu))                           /* jne 0x0023 */
        mem_write16(cpu, cpu->ds, DG_STATE_CHANGED, (uint16_t)(0x0)); /* mov word ds:[0x3C60], 0x0 */
    far_return(cpu);                         /* retf */
}

void fn_0C5AC(CPU *cpu) { unmark_state_changed(cpu); }
