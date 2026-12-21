/*
 * set_dialog_result.c - cleaned body of fn_13622 (linear 0x13622).
 *
 * Far, entry 10AE:2B42, 1 word argument: result at ss:[bp+0x6].
 * Writes result into ds:[0x42A6], the active dialog's exit/return word
 * read by run_dialog and show_message_box.
 *
 * Callers: escape_menu_callback (recomp_007.c), recomp_013.c, and other
 * dialog callbacks.
 *
 * The name set_dialog_result is inferred from behavior (no symbols or debug
 * info). fn_13622 is a one-line shim.
 *
 * src/recomp/fn_13622_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_13622(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_13622");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13622_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13622_00000E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ds, 0x42A6, (uint16_t)(cpu->ax)); /* mov word ds:[0x42A6], ax */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x13622. */
void set_dialog_result(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("set_dialog_result");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0x6);
    mem_write16(cpu, cpu->ds, 0x42A6, cpu->ax);

    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x13622: address shim for existing call sites. */
void fn_13622(CPU *cpu) { set_dialog_result(cpu); }
