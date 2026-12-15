/*
 * Fidelity test for fn_135AA. The lifted body is copied verbatim as
 * lifted_fn_135AA. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * push bp happens before the stack check, so the compare sees entry
 * SP minus 2. The one argument is unread. BP is restored. AX stays.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED empty_window_draw

static void lifted_fn_135AA(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_135AA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_135AA_00000E;   /* ja 0x000E */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_135AA_00000E:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* AX and BP are unchanged. CS is SEG_10AE, SP is entry+4, and the
 * flags are the compare against entry SP minus 2. Pop does not erase
 * the return word or the argument. */
static void scratch(const CPU *start, uint16_t lim, uint16_t ret_ip, uint16_t arg, int fire)
{
    CPU c = *start;
    CPU exp = *start;
    uint16_t sp0 = c.sp;
    uint16_t ax = c.ax, bx = c.bx, cx = c.cx, dx = c.dx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    int want;
    int ev;

    flags_cmp16(&exp, lim, (uint16_t)(sp0 - 2));
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_135AA(&c);
    if (c.ax != ax || c.bx != bx || c.cx != cx || c.dx != dx || c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (c.es != es || c.ss != ss || c.ds != ds || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.cs != SEG_10AE || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if (c.flags != exp.flags)
        fid_fail("flags");
    if (mem_read16(&c, ss, sp0) != ret_ip)
        fid_fail("return ip");
    if (mem_read16(&c, ss, (uint16_t)(sp0 + 4)) != arg)
        fid_fail("arg");
    if (mem_read16(&c, ss, (uint16_t)(sp0 - 2)) != bp)
        fid_fail("saved bp");
    want = fire + ((ret_ip != 0 && ret_ip != 0xFFFF) ? 1 : 0);
    if (fid_nlog[0] != want)
        fid_fail("event count");
    ev = 0;
    if (fire) {
        if (fid_log[0][0].kind != 'C' || fid_log[0][0].a != 0x031FF)
            fid_fail("stack check");
        ev = 1;
    }
    if (ret_ip != 0 && ret_ip != 0xFFFF) {
        if (fid_log[0][ev].kind != 'D' ||
            fid_log[0][ev].a != mem_read16(&c, ss, (uint16_t)(sp0 + 2)) ||
            fid_log[0][ev].b != ret_ip)
            fid_fail("dispatch");
    }
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
}

static void directed(uint16_t ds, uint16_t entry_sp, uint16_t lim,
                     uint16_t arg, uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    uint16_t args[1];
    uint16_t cmp_sp = (uint16_t)(entry_sp - 2);

    c.ds = ds;
    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 6);
    c.ax = 0xABCD;
    c.bp = 0x1111;
    c.ip = 0x2ACA;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    fid_poke16(ds, 0x3DE4, lim);
    args[0] = arg;
    fid_far_frame(&c, args, 1, ret_cs, ret_ip);
    scratch(&c, lim, ret_ip, arg, (int)(lim <= cmp_sp));
    fid_run(lifted_fn_135AA, CLEANED, &c);
}

int main(void)
{
    static const uint16_t dss[] = { 0x2000, 0, 0xFFFF };
    static const uint16_t args[] = { 0, 1, 0xFFFF };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    int i;

    fid_init(0x135AA);
    for (int d = 0; d < 3; d++)
        for (int a = 0; a < 3; a++)
            for (int r = 0; r < 3; r++)
                for (int L = 0; L < 3; L++) {
                    uint16_t cmp_sp = (uint16_t)(0x8000 - 2);
                    uint16_t lim = (L == 0) ? (uint16_t)(cmp_sp + 1)
                                 : (L == 1) ? cmp_sp
                                 : 0;
                    directed(dss[d], 0x8000, lim, args[a], 0x1234, rets[r]);
                }
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++) {
            uint16_t sp = edges[e];
            uint16_t cmp_sp = (uint16_t)(sp - 2);
            directed(0x2000, sp, (uint16_t)(cmp_sp + 1), 1, 0x1234, rets[r]);
            directed(0x2000, sp, cmp_sp, 1, 0x1234, rets[r]);
        }
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t one = fid_rand16();
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        fid_poke16(c.ds, 0x3DE4, fid_rand16());
        fid_far_frame(&c, &one, 1, fid_rand16(), ret);
        fid_run(lifted_fn_135AA, CLEANED, &c);
    }
    fid_done("fn_135AA");
    return 0;
}
