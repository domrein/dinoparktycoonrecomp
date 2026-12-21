/*
 * Fidelity test for fn_2597F (draw_bank_figures).
 * Stubs fn_031FF (stack check) and the callees fn_258BB (near), fn_10F4A,
 * fn_2E3ED and fn_25852 (near) with recording stubs.
 * VARS.DAT is pointed at a scratch segment. var 0, the loan ds:0xBFBB and
 * committed cash ds:0x5C3A are swept through values around each other
 * (below, equal, above), negatives and random 32-bit values, so every
 * branch of the two signed minimums is hit.
 * Full CPU, full memory image, and event log compared against a verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void draw_bank_figures(CPU *cpu);

FID_NEAR_STUB(fn_258BB, 0x258BB)
FID_FAR_STUB(fn_10F4A, 0x10F4A)
FID_FAR_STUB(fn_2E3ED, 0x2E3ED)
FID_NEAR_STUB(fn_25852, 0x25852)

static void fn_2597F_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_2597F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2597F_000012;   /* ja 0x0012 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2597F_000012:;
    cpu->si = (uint16_t)(0x5A);              /* mov si, 0x5A */
    cpu->ax = (uint16_t)(0x88);              /* mov ax, 0x88 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7E);              /* mov ax, 0x7E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C)); /* push word ds:[0x5C3C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A)); /* push word ds:[0x5C3A] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_258BB(cpu);                           /* call 0xFF3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8E);              /* mov ax, 0x8E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_258BB(cpu);                           /* call 0xFF3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10F4A(cpu);                           /* call 10AE:046A */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2E3ED(cpu);                           /* call 28FF:53FD */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xA8);              /* mov ax, 0xA8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x131);             /* mov ax, 0x131 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x9E);              /* mov ax, 0x9E */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF1);              /* mov ax, 0xF1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_258BB(cpu);                           /* call 0xFF3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_25852(cpu);                           /* call 0xFED3 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xC0);              /* mov ax, 0xC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x55);              /* mov ax, 0x55 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_258BB(cpu);                           /* call 0xFF3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp ax, word ds:[0xBFBD] */
    if (cc_g(cpu)) goto L_fn_2597F_0000D8;   /* jg 0x00D8 */
    if (cc_l(cpu)) goto L_fn_2597F_0000CB;   /* jl 0x00CB */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp dx, word ds:[0xBFBB] */
    if (cc_ae(cpu)) goto L_fn_2597F_0000D8;  /* jae 0x00D8 */
L_fn_2597F_0000CB:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    goto L_fn_2597F_0000DF;                  /* jmp 0x00DF */
L_fn_2597F_0000D8:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov dx, word ds:[0xBFBD] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
L_fn_2597F_0000DF:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
    if (cc_g(cpu)) goto L_fn_2597F_000101;   /* jg 0x0101 */
    if (cc_l(cpu)) goto L_fn_2597F_0000F9;   /* jl 0x00F9 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
    if (cc_ae(cpu)) goto L_fn_2597F_000101;  /* jae 0x0101 */
L_fn_2597F_0000F9:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    goto L_fn_2597F_000108;                  /* jmp 0x0108 */
L_fn_2597F_000101:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov dx, word ds:[0x5C3C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov ax, word ds:[0x5C3A] */
L_fn_2597F_000108:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xC0);              /* mov ax, 0xC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x11D);             /* mov ax, 0x11D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB6);              /* mov ax, 0xB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF7);              /* mov ax, 0xF7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_258BB(cpu);                           /* call 0xFF3C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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
    fid_init(0x2597F001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t vseg = 0x3000, voff = (uint16_t)(0x0100 + (fid_rand() % 0x40));
        fid_poke16(c.ds, 0xBFC7, voff);
        fid_poke16(c.ds, 0xBFC9, vseg);
        uint32_t unit = pick(), loan = pick(), cash = pick();
        if (i % 9 == 0) loan = unit;
        if (i % 9 == 1) cash = unit;
        if (i % 9 == 2) cash = loan;
        if (i % 9 == 3) { unit = 5000; loan = 5000; cash = 5000; }
        poke32(vseg, voff, unit);
        poke32(c.ds, 0xBFBB, loan);
        poke32(c.ds, 0x5C3A, cash);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x234B, ret_ip);
        fid_run(fn_2597F_lifted, draw_bank_figures, &c);
    }
    printf("fn_2597F: 4000 cases ok\n");
    return 0;
}
