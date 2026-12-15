/*
 * Fidelity test for fn_25852. The lifted body is copied verbatim as
 * fn_25852_lifted. Harness: src/recomp/test/harness.h (full CPU, full
 * memory, event log). fn_031FF is the recording stub.
 *
 * The offer is also checked against a wrapping uint32 add and a signed
 * int32 compare, so this file fails if that reading of the image is wrong
 * even while both sides are still the lifted copy.
 *
 * CLEANED is the lifted copy until the cleaned body lands, then the
 * cleaned function.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED fn_25852_lifted

static void fn_25852_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_25852");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_25852_000011;   /* ja 0x0011 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_25852_000011:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14E))); /* mov ax, word es:[bx+0x14E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14C))); /* mov dx, word es:[bx+0x14C] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* add dx, word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 16)); /* adc ax, word ss:[bp+-0x2] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
    if (cc_l(cpu)) goto L_fn_25852_00005F;   /* jl 0x005F */
    if (cc_g(cpu)) goto L_fn_25852_00004B;   /* jg 0x004B */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp dx, word ss:[bp+-0x8] */
    if (cc_be(cpu)) goto L_fn_25852_00005F;  /* jbe 0x005F */
L_fn_25852_00004B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB))); /* sub dx, word ds:[0xBFBB] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD), 16)); /* sbb ax, word ds:[0xBFBD] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_25852_00005F:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

enum { DS_ = 0x2000, SS_ = 0x5000, SP0 = 0x8000, VARS_SEG = 0x3000, ENTRY_IP = 0x23A2 };

/* SP after push bp / sub sp,8, from SP0 before the far frame. */
enum { SP_AFTER_SUB = 0x7FF2, SP_AT_STUB = 0x7FEE };

static uint32_t offer_of(uint32_t unit, uint32_t ceiling, uint32_t loan)
{
    uint32_t sum = unit + loan;
    if ((int32_t)sum <= (int32_t)ceiling)
        return unit;
    return ceiling - loan;
}

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static void one(uint32_t unit, uint32_t ceiling, uint32_t loan,
                uint16_t vars_off, uint16_t lim, uint16_t ret_ip)
{
    CPU cpu;
    memset(&cpu, 0, sizeof cpu);
    cpu.ax = fid_rand16();
    cpu.bx = fid_rand16();
    cpu.cx = fid_rand16();
    cpu.dx = fid_rand16();
    cpu.si = fid_rand16();
    cpu.di = fid_rand16();
    cpu.bp = fid_rand16();
    cpu.ds = DS_;
    cpu.es = fid_rand16();
    cpu.fs = fid_rand16();
    cpu.gs = fid_rand16();
    cpu.cs = fid_rand16();
    cpu.ss = SS_;
    cpu.sp = SP0;
    cpu.ip = ENTRY_IP;
    cpu.flags = (uint16_t)(0x0002 | (fid_rand16() & (FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF | FLAG_DF)));
    cpu.dir = (cpu.flags & FLAG_DF) ? 1 : 0;

    fid_poke16(DS_, 0xBFC7, vars_off);
    fid_poke16(DS_, 0xBFC9, VARS_SEG);
    fid_poke16(DS_, 0xBFBB, (uint16_t)loan);
    fid_poke16(DS_, 0xBFBD, (uint16_t)(loan >> 16));
    fid_poke16(DS_, 0x3DE4, lim);
    poke32(VARS_SEG, vars_off, unit);
    poke32(VARS_SEG, (uint16_t)(vars_off + 0x14C), ceiling);

    fid_far_frame(&cpu, NULL, 0, 0xABCD, ret_ip);

    {
        uint8_t *scratch = malloc(MEM_SIZE);
        CPU t = cpu;
        uint32_t offer = offer_of(unit, ceiling, loan);
        if (!scratch)
            fid_fail("malloc");
        memcpy(scratch, fid_mem[0], MEM_SIZE);
        t.mem = scratch;
        fid_side = 0;
        fid_nlog[0] = 0;
        fn_25852_lifted(&t);
        fid_nlog[0] = 0;
        if (t.ax != (uint16_t)offer || t.dx != (uint16_t)(offer >> 16) ||
            t.cs != SEG_234B || t.es != VARS_SEG || t.bx != vars_off ||
            t.sp != SP0 || t.ip != ENTRY_IP) {
            fprintf(stderr,
                "offer got dx:ax %04x:%04x want %04x:%04x cs %04x es %04x bx %04x sp %04x ip %04x"
                " (unit %08x ceil %08x loan %08x)\n",
                t.dx, t.ax, (unsigned)(offer >> 16), (unsigned)(uint16_t)offer,
                t.cs, t.es, t.bx, t.sp, t.ip, unit, ceiling, loan);
            fid_fail("offer");
        }
        free(scratch);
    }

    fid_run(fn_25852_lifted, CLEANED, &cpu);

    {
        const FidEv *ev;
        int n = fid_events(0, &ev);
        int saw_stack = 0, saw_disp = 0;
        int want_stack = lim <= SP_AFTER_SUB;
        int want_disp = ret_ip != 0 && ret_ip != 0xFFFF;
        for (int i = 0; i < n; i++) {
            if (ev[i].kind == 'C' && ev[i].a == 0x031FF) {
                saw_stack = 1;
                if (ev[i].sp != SP_AT_STUB)
                    fid_fail("stack-check sp");
            }
            if (ev[i].kind == 'D') {
                saw_disp = 1;
                if (ev[i].a != 0xABCD || ev[i].b != ret_ip || ev[i].sp != SP0)
                    fid_fail("dispatch frame");
            }
        }
        if (saw_stack != want_stack)
            fid_fail(want_stack ? "stack check missing" : "stack check unexpected");
        if (saw_disp != want_disp)
            fid_fail(want_disp ? "dispatch missing" : "dispatch unexpected");
    }
}

int main(void)
{
    static const uint32_t directed[][3] = {
        {5000, 5000, 0},                 /* sum == ceiling: keep the unit */
        {5000, 5000, 5000},              /* stock start: loan already at the ceiling, offer 0 */
        {5000, 5000, 1000},              /* sum above: ceiling - loan */
        {5000, 12000, 5000},             /* sum below: keep the unit */
        {0x00010000u, 0x0000FFFFu, 0},   /* high word greater */
        {2, 2, 1},                       /* high equal, low above */
        {1, 3, 1},                       /* high equal, low below */
        {1, 2, 1},                       /* high equal, low equal */
        {0x80000000u, 1, 0},             /* negative sum, jl keeps the unit */
        {0xFFFFFFFFu, 0, 0},             /* unit -1, ceiling 0: keep */
        {0x00010000u, 0, 0},             /* jg, ceiling - loan == 0 */
        {0x00020000u, 0x00010000u, 1},   /* sbb borrows */
        {0x0000FFFFu, 0x00010000u, 1},   /* add carries, sum == ceiling */
        {0x0000FFFFu, 0x00010000u, 2},   /* add carries, sum above */
        {0, 0, 0},
        {1, 0, 0},
        {0x7FFFFFFFu, 0x7FFFFFFFu, 0x7FFFFFFFu}, /* wrapped sum is negative: keep, not min() */
        {1, 0x7FFFFFFFu, 0x7FFFFFFFu},   /* carry into the sign bit: keep 1 */
        {100, 0xFFFFFFFFu, 0},           /* positive sum, negative ceiling: clamp */
        {100, 50, 1000},                 /* ceiling - loan wraps negative */
        {0x0000FFFFu, 0x00008000u, 0},   /* low compare is unsigned: 0xFFFF > 0x8000 */
        {0x00008000u, 0x0000FFFFu, 0},   /* 0x8000 <= 0xFFFF unsigned: keep */
    };
    fid_init(0x25852);
    for (unsigned i = 0; i < sizeof directed / sizeof directed[0]; i++)
        one(directed[i][0], directed[i][1], directed[i][2], 0x0200, 0xFFFF, 0xFFFF);
    one(5000, 5000, 0, 0x0200, 0x0000, 0xFFFF);   /* limit below SP: call */
    one(5000, 5000, 0, 0x0200, SP_AFTER_SUB, 0xFFFF); /* limit == SP: call */
    one(5000, 5000, 0, 0x0200, SP_AFTER_SUB + 1, 0xFFFF); /* limit just above: skip */
    one(5000, 5000, 0, 0x0200, 0xFFFF, 0);
    one(5000, 5000, 0, 0x0200, 0xFFFF, 0x1234);
    one(0x11111111u, 0x22222222u, 0x01020304u, 0xFEB4, 0xFFFF, 0xFFFF); /* bx+0x14C wraps */
    for (int i = 0; i < 64; i++) {
        uint32_t unit = fid_rand() ^ ((uint32_t)fid_rand16() << 16);
        uint32_t ceiling = fid_rand() ^ ((uint32_t)fid_rand16() << 16);
        uint32_t loan = fid_rand() ^ ((uint32_t)fid_rand16() << 16);
        one(unit, ceiling, loan, 0x0200, 0xFFFF, (i & 7) == 0 ? 0x1234 : 0xFFFF);
    }
    fid_done("fn_25852");
    return 0;
}
