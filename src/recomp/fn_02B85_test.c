/*
 * Fidelity test for fn_02B85. The lifted body is copied verbatim as
 * lifted_fn_02B85. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * No push bp and no stack argument. A non-zero byte at ds:[0x7910]
 * returns AX=1 and does not call DOS. A zero byte sets AH=0x0B (AL
 * stays), calls int 21h, and sign-extends AL. retf does not write CS.
 * A real return address is dispatched; 0 and 0xFFFF are not.
 *
 * 397 cases: 297 directed, 100 random.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_02B85

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_02B85(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02B85");
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
    if (cc_e(cpu)) goto L_fn_02B85_00000C;   /* je 0x000C */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_02B85_000011;                  /* jmp 0x0011 */
L_fn_02B85_00000C:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
L_fn_02B85_000011:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Non-zero flag: AX=1, compare flags, no int. Zero flag: AH=0x0B with
 * the entry AL, then cbw of whatever AL the interrupt left. The byte
 * at 0x7910 and the next byte stay put. */
static void scratch(const CPU *start, uint8_t flag, uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = *start;
    CPU cmp;
    uint16_t sp0 = c.sp;
    uint16_t ax = c.ax, bx = c.bx, cx = c.cx, dx = c.dx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    int real = (ret_ip != 0 && ret_ip != 0xFFFF);
    int expect = (flag == 0) ? (real ? 3 : 2) : (real ? 1 : 0);
    uint16_t cmp_flags;

    cmp = *start;
    cmp.mem = fid_mem[0];
    flags_cmp8(&cmp, flag, 0);
    cmp_flags = cmp.flags;

    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_02B85(&c);
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if (c.ds != ds || c.es != es || c.ss != ss || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (mem_read8(&c, ds, 0x7910) != flag || mem_read8(&c, ds, 0x7911) != 0xA5)
        fid_fail("flag");
    if (mem_read16(&c, ss, sp0) != ret_ip ||
        mem_read16(&c, ss, (uint16_t)(sp0 + 2)) != ret_cs)
        fid_fail("return");
    if (fid_nlog[0] != expect)
        fid_fail("event count");
    if (flag != 0) {
        if (c.ax != 1 || c.bx != bx || c.cx != cx || c.dx != dx)
            fid_fail("ax");
        if (c.flags != cmp_flags)
            fid_fail("flags");
        if (expect == 1 &&
            (fid_log[0][0].kind != 'D' || fid_log[0][0].a != ret_cs ||
             fid_log[0][0].b != ret_ip || fid_log[0][0].sp != (uint16_t)(sp0 + 4)))
            fid_fail("dispatch");
    } else {
        uint16_t seen = (uint16_t)((ax & 0xFF) | 0x0B00);
        uint16_t want;
        if (fid_log[0][0].kind != 'I' || fid_log[0][0].a != 0x21 ||
            fid_log[0][0].b != seen || fid_log[0][0].sp != sp0)
            fid_fail("int ax");
        if (fid_log[0][1].kind != 'i' ||
            fid_log[0][1].a != (bx | ((uint32_t)cx << 16)) ||
            fid_log[0][1].b != (dx | ((uint32_t)ds << 16)) ||
            fid_log[0][1].sp != sp0)
            fid_fail("int regs");
        if (c.ax != (uint16_t)(int16_t)(int8_t)c.al ||
            (uint8_t)c.ax != (uint8_t)c.cx || c.bx != c.dx)
            fid_fail("cbw");
        want = (uint16_t)((cmp_flags & (uint16_t)~FLAG_CF) |
                          ((c.cx & 0x100) ? FLAG_CF : 0));
        if (c.flags != want)
            fid_fail("flags");
        if (real &&
            (fid_log[0][2].kind != 'D' || fid_log[0][2].a != ret_cs ||
             fid_log[0][2].b != ret_ip || fid_log[0][2].sp != (uint16_t)(sp0 + 4)))
            fid_fail("dispatch");
    }
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
}

static void directed(uint16_t entry_sp, uint8_t flag, uint16_t ds,
                     uint16_t ret_cs, uint16_t ret_ip, uint16_t ax, uint16_t bp)
{
    CPU c = fid_random_cpu();

    c.ss = 0x4000;
    c.ds = ds;
    c.sp = (uint16_t)(entry_sp + 4);
    c.bp = bp;
    c.ax = ax;
    c.ip = 0x2B85;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    fid_poke8(ds, 0x7910, flag);
    fid_poke8(ds, 0x7911, 0xA5);
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    scratch(&c, flag, ret_cs, ret_ip);
    fid_run(lifted_fn_02B85, CLEANED, &c);
}

int main(void)
{
    static const uint8_t flags[] = { 0, 1, 0xFF };
    static const uint16_t dss[] = { 0x2000, 0, 0x3020 };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t css[] = { 0, SEG_0F0B, SEG_10AE };
    static const uint16_t axes[] = { 0x0000, 0xAB7F, 0xCD80, 0x12FF };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    static const uint16_t edge_ax[] = { 0x0080, 0x007F };
    int i;

    fid_init(0x02B85);
    for (int f = 0; f < 3; f++)
        for (int d = 0; d < 3; d++)
            for (int r = 0; r < 3; r++)
                for (int s = 0; s < 3; s++)
                    directed(0x8000, flags[f], dss[d], css[s], rets[r],
                             axes[(f + d + r + s) % 4], (uint16_t)(0x1000 * f + d));
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++)
            for (int f = 0; f < 3; f++)
                for (int s = 0; s < 2; s++)
                    for (int d = 0; d < 2; d++)
                        for (int a = 0; a < 2; a++)
                            directed(edges[e], flags[f], d == 0 ? 0 : 0x3020,
                                     s == 0 ? 0 : SEG_10AE, rets[r], edge_ax[a],
                                     (uint16_t)(e * 0x100 + r));
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t entry = c.sp;
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        uint16_t cs = fid_rand16();
        uint8_t flag = (i % 5 == 0) ? 0 : (uint8_t)fid_rand16();
        c.ip = 0x2B85;
        c.sp = (uint16_t)(entry + 4);
        fid_poke8(c.ds, 0x7910, flag);
        fid_far_frame(&c, NULL, 0, cs, ret);
        fid_run(lifted_fn_02B85, CLEANED, &c);
    }
    fid_done("fn_02B85");
    return 0;
}
