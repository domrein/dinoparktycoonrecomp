/*
 * draw_bank_figures.c - cleaned body of fn_2597F (linear 0x2597F).
 *
 * Far, entry 234B:24CF. No arguments. Frame of 4 bytes: ss:[bp-0x4]
 * int32 value (monthly payment, credit offer, then the repay cap).
 * SI is saved; it starts at 0x5A and grows by fn_10F4A() + 5 twice, but
 * is never read (kept as is).
 *
 * Called from init_side_walker (fn_25AAD), from setup_bank_screen
 * (fn_25B79) and from fn_25E11.
 *
 *   ds:0x5C3A / ds:0x5C3C  int32 committed cash
 *   ds:0xBFBB / ds:0xBFBD  int32 loan balance
 *   ds:0xBFC7              far pointer to VARS.DAT; var 0 = loan unit
 *
 * Draws, with fn_258BB(value, x1, y1, x2, y2):
 *   committed cash            in (0xF1, 0x7E)-(0x131, 0x88); fn_10F4A()
 *   loan balance              in (0xF1, 0x8E)-(0x131, 0x98); fn_10F4A()
 *   monthly_loan_payment()    in (0xF1, 0x9E)-(0x131, 0xA8)
 *   bank_credit_offer()       in (0x55, 0xB6)-(0x7B, 0xC0)
 *   repay cap = min(min(vars[0], loan), committed cash), signed 32-bit,
 *                             in (0xF7, 0xB6)-(0x11D, 0xC0)
 *
 * The name draw_bank_figures is inferred from behavior. fn_2597F is a
 * one-line shim.
 *
 * src/recomp/fn_2597F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define CASH_LO         0x5C3A
#define CASH_HI         0x5C3C
#define LOAN_LO         0xBFBB
#define LOAN_HI         0xBFBD
#define VARS_PTR        0xBFC7
#define LOCAL_VAL_LO    (-0x4)
#define LOCAL_VAL_HI    (-0x2)

// Old lifted code, kept for review:
//
// void fn_2597F(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_2597F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2597F_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2597F_000012:;
//     cpu->si = (uint16_t)(0x5A);              /* mov si, 0x5A */
//     cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7E);              /* mov ax, 0x7E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C)); /* push word ds:[0x5C3C] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A)); /* push word ds:[0x5C3A] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_258BB(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_258BB(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2E3ED(cpu);                           /* call 28FF:53FD */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xA8);              /* mov ax, 0xA8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9E);              /* mov ax, 0x9E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_258BB(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_25852(cpu);                           /* call 0xFED3 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xC0);              /* mov ax, 0xC0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x55);              /* mov ax, 0x55 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_258BB(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp ax, word ds:[0xBFBD] */
//     if (cc_g(cpu)) goto L_fn_2597F_0000D8;   /* jg 0x00D8 */
//     if (cc_l(cpu)) goto L_fn_2597F_0000CB;   /* jl 0x00CB */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp dx, word ds:[0xBFBB] */
//     if (cc_ae(cpu)) goto L_fn_2597F_0000D8;  /* jae 0x00D8 */
// L_fn_2597F_0000CB:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     goto L_fn_2597F_0000DF;                  /* jmp 0x00DF */
// L_fn_2597F_0000D8:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov dx, word ds:[0xBFBD] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
// L_fn_2597F_0000DF:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
//     if (cc_g(cpu)) goto L_fn_2597F_000101;   /* jg 0x0101 */
//     if (cc_l(cpu)) goto L_fn_2597F_0000F9;   /* jl 0x00F9 */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
//     if (cc_ae(cpu)) goto L_fn_2597F_000101;  /* jae 0x0101 */
// L_fn_2597F_0000F9:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     goto L_fn_2597F_000108;                  /* jmp 0x0108 */
// L_fn_2597F_000101:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
// L_fn_2597F_000108:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xC0);              /* mov ax, 0xC0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x11D);             /* mov ax, 0x11D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xF7);              /* mov ax, 0xF7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_234B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_258BB(cpu);                           /* call 0xFF3C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Call fn_258BB(lo, hi, x1, y1, x2, y2) (push cs / near call). */
static void draw_amount(CPU *cpu, uint16_t lo, uint16_t hi,
                        uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    push16(cpu, y2);
    push16(cpu, x2);
    push16(cpu, y1);
    push16(cpu, x1);
    push16(cpu, hi);
    push16(cpu, lo);
    push16(cpu, SEG_234B);                       /* push cs */
    near_call(cpu, fn_258BB);
    pop_args(cpu, 0xC);                          /* add sp, 0xC */
}

/* si += fn_10F4A() + 5 (SI is not read afterwards). */
static void advance_si(CPU *cpu)
{
    far_call(cpu, SEG_234B, fn_10F4A);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x5);    /* add ax, 0x5 */
    cpu->si = flags_add16(cpu, cpu->si, cpu->ax); /* add si, ax */
}

/* Signed 32-bit compare of DX:AX with a memory dword: returns the
 * relation the lift branches on. */

/* Linear 0x2597F. */
void draw_bank_figures(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_2597F");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4);    /* sub sp, 0x4 */
    push16(cpu, cpu->si);                        /* push si */
    stack_check(cpu, SEG_234B);

    cpu->si = 0x5A;                              /* mov si, 0x5A */

    /* committed cash */
    draw_amount(cpu, mem_read16(cpu, cpu->ds, CASH_LO), mem_read16(cpu, cpu->ds, CASH_HI),
                0xF1, 0x7E, 0x131, 0x88);
    advance_si(cpu);

    /* loan balance */
    draw_amount(cpu, mem_read16(cpu, cpu->ds, LOAN_LO), mem_read16(cpu, cpu->ds, LOAN_HI),
                0xF1, 0x8E, 0x131, 0x98);
    advance_si(cpu);

    /* monthly payment */
    far_call(cpu, SEG_234B, fn_2E3ED);
    set_bp16(cpu, LOCAL_VAL_HI, cpu->dx);        /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_VAL_LO, cpu->ax);        /* mov word ss:[bp+-0x4], ax */
    draw_amount(cpu, bp16(cpu, LOCAL_VAL_LO), cpu->dx, 0xF1, 0x9E, 0x131, 0xA8);

    /* credit offer */
    push16(cpu, SEG_234B);                       /* push cs */
    near_call(cpu, fn_25852);
    set_bp16(cpu, LOCAL_VAL_HI, cpu->dx);        /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_VAL_LO, cpu->ax);        /* mov word ss:[bp+-0x4], ax */
    draw_amount(cpu, bp16(cpu, LOCAL_VAL_LO), cpu->dx, 0x55, 0xB6, 0x7B, 0xC0);

    /* value = (vars[0] < loan) ? vars[0] : loan, signed */
    cpu->bx = mem_read16(cpu, cpu->ds, VARS_PTR); /* les bx, word ds:[0xBFC7] */
    cpu->es = mem_read16(cpu, cpu->ds, VARS_PTR + 2);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word es:[bx+0x2] */
    cpu->dx = mem_read16(cpu, cpu->es, cpu->bx); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LOAN_HI)); /* cmp ax, word ds:[0xBFBD] */
    int unit_ge_loan;
    if (cc_g(cpu)) {
        unit_ge_loan = 1;
    } else if (cc_l(cpu)) {
        unit_ge_loan = 0;
    } else {
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, LOAN_LO)); /* cmp dx, word ds:[0xBFBB] */
        unit_ge_loan = cc_ae(cpu);
    }
    if (!unit_ge_loan) {
        cpu->bx = mem_read16(cpu, cpu->ds, VARS_PTR); /* les bx, word ds:[0xBFC7] */
        cpu->es = mem_read16(cpu, cpu->ds, VARS_PTR + 2);
        cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov dx, word es:[bx+0x2] */
        cpu->ax = mem_read16(cpu, cpu->es, cpu->bx); /* mov ax, word es:[bx] */
    } else {
        cpu->dx = mem_read16(cpu, cpu->ds, LOAN_HI); /* mov dx, word ds:[0xBFBD] */
        cpu->ax = mem_read16(cpu, cpu->ds, LOAN_LO); /* mov ax, word ds:[0xBFBB] */
    }
    set_bp16(cpu, LOCAL_VAL_HI, cpu->dx);        /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_VAL_LO, cpu->ax);        /* mov word ss:[bp+-0x4], ax */

    /* value = (value < committed cash) ? value : committed cash, signed */
    cpu->ax = bp16(cpu, LOCAL_VAL_HI);           /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = bp16(cpu, LOCAL_VAL_LO);           /* mov dx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, CASH_HI)); /* cmp ax, word ds:[0x5C3C] */
    int value_ge_cash;
    if (cc_g(cpu)) {
        value_ge_cash = 1;
    } else if (cc_l(cpu)) {
        value_ge_cash = 0;
    } else {
        flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, CASH_LO)); /* cmp dx, word ds:[0x5C3A] */
        value_ge_cash = cc_ae(cpu);
    }
    if (!value_ge_cash) {
        cpu->dx = bp16(cpu, LOCAL_VAL_HI);       /* mov dx, word ss:[bp+-0x2] */
        cpu->ax = bp16(cpu, LOCAL_VAL_LO);       /* mov ax, word ss:[bp+-0x4] */
    } else {
        cpu->dx = mem_read16(cpu, cpu->ds, CASH_HI); /* mov dx, word ds:[0x5C3C] */
        cpu->ax = mem_read16(cpu, cpu->ds, CASH_LO); /* mov ax, word ds:[0x5C3A] */
    }
    set_bp16(cpu, LOCAL_VAL_HI, cpu->dx);        /* mov word ss:[bp+-0x2], dx */
    set_bp16(cpu, LOCAL_VAL_LO, cpu->ax);        /* mov word ss:[bp+-0x4], ax */
    draw_amount(cpu, bp16(cpu, LOCAL_VAL_LO), cpu->dx, 0xF7, 0xB6, 0x11D, 0xC0);

    cpu->si = pop16(cpu);                        /* pop si */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x2597F: address shim for existing call sites. */
void fn_2597F(CPU *cpu) { draw_bank_figures(cpu); }
