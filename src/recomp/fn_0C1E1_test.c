/*
 * Fidelity test for fn_0C1E1. The lifted body is copied verbatim as
 * lifted_fn_0C1E1. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * Both saved window-scroll words become 0xFFFF and AX is left at
 * 0xFFFF. fn_20E95 returns with that AX and with the stack-check
 * flags still set. The stores are movs, so they do not change flags.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED invalidate_window_scroll

static void lifted_fn_0C1E1(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C1E1");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C1E1_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C1E1_00000B:;
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
    mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Both words and AX are 0xFFFF. The other registers stay. CS is
 * SEG_0B29, SP is entry+4, and the flags are the compare's. Pop does
 * not erase the return word. */
static void scratch(const CPU *start, uint16_t lim, uint16_t ret_ip, int fire)
{
    CPU c = *start;
    CPU exp = *start;
    uint16_t sp0 = c.sp;
    uint16_t bx = c.bx, cx = c.cx, dx = c.dx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    int want;
    int ev;

    flags_cmp16(&exp, lim, sp0);
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_0C1E1(&c);
    if (c.ax != 0xFFFF)
        fid_fail("ax");
    if (c.bx != bx || c.cx != cx || c.dx != dx || c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (c.es != es || c.ss != ss || c.ds != ds || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.cs != SEG_0B29 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if (c.flags != exp.flags)
        fid_fail("flags");
    if (mem_read16(&c, ds, 0x3D15) != 0xFFFF || mem_read16(&c, ds, 0x3D13) != 0xFFFF)
        fid_fail("words");
    if (mem_read16(&c, ss, sp0) != ret_ip)
        fid_fail("return ip");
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
                     uint16_t w0, uint16_t w1,
                     uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    c.ds = ds;
    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 4);
    c.ax = 0xABCD;
    c.ip = 0x0C1E1;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    fid_poke16(ds, 0x3DE4, lim);
    fid_poke16(ds, 0x3D13, w0);
    fid_poke16(ds, 0x3D15, w1);
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    scratch(&c, lim, ret_ip, (int)(lim <= entry_sp));
    fid_run(lifted_fn_0C1E1, CLEANED, &c);
}

int main(void)
{
    static const uint16_t dss[] = { 0x2000, 0, 0xFFFF };
    static const uint16_t seeds[][2] = {
        { 0x1111, 0x2222 },
        { 0, 0 },
        { 0xFFFF, 0xFFFF }
    };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t lims[] = { 0x8001, 0x8000, 0 };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    int i;

    fid_init(0x0C1E1);
    for (int d = 0; d < 3; d++)
        for (int s = 0; s < 3; s++)
            for (int r = 0; r < 3; r++)
                for (int L = 0; L < 3; L++)
                    directed(dss[d], 0x8000, lims[L],
                             seeds[s][0], seeds[s][1],
                             0x1234, rets[r]);
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++) {
            uint16_t sp = edges[e];
            directed(0x2000, sp, (uint16_t)(sp + 1), 0x1111, 0x2222, 0x1234, rets[r]);
            directed(0x2000, sp, sp, 0x1111, 0x2222, 0x1234, rets[r]);
        }
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        fid_poke16(c.ds, 0x3DE4, fid_rand16());
        fid_poke16(c.ds, 0x3D13, fid_rand16());
        fid_poke16(c.ds, 0x3D15, fid_rand16());
        fid_far_frame(&c, NULL, 0, fid_rand16(), ret);
        fid_run(lifted_fn_0C1E1, CLEANED, &c);
    }
    fid_done("fn_0C1E1");
    return 0;
}
