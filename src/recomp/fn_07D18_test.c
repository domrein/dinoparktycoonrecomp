/*
 * Fidelity test for fn_07D18. The lifted body is copied verbatim as
 * lifted_fn_07D18. Harness compares the full CPU, the whole memory
 * image, and the event log.
 *
 * The only caller is the timer interrupt. It pushf's the flags of this
 * mix and does not read AX. The word at ds:[0x260] is the value the
 * next tick reads.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_07D18

static void lifted_fn_07D18(CPU *cpu)
{
    cpu->cs = SEG_07CA;
    RECOMP_ENTER("fn_07D18");
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x260)); /* mov ax, word ds:[0x260] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9248)); /* add ax, 0x9248 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->ax; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 16; uint16_t _r = (_c ? (uint16_t)((_v >> _c) | (_v << (16 - _c))) : _v); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> (16 - 1)) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> (16 - 2))) & 1) ? FLAG_OF : 0); cpu->ax = (uint16_t)(_r); } } /* ror ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0x260, (uint16_t)(cpu->ax)); /* mov word ds:[0x260], ax */
    cpu->sp += 2; return;                    /* ret */
}

static uint16_t ror1(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)((v >> 1) | (v << 15));
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        (((r >> 15) & 1) ? FLAG_CF : 0) |
        ((((r >> 15) ^ (r >> 14)) & 1) ? FLAG_OF : 0));
    return r;
}

/* AX and the stored word are ror(seed + 0x9248, 3). CF and OF are the
 * third rotate's. AF/SF/ZF/PF are the add's. The near ret does not
 * erase the return word. */
static void scratch(const CPU *start, uint16_t ret_ip, uint16_t seed)
{
    CPU c = *start;
    CPU exp;
    uint16_t sp0 = c.sp;
    uint16_t bx = c.bx, cx = c.cx, dx = c.dx;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    lifted_fn_07D18(&c);
    exp = *start;
    exp.ax = seed;
    exp.ax = flags_add16(&exp, exp.ax, 0x9248);
    exp.ax = ror1(&exp, exp.ax);
    exp.ax = ror1(&exp, exp.ax);
    exp.ax = ror1(&exp, exp.ax);
    if (c.ax != exp.ax || c.flags != exp.flags)
        fid_fail("ax/flags");
    if (mem_read16(&c, c.ds, 0x260) != c.ax)
        fid_fail("stored word");
    if (c.cs != SEG_07CA || c.sp != (uint16_t)(sp0 + 2) || c.ip != ip)
        fid_fail("cs/sp/ip");
    if (c.bx != bx || c.cx != cx || c.dx != dx || c.si != si || c.di != di || c.bp != bp)
        fid_fail("untouched regs");
    if (c.es != es || c.ss != ss || c.ds != ds || c.fs != fs || c.gs != gs || c.dir != dir)
        fid_fail("segments");
    if (mem_read16(&c, c.ss, sp0) != ret_ip)
        fid_fail("return ip erased");
}

static void one_case(CPU c, uint16_t seed, uint16_t ret_ip)
{
    const FidEv *ev;
    c.ip = 0x07D18;
    fid_poke16(c.ds, 0x260, seed);
    fid_near_frame(&c, NULL, 0, ret_ip);
    scratch(&c, ret_ip, seed);
    /* scratch ran on image 0 and stored the mixed word. Put the seed
     * back so both sides of fid_run start from the same word. */
    fid_poke16(c.ds, 0x260, seed);
    fid_run(lifted_fn_07D18, CLEANED, &c);
    if (fid_events(0, &ev) != 0)
        fid_fail("unexpected event");
}

int main(void)
{
    static const uint16_t seeds[] = { 0, 1, 0x8000, 0xFFFF, 0x9248, 0x6DB8 };
    static const uint16_t entry_sp[] = { 0, 2, 0xFFFE };
    static const uint16_t stacks[] = { 0, 0xFFFF };
    static const uint16_t dss[] = { 0, 0xFFFF };
    int i, s, k;

    fid_init(0x07D18);
    for (i = 0; i < 6; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x0100 + 2);
        c.ax = 0xABCD;
        c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
        c.dir = 1;
        one_case(c, seeds[i], 0x1234);
    }
    for (k = 0; k < 2; k++) {
        for (i = 0; i < 6; i++) {
            CPU c = fid_random_cpu();
            c.ds = dss[k];
            c.ss = 0x3000;
            c.sp = (uint16_t)(0x0100 + 2);
            c.ax = 0xABCD;
            c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
            c.dir = 1;
            one_case(c, seeds[i], 0x1234);
        }
    }
    for (s = 0; s < 3; s++) {
        for (k = 0; k < 2; k++) {
            for (i = 0; i < 3; i++) {
                CPU c = fid_random_cpu();
                c.ds = 0x2000;
                c.ss = stacks[k];
                c.sp = (uint16_t)(entry_sp[s] + 2);
                c.ax = 0xABCD;
                one_case(c, seeds[i], 0x1234);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x0200 + 2);
        one_case(c, 0x8000, i ? 0xFFFF : 0);
    }
    for (i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        /* Keep the word off the return slot when SS == DS. */
        if (c.ss == c.ds && (uint16_t)(c.sp - 2) <= 0x261 && (uint16_t)(c.sp + 2) >= 0x260)
            c.sp = 0x0400;
        one_case(c, fid_rand16(), fid_rand16());
    }
    fid_done("fn_07D18");
    return 0;
}
