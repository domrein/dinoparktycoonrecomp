/*
 * Fidelity test for fn_004F3. The lifted body is copied verbatim as
 * lifted_fn_004F3. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * push bp runs first, so the int sees BP equal to entry SP minus 2,
 * AX 0x0702, and BX equal to the word at [bp+6]. retf leaves that
 * argument word on the stack. A real return address is dispatched;
 * 0 and 0xFFFF are not.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_004F3

static void lifted_fn_004F3(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_004F3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x702);             /* mov ax, 0x702 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* The int is AX 0x0702 with BX the argument. BP is restored, and the
 * argument word is still on the stack above the return address. */
static void scratch(const CPU *start, uint16_t arg, uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = *start;
    uint16_t sp0 = c.sp;
    uint16_t cx = c.cx, dx = c.dx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    uint16_t flags = c.flags;
    int expect = (ret_ip != 0 && ret_ip != 0xFFFF) ? 3 : 2;

    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_004F3(&c);
    if (c.ds != ds || c.es != es || c.ss != ss || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if ((c.flags & (uint16_t)~FLAG_CF) != (flags & (uint16_t)~FLAG_CF))
        fid_fail("flags");
    if (mem_read16(&c, ss, (uint16_t)(sp0 - 2)) != bp)
        fid_fail("saved bp");
    if (mem_read16(&c, ss, sp0) != ret_ip || mem_read16(&c, ss, (uint16_t)(sp0 + 2)) != ret_cs)
        fid_fail("return");
    if (mem_read16(&c, ss, (uint16_t)(sp0 + 4)) != arg)
        fid_fail("arg");
    if (fid_nlog[0] != expect)
        fid_fail("event count");
    if (fid_log[0][0].kind != 'I' || fid_log[0][0].a != 0x66 || fid_log[0][0].b != 0x702 ||
        fid_log[0][0].sp != (uint16_t)(sp0 - 2))
        fid_fail("int ax");
    if (fid_log[0][1].kind != 'i' ||
        fid_log[0][1].a != (arg | ((uint32_t)cx << 16)) ||
        fid_log[0][1].b != (dx | ((uint32_t)ds << 16)) ||
        fid_log[0][1].sp != (uint16_t)(sp0 - 2))
        fid_fail("int bx");
    if (expect == 3) {
        if (fid_log[0][2].kind != 'D' || fid_log[0][2].a != ret_cs ||
            fid_log[0][2].b != ret_ip || fid_log[0][2].sp != (uint16_t)(sp0 + 4))
            fid_fail("dispatch");
    }
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
}

static void directed(uint16_t entry_sp, uint16_t arg, uint16_t ret_cs, uint16_t ret_ip, uint16_t bp)
{
    CPU c = fid_random_cpu();
    uint16_t args[1];

    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 6);
    c.bp = bp;
    c.ax = 0xABCD;
    c.bx = 0x1111;
    c.ip = 0x04F3;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    args[0] = arg;
    fid_far_frame(&c, args, 1, ret_cs, ret_ip);
    scratch(&c, arg, ret_cs, ret_ip);
    fid_run(lifted_fn_004F3, CLEANED, &c);
}

int main(void)
{
    static const uint16_t args[] = { 0, 0xFF, 2, 0x1234, 0xFFFF };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t css[] = { 0, SEG_0862, 0x1234 };
    static const uint16_t bps[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    int i;

    fid_init(0x004F3);
    for (int a = 0; a < 5; a++)
        for (int r = 0; r < 3; r++)
            for (int s = 0; s < 3; s++)
                directed(0x8000, args[a], css[s], rets[r], bps[a % 3]);
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++) {
            directed(edges[e], 0xFF, 0, rets[r], 0);
            directed(edges[e], 0xFFFF, SEG_0862, rets[r], 0xFFFF);
        }
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t one = fid_rand16();
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        uint16_t cs = fid_rand16();
        c.ip = 0x04F3;
        fid_far_frame(&c, &one, 1, cs, ret);
        fid_run(lifted_fn_004F3, CLEANED, &c);
    }
    fid_done("fn_004F3");
    return 0;
}
