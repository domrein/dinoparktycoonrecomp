/*
 * show_message_box_callback.c - cleaned body of fn_132F8 (linear 0x132F8).
 *
 * Far, entry 10AE:2818, 2 word arguments: control_id at ss:[bp+0x6],
 * message at ss:[bp+0x8].
 * Dialog callback stored by show_message_box (fn_13336) as 10AE:2818 in
 * its dialog header. On message 3 (control activated), if control_id is 2
 * or 4 (the message box buttons), calls set_dialog_result(control_id)
 * (fn_13622), which stores it in ds:[0x42A6] so run_dialog ends. Returns
 * AX = 0 in every case.
 *
 * No direct call sites; reached through the stored far pointer and the
 * dispatch entry 0x132F8.
 *
 * The name show_message_box_callback is inferred from behavior (no symbols
 * or debug info). fn_132F8 is a one-line shim.
 *
 * src/recomp/fn_132F8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_132F8(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_132F8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_132F8_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_132F8_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_132F8_00001E;   /* je 0x001E */
//     goto L_fn_132F8_000039;                  /* jmp 0x0039 */
//     goto L_fn_132F8_000039;                  /* jmp 0x0039 */
// L_fn_132F8_00001E:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_132F8_00002C;   /* je 0x002C */
//     flags_cmp16(cpu, cpu->ax, 0x4);          /* cmp ax, 0x4 */
//     if (cc_e(cpu)) goto L_fn_132F8_00002C;   /* je 0x002C */
//     goto L_fn_132F8_000039;                  /* jmp 0x0039 */
// L_fn_132F8_00002C:;
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13622(cpu);                           /* call 0x032A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_132F8_000039;                  /* jmp 0x0039 */
//     goto L_fn_132F8_000039;                  /* jmp 0x0039 */
// L_fn_132F8_000039:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x132F8. */
void show_message_box_callback(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("show_message_box_callback");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, 0x6);
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0x8);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (cc_e(cpu)) {
        cpu->ax = cpu->si;
        flags_cmp16(cpu, cpu->ax, 0x2);
        if (!cc_e(cpu))
            flags_cmp16(cpu, cpu->ax, 0x4);
        if (cc_e(cpu)) {
            push16(cpu, cpu->si);
            /* nop */
            far_call(cpu, SEG_10AE, fn_13622);
            pop_args(cpu, 0x2);
        }
    }

    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x132F8: address shim for existing call sites. */
void fn_132F8(CPU *cpu) { show_message_box_callback(cpu); }
