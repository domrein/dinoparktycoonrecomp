/*
 * message_box_callback.c - cleaned body of fn_1303B (linear 0x1303B).
 *
 * Far, entry 10AE:255B, 2 word arguments: control_id at ss:[bp+0x6],
 * message at ss:[bp+0x8].
 * Dialog callback stored by message_box (fn_130A0) as 10AE:255B in its
 * dialog header.
 *   message 0x32 (paint): set_dialog_pending_control(0xC8) (fn_127F8),
 *       the message box button's id word.
 *   message 3 (control activated):
 *       control_id 2:    set_dialog_result(2) (fn_13622).
 *       control_id 0xC8: dispatch_dialog_callback(2, 3, 0, 0) (fn_127BB),
 *                        i.e. act as if button 2 was activated.
 * Returns AX = 0 in every case.
 *
 * No direct call sites; reached through the stored far pointer and the
 * dispatch entry 0x1303B.
 *
 * The name message_box_callback is inferred from behavior (no symbols or
 * debug info). fn_1303B is a one-line shim.
 *
 * src/recomp/fn_1303B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1303B(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1303B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1303B_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1303B_000012:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_1303B_00002E;   /* je 0x002E */
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_1303B_000021;   /* je 0x0021 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
// L_fn_1303B_000021:;
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127F8(cpu);                           /* call 0xF7BD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
// L_fn_1303B_00002E:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_1303B_00003C;   /* je 0x003C */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     if (cc_e(cpu)) goto L_fn_1303B_000047;   /* je 0x0047 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
// L_fn_1303B_00003C:;
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_13622(cpu);                           /* call 0x05E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
// L_fn_1303B_000047:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0xF780 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
//     goto L_fn_1303B_000060;                  /* jmp 0x0060 */
// L_fn_1303B_000060:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1303B. */
void message_box_callback(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("message_box_callback");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, 0x6);
    stack_check(cpu, SEG_10AE);

    cpu->ax = bp16(cpu, 0x8);
    flags_cmp16(cpu, cpu->ax, 0x3);
    if (!cc_e(cpu)) {
        flags_cmp16(cpu, cpu->ax, 0x32);
        if (cc_e(cpu)) {
            cpu->ax = 0xC8;
            push16(cpu, cpu->ax);
            far_call(cpu, SEG_10AE, fn_127F8);
            pop_args(cpu, 0x2);
        }
    } else {
        cpu->ax = cpu->si;
        flags_cmp16(cpu, cpu->ax, 0x2);
        if (cc_e(cpu)) {
            push16(cpu, cpu->si);
            /* nop */
            far_call(cpu, SEG_10AE, fn_13622);
            pop_args(cpu, 0x2);
        } else {
            flags_cmp16(cpu, cpu->ax, 0xC8);
            if (cc_e(cpu)) {
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
                cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx));
                push16(cpu, cpu->ax);
                push16(cpu, cpu->dx);
                cpu->ax = 0x3;
                push16(cpu, cpu->ax);
                cpu->ax = 0x2;
                push16(cpu, cpu->ax);
                far_call(cpu, SEG_10AE, fn_127BB);
                pop_args(cpu, 0x8);
            }
        }
    }

    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax));
    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1303B: address shim for existing call sites. */
void fn_1303B(CPU *cpu) { message_box_callback(cpu); }
