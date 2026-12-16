/*
 * Fidelity test for fn_0059C. The lifted body is copied verbatim as
 * fn_0059C_lifted. Harness: src/recomp/test/harness.h (full CPU, full
 * memory, event log).
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED fn_0059C_lifted

static void fn_0059C_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0059C");
    cpu->ax = (uint16_t)(0x70B);             /* mov ax, 0x70B */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70C);             /* mov ax, 0x70C */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ax = (uint16_t)(0x70E);             /* mov ax, 0x70E */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void fail(const char *what)
{
    fprintf(stderr, "case %d: %s\n", fid_case, what);
    exit(1);
}

/* Entry CPU already has its far frame. Nothing is pushed before int 0x66. */
static void run_case(CPU c, uint16_t ret_cs, uint16_t ret_ip)
{
    uint16_t entry_sp = c.sp;
    uint16_t entry_bp = c.bp;
    uint16_t entry_flags = c.flags;
    uint16_t entry_bx = c.bx;
    uint16_t entry_cx = c.cx;
    uint16_t entry_dx = c.dx;
    uint16_t entry_ds = c.ds;

    CPU scratch = c;
    scratch.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    fn_0059C_lifted(&scratch);

    const FidEv *ev;
    int n = fid_events(0, &ev);
    int expect = (ret_ip != 0 && ret_ip != 0xFFFF) ? 3 : 2;
    if (n != expect)
        fail("event count");
    if (ev[0].kind != 'I' || ev[0].a != 0x66 || ev[0].b != 0x70B ||
        ev[0].sp != entry_sp)
        fail("int ax");
    if (ev[1].kind != 'i' ||
        ev[1].a != (entry_bx | ((uint32_t)entry_cx << 16)) ||
        ev[1].b != (entry_dx | ((uint32_t)entry_ds << 16)) ||
        ev[1].sp != entry_sp)
        fail("int regs");
    if (expect == 3 && (ev[2].kind != 'D' || ev[2].a != ret_cs || ev[2].b != ret_ip ||
                        ev[2].sp != (uint16_t)(entry_sp + 4)))
        fail("dispatch");
    if (scratch.bp != entry_bp || scratch.sp != (uint16_t)(entry_sp + 4) ||
        scratch.cs != SEG_0000)
        fail("bp/sp/cs");
    if (scratch.ds != c.ds || scratch.es != c.es || scratch.si != c.si ||
        scratch.di != c.di || scratch.ip != c.ip || scratch.dir != c.dir)
        fail("untouched");
    if ((scratch.flags & ~FLAG_CF) != (entry_flags & ~FLAG_CF))
        fail("flags");
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
    fid_run(fn_0059C_lifted, CLEANED, &c);
}

int main(void)
{
    static const uint16_t sps[] = { 0x0200, 0x1000, 0xFFFE };
    static const uint16_t flagsets[] = {
        0x0002,
        (uint16_t)(0x0002 | FLAG_CF | FLAG_AF | FLAG_SF),
        (uint16_t)(0x0002 | FLAG_DF | FLAG_CF)
    };
    static const uint16_t rets[][2] = {
        { 0xFFFF, 0x1111 },
        { 0x0000, 0x2222 },
        { 0x1234, 0x3333 }
    };

    fid_init(0x0059C);
    for (unsigned pi = 0; pi < 3; pi++) {
        for (unsigned ri = 0; ri < 3; ri++) {
            for (unsigned fi = 0; fi < 3; fi++) {
                CPU c;
                memset(&c, 0, sizeof c);
                c.ax = 0xABCD;
                c.bx = 0x9999;
                c.cx = 0x8888;
                c.dx = 0x6666;
                c.si = 0x1111;
                c.di = 0x2222;
                c.bp = 0x5555;
                c.ds = 0x3020;
                c.es = 0x5000;
                c.ss = 0x4000;
                c.cs = 0x9999;
                c.ip = 0xBEEF;
                c.flags = flagsets[fi];
                c.dir = (c.flags & FLAG_DF) ? 1 : 0;
                c.sp = (uint16_t)(sps[pi] + 4);
                fid_far_frame(&c, 0, 0, rets[ri][1], rets[ri][0]);
                run_case(c, rets[ri][1], rets[ri][0]);
            }
        }
    }
    for (int i = 0; i < 200; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        uint16_t ret_cs = fid_rand16();
        c.sp = (uint16_t)(c.sp + 4);
        fid_far_frame(&c, 0, 0, ret_cs, ret);
        run_case(c, ret_cs, ret);
    }
    fid_done("fn_0059C");
    return 0;
}
