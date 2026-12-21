/*
 * confirm_cancel_purchases.c - cleaned body of fn_1D600 (linear 0x1D600).
 *
 * Far, entry 1D0A:0560. No arguments. Saves SI. Returns AX:
 *   1 = OK to cancel / leave, 0 = stay (the player said no).
 *
 * Working cash is the int32 at ds:0xBAD4 / ds:0xBAD6 (balance while
 * shopping); committed cash is the int32 at ds:0x5C3A / ds:0x5C3C (the
 * balance before shopping). If the two are equal nothing was bought or
 * sold in this trip, so return 1 without asking. Otherwise ask
 * STRINGS.DAT 0xD0 ("Are you sure you want to cancel all purchases
 * made?") through get_string fn_195ED(0xD0, 0, 0, 1) and the message box
 * fn_13336, and return 1 only if the answer is 2.
 *
 * Callers: fn_1DFF3 (land purchases, recomp_011.c), fn_1F773 (food shop,
 * recomp_011.c) and fn_23B05 (store, recomp_012.c), each on the cancel
 * button; the cancel only goes ahead when this returns nonzero. Also
 * dispatch entry 0x1D600.
 *
 * The name confirm_cancel_purchases is inferred from behavior (string
 * 0xD0 and the callers). fn_1D600 is a one-line shim.
 *
 * src/recomp/fn_1D600_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define WORKING_CASH_LO   0xBAD4   /* int32 working cash (while shopping) */
#define WORKING_CASH_HI   0xBAD6
#define COMMITTED_CASH_LO 0x5C3A   /* int32 committed cash / bank balance */
#define COMMITTED_CASH_HI 0x5C3C

// Old lifted code, kept for review:
//
// void fn_1D600(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D600");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D600_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D600_00000C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_ne(cpu)) goto L_fn_1D600_000024;  /* jne 0x0024 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_ne(cpu)) goto L_fn_1D600_000024;  /* jne 0x0024 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D600_000024:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0xD0);              /* mov ax, 0xD0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x2);          /* cmp si, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1D600_000050;  /* jne 0x0050 */
//     cpu->si = (uint16_t)(0x1);               /* mov si, 0x1 */
//     goto L_fn_1D600_000052;                  /* jmp 0x0052 */
// L_fn_1D600_000050:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1D600_000052:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1D600. */
void confirm_cancel_purchases(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D600");
    push16(cpu, cpu->si);                        /* push si */
    stack_check(cpu, SEG_1D0A);

    /* Compare working cash with committed cash, high word first. */
    cpu->ax = mem_read16(cpu, cpu->ds, WORKING_CASH_HI); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = mem_read16(cpu, cpu->ds, WORKING_CASH_LO); /* mov dx, word ds:[0xBAD4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI)); /* cmp ax, word ds:[0x5C3C] */
    int cash_unchanged = 0;
    if (cc_e(cpu)) {
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO)); /* cmp dx, word ds:[0x5C3A] */
        cash_unchanged = cc_e(cpu);
    }

    if (cash_unchanged) {
        cpu->ax = 0x1;                           /* mov ax, 0x1 */
        cpu->si = pop16(cpu);                    /* pop si */
        far_return(cpu);
        return;
    }

    /* get_string(0xD0, 0, 0, 1) -> far pointer DX:AX, then message box. */
    cpu->ax = 0x1;                               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                        /* push ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    push16(cpu, cpu->ax);                        /* push ax */
    push16(cpu, cpu->dx);                        /* push dx */
    cpu->ax = 0xD0;                              /* mov ax, 0xD0 */
    push16(cpu, cpu->ax);                        /* push ax */
    far_call(cpu, SEG_1D0A, fn_195ED);
    pop_args(cpu, 0x2);                          /* add sp, 0x2 */
    push16(cpu, cpu->dx);                        /* push dx */
    push16(cpu, cpu->ax);                        /* push ax */
    far_call(cpu, SEG_1D0A, fn_13336);
    pop_args(cpu, 0xA);                          /* add sp, 0xA */

    cpu->si = cpu->ax;                           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0x2);              /* cmp si, 0x2 */
    if (cc_e(cpu))
        cpu->si = 0x1;                           /* mov si, 0x1 */
    else
        cpu->si = logic16(cpu, (uint16_t)(cpu->si ^ cpu->si)); /* xor si, si */
    cpu->ax = cpu->si;                           /* mov ax, si */
    cpu->si = pop16(cpu);                        /* pop si */
    far_return(cpu);
}

/* 0x1D600: address shim for existing call sites. */
void fn_1D600(CPU *cpu) { confirm_cancel_purchases(cpu); }
