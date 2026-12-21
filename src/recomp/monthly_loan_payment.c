/*
 * monthly_loan_payment.c - cleaned body of fn_2E3ED (linear 0x2E3ED).
 *
 * Far, entry 28FF:53FD. No arguments. Frame of 4 bytes:
 *   ss:[bp-0x4]  int32 payment (low at bp-0x4, high at bp-0x2)
 * Returns the payment in DX:AX.
 *
 * Loan balance: int32 at ds:0xBFBB / ds:0xBFBD.
 * VARS.DAT: far table at ds:0xBFC7 / ds:0xBFC9.
 *   var 0  (+0x000) starting cash / loan unit (5000)
 *   var 80 (+0x140) monthly payment per loan unit (165)
 *
 * payment = ceil(loan / var 0) * var 80, computed as
 *   units = (loan % var 0 > 0) ? 1 : 0      (fn_0173E signed remainder)
 *   units += loan / var 0                   (fn_0172F signed quotient)
 *   payment = units * var 80                (fn_0163F 32-bit multiply,
 *                                            DX:AX * CX:BX)
 * The round-up only happens for a positive remainder, so a negative
 * loan (if one ever occurs) is not rounded away from zero.
 *
 * The long-math helpers are Pascal (retf 8 / the multiply pops nothing
 * extra here), so there is no add sp after these calls.
 *
 * Callers: fn_2597F (bank screen shows the payment), fn_2DC93 (the
 * simulation step charges it; recomp_014.c), plus dispatch 0x2E3ED.
 *
 * The name monthly_loan_payment is inferred from behavior. fn_2E3ED is a
 * one-line shim.
 *
 * src/recomp/fn_2E3ED_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define VARS_PTR       0xBFC7   /* far pointer to the VARS.DAT table */
#define LOAN_LO        0xBFBB   /* int32 loan balance */
#define LOAN_HI        0xBFBD
#define LOCAL_PAY_LO   (-0x4)
#define LOCAL_PAY_HI   (-0x2)

// Old lifted code, kept for review:
//
// void fn_2E3ED(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2E3ED");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2E3ED_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2E3ED_000011:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0173E(cpu);                           /* call 0000:173E */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_l(cpu)) goto L_fn_2E3ED_000038;   /* jl 0x0038 */
//     if (cc_g(cpu)) goto L_fn_2E3ED_000033;   /* jg 0x0033 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_be(cpu)) goto L_fn_2E3ED_000038;  /* jbe 0x0038 */
// L_fn_2E3ED_000033:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_2E3ED_00003A;                  /* jmp 0x003A */
// L_fn_2E3ED_000038:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_2E3ED_00003A:;
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0172F(cpu);                           /* call 0000:172F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142))); /* mov cx, word es:[bx+0x142] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140))); /* mov bx, word es:[bx+0x140] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0163F(cpu);                           /* call 0000:163F */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* les bx, dword ds:[0xBFC7]: ES:BX = VARS.DAT table. */
static void load_vars_ptr(CPU *cpu)
{
    cpu->bx = mem_read16(cpu, cpu->ds, VARS_PTR);
    cpu->es = mem_read16(cpu, cpu->ds, VARS_PTR + 2);
}

/* Push vars[0] (high, low) then the loan (high, low): the argument frame
 * of the signed 32-bit divide helpers, which compute loan op vars[0]. */
static void push_loan_and_unit(CPU *cpu)
{
    load_vars_ptr(cpu);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));                  /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, LOAN_HI));                  /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, LOAN_LO));                  /* push word ds:[0xBFBB] */
}

/* Linear 0x2E3ED. */
void monthly_loan_payment(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E3ED");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);    /* sub sp, 0x4 */
    stack_check(cpu, SEG_28FF);

    /* units = (loan % vars[0] > 0) ? 1 : 0 */
    push_loan_and_unit(cpu);
    far_call(cpu, SEG_28FF, fn_0173E);
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx | cpu->dx)); /* or dx, dx */
    int remainder_positive;
    if (cc_l(cpu)) {
        remainder_positive = 0;                  /* remainder < 0 (high word < 0) */
    } else if (cc_g(cpu)) {
        remainder_positive = 1;                  /* high word > 0 */
    } else {
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax | cpu->ax)); /* or ax, ax */
        remainder_positive = !cc_be(cpu);
    }
    cpu->ax = remainder_positive ? 0x1 : 0x0;    /* mov ax, 0x1 / xor ax, ax */
    if (!remainder_positive)
        flags_logic16(cpu, 0);                   /* the xor ax, ax sets flags */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    set_bp16(cpu, LOCAL_PAY_HI, cpu->dx);         /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_PAY_LO, cpu->ax);         /* mov word ss:[bp+-0x4], ax */

    /* units += loan / vars[0] */
    push_loan_and_unit(cpu);
    far_call(cpu, SEG_28FF, fn_0172F);
    set_bp16(cpu, LOCAL_PAY_LO, flags_add16(cpu, bp16(cpu, LOCAL_PAY_LO), cpu->ax)); /* add word ss:[bp+-0x4], ax */
    set_bp16(cpu, LOCAL_PAY_HI, flags_adc(cpu, bp16(cpu, LOCAL_PAY_HI), cpu->dx, 16)); /* adc word ss:[bp+-0x2], dx */

    /* payment = units * vars[80] */
    load_vars_ptr(cpu);
    cpu->cx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142)); /* mov cx, word es:[bx+0x142] */
    cpu->bx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140)); /* mov bx, word es:[bx+0x140] */
    cpu->dx = bp16(cpu, LOCAL_PAY_HI);            /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = bp16(cpu, LOCAL_PAY_LO);            /* mov ax, word ss:[bp+-0x4] */
    far_call(cpu, SEG_28FF, fn_0163F);
    set_bp16(cpu, LOCAL_PAY_HI, cpu->dx);         /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_PAY_LO, cpu->ax);         /* mov word ss:[bp+-0x4], ax */

    /* DX:AX = payment, left as the multiply returned it. */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x2E3ED: address shim for existing call sites. */
void fn_2E3ED(CPU *cpu) { monthly_loan_payment(cpu); }
