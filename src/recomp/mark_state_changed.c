/*
 * mark_state_changed.c - cleaned body of fn_0C596 (linear 0x0C596).
 *
 * Far, entry 0B29:1306. No arguments, no frame (no push bp).
 *
 * Marks the game state as changed: word ds:[0x3C60] = 1 and word
 * ds:[0x3D17] incremented. Both words are written to and read from save
 * files (write_save_game, read_save_game). Called when leaving screens
 * such as the store, auction, top ten, snapshot and picture view, and by
 * reset_park_session_state.
 *
 * The name mark_state_changed is inferred from behavior. fn_0C596 is a
 * one-line shim.
 *
 * src/recomp/fn_0C596_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_STATE_CHANGED 0x3C60 /* word: set to 1 here; saved in save files */
#define DG_CHANGE_COUNT  0x3D17 /* word: incremented here; saved in save files */


// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0C596(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C596");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C596_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C596_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3D17] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void mark_state_changed(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C596");
    stack_check(cpu, SEG_0B29);

    mem_write16(cpu, cpu->ds, DG_STATE_CHANGED, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
    mem_write16(cpu, cpu->ds, DG_CHANGE_COUNT, inc16(cpu, mem_read16(cpu, cpu->ds, DG_CHANGE_COUNT))); /* inc word ds:[0x3D17] */
    far_return(cpu);                         /* retf */
}

void fn_0C596(CPU *cpu) { mark_state_changed(cpu); }
