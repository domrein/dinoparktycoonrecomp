/*
 * bank_offer.c - cleaned body of fn_25852 (linear 0x25852).
 *
 * Far, entry 234B:23A2, no arguments. Three callers, all of which read
 * DX:AX (AX low, DX high) and pass nothing:
 *   fn_2597F displays the pair through fn_258BB;
 *   fn_25E11, when DI == 3 and SI == 0x64, adds it onto DG_LOAN if it
 *   is nonzero;
 *   fn_2DC93 only tests `or ax, dx` and, when nonzero, calls fn_195ED
 *   with zeros and 0x81.
 *
 * DG_VARS is the VARS.DAT far pointer. Var 0 at es:[bx] is the loan unit.
 * Var 83 at es:[bx+0x14C] is the ceiling. DG_LOAN is the current loan.
 * The offer is var 0 when the wrapping sum loan + var 0 is signed-less
 * or equal to the ceiling, and ceiling - loan otherwise. The high word
 * is compared signed and the low word unsigned, which is a signed int32
 * compare. A wrapped sum (both halves 0x7FFFFFFF) takes the less-than
 * path and returns var 0; that is not min(var 0, ceiling - loan).
 *
 * The four frame slots stay, because the sum and the clamp are computed
 * through them. Exit SP is the entry SP plus 4. CS stays SEG_234B.
 *
 * src/recomp/fn_25852_test.c runs a verbatim lifted copy beside this body.
 *
 * The name bank_offer is inferred from behavior. fn_25852 is a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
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

void bank_offer(CPU *cpu)
{
    uint16_t ceiling_hi, ceiling_lo, unit_hi, unit_lo;
    uint16_t loan_hi, loan_lo, sum_hi, sum_lo;
    int clamp;

    cpu->cs = SEG_234B;
    RECOMP_ENTER("bank_offer");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 8);
    stack_check(cpu, SEG_234B);

    /* VARS.DAT. Var 83 is the ceiling; var 0 is the unit still offered. */
    cpu->bx = mem_read16(cpu, cpu->ds, DG_VARS);
    cpu->es = mem_read16(cpu, cpu->ds, (uint16_t)(DG_VARS + 2));
    ceiling_hi = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14E));
    ceiling_lo = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14C));
    set_bp16(cpu, -6, ceiling_hi);
    set_bp16(cpu, -8, ceiling_lo);
    unit_hi = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    unit_lo = mem_read16(cpu, cpu->es, cpu->bx);
    set_bp16(cpu, -2, unit_hi);
    set_bp16(cpu, -4, unit_lo);

    /* sum = loan + var 0, low word first so the carry reaches the high word. */
    loan_hi = mem_read16(cpu, cpu->ds, (uint16_t)(DG_LOAN + 2));
    loan_lo = mem_read16(cpu, cpu->ds, DG_LOAN);
    sum_lo = flags_add16(cpu, loan_lo, bp16(cpu, -4));
    sum_hi = (uint16_t)flags_adc(cpu, loan_hi, bp16(cpu, -2), 16);

    /* Signed int32 compare. jl keeps var 0; jg clamps; equal highs fall
     * through to an unsigned low compare, and jbe keeps var 0. */
    clamp = 0;
    flags_cmp16(cpu, sum_hi, bp16(cpu, -6));
    if (!cc_l(cpu)) {
        if (cc_g(cpu))
            clamp = 1;
        else {
            flags_cmp16(cpu, sum_lo, bp16(cpu, -8));
            if (!cc_be(cpu))
                clamp = 1;
        }
    }
    if (clamp) {
        uint16_t offer_lo = flags_sub16(cpu, bp16(cpu, -8), mem_read16(cpu, cpu->ds, DG_LOAN));
        uint16_t offer_hi = (uint16_t)flags_sbb(cpu, bp16(cpu, -6),
            mem_read16(cpu, cpu->ds, (uint16_t)(DG_LOAN + 2)), 16);
        set_bp16(cpu, -2, offer_hi);
        set_bp16(cpu, -4, offer_lo);
    }

    cpu->dx = bp16(cpu, -2);
    cpu->ax = bp16(cpu, -4);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_25852(CPU *cpu) { bank_offer(cpu); }
