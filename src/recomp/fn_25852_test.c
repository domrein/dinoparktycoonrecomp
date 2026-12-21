/*
 * Fidelity test for fn_25852 (bank_credit_offer).
 * Stubs fn_031FF (stack check) with a recording stub.
 * VARS.DAT is pointed at a scratch segment; var 0 and var 83 and the loan
 * ds:0xBFBB are swept through small values around each other (so loan +
 * var 0 lands below, at and above the ceiling), negatives, and random
 * 32-bit values. Full CPU, full memory image, and event log compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

void bank_credit_offer(CPU *cpu);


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

static void poke32(uint16_t seg, uint16_t off, uint32_t v)
{
    fid_poke16(seg, off, (uint16_t)v);
    fid_poke16(seg, (uint16_t)(off + 2), (uint16_t)(v >> 16));
}

static uint32_t pick(void)
{
    switch (fid_rand() % 4) {
    case 0: return (uint32_t)(int32_t)((int)(fid_rand() % 21) - 10) * 500u;
    case 1: return (uint32_t)(int32_t)((int)(fid_rand() % 2001) - 1000);
    case 2: return fid_rand16();
    default: return ((uint32_t)fid_rand16() << 16) | fid_rand16();
    }
}

int main(void)
{
    fid_init(0x25852001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t vseg = 0x3000, voff = (uint16_t)(0x0100 + (fid_rand() % 0x40));
        fid_poke16(c.ds, 0xBFC7, voff);
        fid_poke16(c.ds, 0xBFC9, vseg);
        uint32_t unit = pick(), ceiling = pick(), loan = pick();
        if ((i % 8) == 0) { unit = 5000; ceiling = 5000; loan = (uint32_t)((int)(fid_rand() % 12001) - 2000); }
        if ((i % 8) == 1) { unit = 5000; ceiling = 5000; loan = 0; }
        poke32(vseg, voff, unit);
        poke32(vseg, (uint16_t)(voff + 0x14C), ceiling);
        poke32(c.ds, 0xBFBB, loan);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x234B, ret_ip);
        fid_run(fn_25852_lifted, bank_credit_offer, &c);
    }
    printf("fn_25852: 4000 cases ok\n");
    return 0;
}
