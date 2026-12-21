/*
 * sum_year_ledger.c - cleaned body of fn_21E45 (linear 0x21E45).
 *
 * Far, entry 202C:1B85. Arguments:
 *   ss:[bp+6]:[bp+8]  far pointer to int32[year slot][12] ledger
 *   ss:[bp+0xA]       year slot (0 = current year)
 * Frame of 8 bytes: pointer [bp-4]/[bp-2], sum [bp-8]/[bp-6].
 * SI (month count) and DI (year slot) saved. Returns DX:AX = sum.
 * Called from the report drawing fn_21F3B.
 *
 *   count = year slot == 0 ? month ds:[0xCCFE] : 12
 *   sum = 0; p = pointer + year slot * 0x30
 *   for i = 0; i < count (signed); i++: sum += int32 *p, p += 4
 *
 * Name inferred from behavior. fn_21E45 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_21E45(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_21E45");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_21E45_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_21E45_000016:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_21E45_000020;  /* jne 0x0020 */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov si, word ds:[0xCCFE] */
//     goto L_fn_21E45_000023;                  /* jmp 0x0023 */
// L_fn_21E45_000020:;
//     cpu->si = (uint16_t)(0xC);               /* mov si, 0xC */
// L_fn_21E45_000023:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x30);              /* mov dx, 0x30 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     { uint16_t _r = cpu->cx ^ cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* xor cx, cx */
//     goto L_fn_21E45_000061;                  /* jmp 0x0061 */
// L_fn_21E45_000046:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx))); /* add dx, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 16)); /* adc ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4))); /* add word ss:[bp+-0x4], 0x4 */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
// L_fn_21E45_000061:;
//     flags_cmp16(cpu, cpu->cx, cpu->si);      /* cmp cx, si */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_21E45_000046;   /* jl 0x0046 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov dx, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_OFF          0x6    /* far pointer to int32[year][12]: offset */
#define ARG_SEG          0x8    /* ... segment */
#define ARG_YEAR_OFF     0xA    /* year slot; 0 = current year */
#define LOCAL_PTR_SEG    (-0x2)
#define LOCAL_PTR_OFF    (-0x4)
#define LOCAL_SUM_HI     (-0x6)
#define LOCAL_SUM_LO     (-0x8)
#define MONTH            0xCCFE
#define MONTHS_PER_YEAR  0xC

#define LES_LOCAL(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }

/* Linear 0x21E45. */
void sum_year_ledger(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21E45");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x8);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_YEAR_OFF);
    stack_check(cpu, SEG_202C);

    /* Current year slot: months so far; earlier slots: all 12 months. */
    cpu->di = logic16(cpu, cpu->di | cpu->di);
    if (!cc_ne(cpu)) {
        cpu->si = mem_read16(cpu, cpu->ds, MONTH);
    } else {
        cpu->si = MONTHS_PER_YEAR;
    }
    set_bp16(cpu, LOCAL_SUM_HI, 0x0);
    set_bp16(cpu, LOCAL_SUM_LO, 0x0);
    cpu->ax = cpu->di;
    cpu->dx = 0x30;
    imul16(cpu, cpu->dx);
    cpu->dx = bp16(cpu, ARG_SEG);
    cpu->bx = bp16(cpu, ARG_OFF);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    set_bp16(cpu, LOCAL_PTR_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_PTR_OFF, cpu->bx);
    cpu->cx = logic16(cpu, cpu->cx ^ cpu->cx);
    while (1) {
        flags_cmp16(cpu, cpu->cx, cpu->si);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        LES_LOCAL(LOCAL_PTR_OFF);
        cpu->ax = bp16(cpu, LOCAL_SUM_HI);
        cpu->dx = bp16(cpu, LOCAL_SUM_LO);
        cpu->dx = flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->es, cpu->bx));
        cpu->ax = flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 16);
        set_bp16(cpu, LOCAL_SUM_HI, cpu->ax);
        set_bp16(cpu, LOCAL_SUM_LO, cpu->dx);
        set_bp16(cpu, LOCAL_PTR_OFF, flags_add16(cpu, bp16(cpu, LOCAL_PTR_OFF), 0x4));
        cpu->cx = inc16(cpu, cpu->cx);
    }
    cpu->dx = bp16(cpu, LOCAL_SUM_HI);
    cpu->ax = bp16(cpu, LOCAL_SUM_LO);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x21E45: address shim for existing call sites. */
void fn_21E45(CPU *cpu) { sum_year_ledger(cpu); }
