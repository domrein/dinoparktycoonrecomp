/*
 * warn_cart_overspent.c - cleaned body of fn_1D5B1 (linear 0x1D5B1).
 *
 * Far, entry 1D0A:0511. No arguments, no frame (no push bp). Returns AX:
 *   1 = OK, 0 = the cart is overspent.
 *
 * Working cash is the int32 at ds:0xBAD4 (low) / ds:0xBAD6 (high): the
 * balance while the player is shopping. Committed cash is the int32 at
 * ds:0x5C3A / ds:0x5C3C, the balance from before the shopping started.
 * If working cash < 0 (signed) and committed cash >= 0 (signed), this
 * shopping trip spent more than the player had: show STRINGS.DAT 0x99
 * ("Hey there! Where do ya think you're going? You don't have enough
 * cash for all this! Return some items or cancel your order.") through
 * get_string fn_195ED(0x99, 0, 0, 0) and the message box fn_13336, and
 * return 0. Otherwise return 1. If committed cash was already negative
 * there is no warning.
 *
 * Quirk kept: the two low-word tests against 0 (`cmp low, 0; jae` and
 * `cmp low, 0; jb`) can never take the "negative" side, because an
 * unsigned word is never below 0. They are harmless: a value whose high
 * word is 0 is never negative.
 *
 * Callers: fn_1DFF3 (land purchases, recomp_011.c), fn_1F773 (food shop,
 * recomp_011.c) and fn_23B05 (store, recomp_012.c), each on the "done"
 * button, which is skipped when this returns 0; and dispatch 0x1D5B1.
 *
 * The name warn_cart_overspent is inferred from behavior (string 0x99 and
 * the callers). fn_1D5B1 is a one-line shim.
 *
 * src/recomp/fn_1D5B1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define WORKING_CASH_LO   0xBAD4   /* int32 working cash (while shopping) */
#define WORKING_CASH_HI   0xBAD6
#define COMMITTED_CASH_LO 0x5C3A   /* int32 committed cash / bank balance */
#define COMMITTED_CASH_HI 0x5C3C

// Old lifted code, kept for review:
//
// void fn_1D5B1(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D5B1");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D5B1_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D5B1_00000B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
//     if (cc_g(cpu)) goto L_fn_1D5B1_00004B;   /* jg 0x004B */
//     if (cc_l(cpu)) goto L_fn_1D5B1_00001B;   /* jl 0x001B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
//     if (cc_ae(cpu)) goto L_fn_1D5B1_00004B;  /* jae 0x004B */
// L_fn_1D5B1_00001B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
//     if (cc_l(cpu)) goto L_fn_1D5B1_00004B;   /* jl 0x004B */
//     if (cc_ne(cpu)) goto L_fn_1D5B1_00002B;  /* jne 0x002B */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
//     if (cc_b(cpu)) goto L_fn_1D5B1_00004B;   /* jb 0x004B */
// L_fn_1D5B1_00002B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x99);              /* mov ax, 0x99 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_13336(cpu);                           /* call 10AE:2856 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1D5B1_00004B:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x1D5B1. */
void warn_cart_overspent(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D5B1");
    stack_check(cpu, SEG_1D0A);

    /* Signed 32-bit test: is working cash < 0? */
    int working_negative;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_HI), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) {
        working_negative = 0;                    /* high word > 0 */
    } else if (cc_l(cpu)) {
        working_negative = 1;                    /* high word < 0 */
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, WORKING_CASH_LO), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
        working_negative = !cc_ae(cpu);          /* never true, see header */
    }

    int warn = 0;
    if (working_negative) {
        /* Signed 32-bit test: is committed cash < 0? */
        int committed_negative;
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_HI), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
        if (cc_l(cpu)) {
            committed_negative = 1;
        } else if (cc_ne(cpu)) {
            committed_negative = 0;              /* high word > 0 */
        } else {
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, COMMITTED_CASH_LO), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
            committed_negative = cc_b(cpu);      /* never true, see header */
        }
        warn = !committed_negative;
    }

    if (warn) {
        /* get_string(0x99, 0, 0, 0) -> far pointer DX:AX, then message box. */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = 0x99;                          /* mov ax, 0x99 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_195ED);
        pop_args(cpu, 0x2);                      /* add sp, 0x2 */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_1D0A, fn_13336);
        pop_args(cpu, 0xA);                      /* add sp, 0xA */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        far_return(cpu);
        return;
    }

    cpu->ax = 0x1;                               /* mov ax, 0x1 */
    far_return(cpu);
}

/* 0x1D5B1: address shim for existing call sites. */
void fn_1D5B1(CPU *cpu) { warn_cart_overspent(cpu); }
