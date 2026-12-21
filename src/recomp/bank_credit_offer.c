/*
 * bank_credit_offer.c - cleaned body of fn_25852 (linear 0x25852).
 *
 * Far, entry 234B:23A2. No arguments. Frame of 8 bytes:
 *   ss:[bp-0x8]  int32 credit_ceiling = VARS.DAT var 83 (loan ceiling, 5000)
 *   ss:[bp-0x4]  int32 offer         = VARS.DAT var 0  (starting cash/loan,
 *                                     5000; also the loan unit)
 * Returns the offer in DX:AX.
 *
 * VARS.DAT is the far table at ds:0xBFC7 (offset) / ds:0xBFC9 (segment),
 * 91 int32s. The loan balance is the int32 at ds:0xBFBB / ds:0xBFBD.
 *
 * offer = var 0. If loan + var 0 > var 83 (signed 32-bit), the offer is
 * cut to var 83 - loan, i.e. the bank lends at most up to the ceiling.
 * (The result can be negative if the loan already exceeds the ceiling;
 * that is kept as is.)
 *
 * Callers: fn_2597F (bank screen, draws the offer), fn_25E11, and
 * fn_2DC93 area (recomp_014.c:2534), plus dispatch entry 0x25852.
 *
 * The name bank_credit_offer is inferred from behavior. fn_25852 is a
 * one-line shim.
 *
 * src/recomp/fn_25852_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define VARS_PTR        0xBFC7   /* far pointer to the VARS.DAT table */
#define VARS_0_LO       0x000    /* var 0: starting cash / loan unit */
#define VARS_83_LO      0x14C    /* var 83: bank credit ceiling */
#define LOAN_LO         0xBFBB   /* int32 loan balance */
#define LOAN_HI         0xBFBD
#define LOCAL_CEIL_LO   (-0x8)
#define LOCAL_CEIL_HI   (-0x6)
#define LOCAL_OFFER_LO  (-0x4)
#define LOCAL_OFFER_HI  (-0x2)

// Old lifted code, kept for review:
//
// void fn_25852(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_25852");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_25852_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_25852_000011:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14E))); /* mov ax, word es:[bx+0x14E] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14C))); /* mov dx, word es:[bx+0x14C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add dx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 16)); /* adc ax, word ss:[bp+-0x2] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_l(cpu)) goto L_fn_25852_00005F;   /* jl 0x005F */
//     if (cc_g(cpu)) goto L_fn_25852_00004B;   /* jg 0x004B */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
//     if (cc_be(cpu)) goto L_fn_25852_00005F;  /* jbe 0x005F */
// L_fn_25852_00004B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB))); /* sub dx, word ds:[0xBFBB] */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD), 16)); /* sbb ax, word ds:[0xBFBD] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_25852_00005F:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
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

/* Linear 0x25852. */
void bank_credit_offer(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25852");
    push16(cpu, cpu->bp);                        /* push bp */
    cpu->bp = cpu->sp;                           /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8);    /* sub sp, 0x8 */
    stack_check(cpu, SEG_234B);

    /* credit_ceiling = vars[83] */
    load_vars_ptr(cpu);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VARS_83_LO + 2)); /* mov ax, word es:[bx+0x14E] */
    cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VARS_83_LO));     /* mov dx, word es:[bx+0x14C] */
    set_bp16(cpu, LOCAL_CEIL_HI, cpu->ax);        /* mov word ss:[bp+-0x6], ax */
    set_bp16(cpu, LOCAL_CEIL_LO, cpu->dx);        /* mov word ss:[bp+-0x8], dx */

    /* offer = vars[0] */
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VARS_0_LO + 2));  /* mov ax, word es:[bx+0x2] */
    cpu->dx = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + VARS_0_LO));      /* mov dx, word es:[bx] */
    set_bp16(cpu, LOCAL_OFFER_HI, cpu->ax);       /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, LOCAL_OFFER_LO, cpu->dx);       /* mov word ss:[bp+-0x4], dx */

    /* DX:AX = loan + offer (32-bit add). */
    cpu->ax = mem_read16(cpu, cpu->ds, LOAN_HI);  /* mov ax, word ds:[0xBFBD] */
    cpu->dx = mem_read16(cpu, cpu->ds, LOAN_LO);  /* mov dx, word ds:[0xBFBB] */
    cpu->dx = flags_add16(cpu, cpu->dx, bp16(cpu, LOCAL_OFFER_LO)); /* add dx, word ss:[bp+-0x4] */
    cpu->ax = flags_adc(cpu, cpu->ax, bp16(cpu, LOCAL_OFFER_HI), 16); /* adc ax, word ss:[bp+-0x2] */

    /* Signed 32-bit compare of loan + offer with credit_ceiling. */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, LOCAL_CEIL_HI)); /* cmp ax, word ss:[bp+-0x6] */
    int over_ceiling;
    if (cc_l(cpu)) {
        over_ceiling = 0;
    } else if (cc_g(cpu)) {
        over_ceiling = 1;
    } else {
        flags_cmp16(cpu, cpu->dx, bp16(cpu, LOCAL_CEIL_LO)); /* cmp dx, word ss:[bp+-0x8] */
        over_ceiling = !cc_be(cpu);
    }

    if (over_ceiling) {
        /* offer = credit_ceiling - loan */
        cpu->ax = bp16(cpu, LOCAL_CEIL_HI);       /* mov ax, word ss:[bp+-0x6] */
        cpu->dx = bp16(cpu, LOCAL_CEIL_LO);       /* mov dx, word ss:[bp+-0x8] */
        cpu->dx = flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, LOAN_LO)); /* sub dx, word ds:[0xBFBB] */
        cpu->ax = flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, LOAN_HI), 16); /* sbb ax, word ds:[0xBFBD] */
        set_bp16(cpu, LOCAL_OFFER_HI, cpu->ax);   /* mov word ss:[bp+-0x2], ax */
        set_bp16(cpu, LOCAL_OFFER_LO, cpu->dx);   /* mov word ss:[bp+-0x4], dx */
    }

    /* return DX:AX = offer */
    cpu->dx = bp16(cpu, LOCAL_OFFER_HI);          /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = bp16(cpu, LOCAL_OFFER_LO);          /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = cpu->bp;                           /* mov sp, bp */
    cpu->bp = pop16(cpu);                        /* pop bp */
    far_return(cpu);
}

/* 0x25852: address shim for existing call sites. */
void fn_25852(CPU *cpu) { bank_credit_offer(cpu); }
