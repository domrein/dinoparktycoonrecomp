/*
 * set_dialog_pending_control.c - cleaned body of fn_127F8 (linear 0x127F8).
 *
 * Far, entry 10AE:1D18, 1 word argument: control_id at ss:[bp+0x6].
 * Stores control_id into ds:[0x42C8], the dialog toolkit's pending control
 * word. run_dialog (dialog.c) starts it at 0xFFFF ("none"); the dialog
 * event handler fn_1280E, when it is not 0xFFFF, looks that control up,
 * and if it is a type-7 (text) control sends it message 3 through
 * fn_135BA, then resets ds:[0x42C8] to 0xFFFF.
 *
 * Callers: fn_1303B (message_box_callback, with 0xC8), fn_2954F
 * (recomp_013.c, with 0x66), and the dispatch entry 0x127F8.
 *
 * The name set_dialog_pending_control is inferred from behavior (no symbols
 * or debug info). fn_127F8 is a one-line shim.
 *
 * src/recomp/fn_127F8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_127F8(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_127F8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_127F8_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_127F8_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x42C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x42C8], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x127F8. */
void set_dialog_pending_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("set_dialog_pending_control");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0x6);
    mem_write16(cpu, cpu->ds, 0x42C8, cpu->ax);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x127F8: address shim for existing call sites. */
void fn_127F8(CPU *cpu) { set_dialog_pending_control(cpu); }
