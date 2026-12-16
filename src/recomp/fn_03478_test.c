/*
 * Fidelity test for fn_03478. The lifted body is copied verbatim as
 * lifted_fn_03478. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * push bp runs first. AH is the low byte at [bp+6], AL the low byte
 * at [bp+0xA], DX the word at [bp+8]. The int sees BP and SP equal
 * to entry SP minus 2. pop bp restores the caller's BP. retf leaves
 * the three argument words. A real return address is dispatched;
 * 0 and 0xFFFF are not.
 *
 * 568 cases: 468 directed, 100 random.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_03478

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_03478(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03478");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* The int sees AH/AL/DX from the three arguments and BP = entry SP
 * minus 2. The argument words are still on the stack afterwards. */
static void scratch(const CPU *start, uint16_t ah_word, uint16_t dx_arg, uint16_t al_word,
                    uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = *start;
    uint16_t sp0 = c.sp;
    uint16_t bx = c.bx, cx = c.cx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    uint16_t flags = c.flags;
    int real = (ret_ip != 0 && ret_ip != 0xFFFF);
    uint16_t seen_ax = (uint16_t)(((ah_word & 0xFF) << 8) | (al_word & 0xFF));
    uint16_t want_flags;

    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_03478(&c);
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip || c.dir != dir)
        fid_fail("cs/sp/ip");
    if (c.ds != ds || c.es != es || c.ss != ss || c.fs != fs || c.gs != gs)
        fid_fail("segments");
    if (c.si != si || c.di != di || c.bp != bp)
        fid_fail("regs");
    if (mem_read16(&c, ss, (uint16_t)(sp0 - 2)) != bp)
        fid_fail("saved bp");
    if (mem_read16(&c, ss, sp0) != ret_ip ||
        mem_read16(&c, ss, (uint16_t)(sp0 + 2)) != ret_cs)
        fid_fail("return");
    if (mem_read16(&c, ss, (uint16_t)(sp0 + 4)) != ah_word ||
        mem_read16(&c, ss, (uint16_t)(sp0 + 6)) != dx_arg ||
        mem_read16(&c, ss, (uint16_t)(sp0 + 8)) != al_word)
        fid_fail("args");
    if (fid_nlog[0] != (real ? 3 : 2))
        fid_fail("event count");
    if (fid_log[0][0].kind != 'I' || fid_log[0][0].a != 0x21 ||
        fid_log[0][0].b != seen_ax || fid_log[0][0].sp != (uint16_t)(sp0 - 2))
        fid_fail("int ax");
    if (fid_log[0][1].kind != 'i' ||
        fid_log[0][1].a != (bx | ((uint32_t)cx << 16)) ||
        fid_log[0][1].b != (dx_arg | ((uint32_t)ds << 16)) ||
        fid_log[0][1].sp != (uint16_t)(sp0 - 2))
        fid_fail("int regs");
    if (c.ax != c.cx || c.bx != c.dx)
        fid_fail("script");
    want_flags = (uint16_t)((flags & (uint16_t)~FLAG_CF) | ((c.ax & 0x100) ? FLAG_CF : 0));
    if (c.flags != want_flags)
        fid_fail("flags");
    if (real &&
        (fid_log[0][2].kind != 'D' || fid_log[0][2].a != ret_cs ||
         fid_log[0][2].b != ret_ip || fid_log[0][2].sp != (uint16_t)(sp0 + 4)))
        fid_fail("dispatch");
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
}

static void directed(uint16_t entry_sp, uint16_t ah_word, uint16_t dx_arg, uint16_t al_word,
                     uint16_t ret_cs, uint16_t ret_ip, uint16_t bp)
{
    CPU c = fid_random_cpu();
    uint16_t args[3];

    c.ss = 0x4000;
    c.sp = (uint16_t)(entry_sp + 10);
    c.bp = bp;
    c.ax = 0xABCD;
    c.ip = 0x3478;
    c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
                         FLAG_SF | FLAG_OF | FLAG_DF);
    c.dir = 1;
    args[0] = ah_word;
    args[1] = dx_arg;
    args[2] = al_word;
    fid_far_frame(&c, args, 3, ret_cs, ret_ip);
    scratch(&c, ah_word, dx_arg, al_word, ret_cs, ret_ip);
    fid_run(lifted_fn_03478, CLEANED, &c);
}

int main(void)
{
    static const uint16_t ahs[] = { 0x0000, 0x0054, 0x00FF, 0x54FF };
    static const uint16_t dxs[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t als[] = { 0x0000, 0x00FF, 0x8001 };
    static const uint16_t rets[] = { 0, 0xFFFF, 0xBEEF };
    static const uint16_t css[] = { 0, SEG_0000, 0x1234 };
    static const uint16_t edges[] = { 0, 2, 0xFFFE };
    static const uint16_t edge_ah[] = { 0x0054, 0xFF00 };
    static const uint16_t edge_al[] = { 0x00FF, 0x7F00 };
    int i;

    fid_init(0x03478);
    for (int a = 0; a < 4; a++)
        for (int d = 0; d < 3; d++)
            for (int l = 0; l < 3; l++)
                for (int r = 0; r < 3; r++)
                    for (int s = 0; s < 3; s++)
                        directed(0x8000, ahs[a], dxs[d], als[l], css[s], rets[r],
                                 (uint16_t)(0x1000 * a + d));
    for (int e = 0; e < 3; e++)
        for (int r = 0; r < 3; r++)
            for (int a = 0; a < 2; a++)
                for (int d = 0; d < 2; d++)
                    for (int l = 0; l < 2; l++)
                        for (int s = 0; s < 2; s++)
                            directed(edges[e], edge_ah[a], d ? 0xFFFF : 0, edge_al[l],
                                     s ? SEG_0000 : 0, rets[r], (uint16_t)(e * 0x100 + r));
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[3];
        uint16_t ret = (i % 3 == 0) ? 0 : (i % 3 == 1) ? 0xFFFF : fid_rand16();
        uint16_t cs = fid_rand16();
        c.ip = 0x3478;
        c.sp = (uint16_t)(c.sp + 10);
        args[0] = fid_rand16();
        args[1] = fid_rand16();
        args[2] = fid_rand16();
        fid_far_frame(&c, args, 3, cs, ret);
        fid_run(lifted_fn_03478, CLEANED, &c);
    }
    fid_done("fn_03478");
    return 0;
}
