/*
 * Fidelity test for fn_2FB80. The lifted body is copied verbatim as
 * fn_2FB80_lifted. Harness: src/recomp/test/harness.h (full CPU, full
 * memory, event log).
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "x86ops.h"

#define CLEANED grant_file_pages

static void fn_2FB80_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB80");
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->cl = (uint8_t)(0x5);                /* mov cl, 0x5 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xC], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word ds:[bx+0xA], ax */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->sp += 2; return;                    /* ret */
}

static void fail(const char *what)
{
    fprintf(stderr, "case %d: %s\n", fid_case, what);
    exit(1);
}

/* Entry CPU has already had its near frame pushed. */
static void run_case(CPU c)
{
    uint16_t bx = c.bx;
    uint16_t dx = c.dx;
    uint16_t ds = c.ds;
    uint16_t entry_sp = c.sp;
    uint8_t ch = (uint8_t)(c.cx >> 8);
    uint16_t off_a = (uint16_t)(bx + 0xA);
    uint16_t off_c = (uint16_t)(bx + 0xC);
    uint16_t before = (uint16_t)(bx + 0x9);
    uint16_t after = (uint16_t)(bx + 0xE);

    fid_poke8(ds, before, 0x3C);
    fid_poke8(ds, after, 0xC3);
    fid_poke16(ds, off_a, 0xAAAA);
    fid_poke16(ds, off_c, 0x5555);

    CPU oracle = c;
    oracle.ax = oracle.dx;
    oracle.cl = 5;
    oracle.ax = shl16(&oracle, oracle.ax, oracle.cl);
    uint16_t at_c = oracle.ax;
    oracle.ax = shl16(&oracle, oracle.ax, 1);
    uint16_t at_a = oracle.ax;
    oracle.flags = (uint16_t)(oracle.flags & ~FLAG_CF);

    CPU scratch = c;
    scratch.mem = fid_mem[0];
    fn_2FB80_lifted(&scratch);
    if (scratch.ax != at_a || scratch.cl != 5 || (uint8_t)(scratch.cx >> 8) != ch)
        fail("ax/cl/ch");
    if (scratch.dx != dx || scratch.bx != bx || scratch.ds != ds)
        fail("dx/bx/ds");
    if (scratch.cs != SEG_2EE1 || scratch.sp != (uint16_t)(entry_sp + 2))
        fail("cs/sp");
    if (scratch.flags != oracle.flags || scratch.dir != c.dir)
        fail("flags");
    if (scratch.es != c.es || scratch.ss != c.ss || scratch.si != c.si ||
        scratch.di != c.di || scratch.bp != c.bp || scratch.ip != c.ip)
        fail("untouched regs");
    if (mem_read16(&scratch, ds, off_a) != at_a || mem_read16(&scratch, ds, off_c) != at_c)
        fail("stores");
    if (mem_read8(&scratch, ds, before) != 0x3C || mem_read8(&scratch, ds, after) != 0xC3)
        fail("sentinel");
    memcpy(fid_mem[0], fid_mem[1], MEM_SIZE);
    fid_run(fn_2FB80_lifted, CLEANED, &c);
}

int main(void)
{
    static const uint16_t dxs[] = { 0, 1, 0x400, 0x7FFF, 0x8000, 0xFFFF };
    static const uint16_t bxs[] = { 0, 0x0100, 0xFFF6 };
    static const uint16_t dss[] = { 0x2000, 0x3020, 0xFFFF };
    static const uint16_t flagsets[] = {
        0x0002,
        (uint16_t)(0x0002 | FLAG_CF),
        (uint16_t)(0x0002 | FLAG_CF | FLAG_AF | FLAG_SF | FLAG_ZF | FLAG_PF | FLAG_OF),
        (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_AF)
    };
    static const uint16_t sps[] = { 0x0100, 0x2000, 0xFFFE };

    fid_init(0x2FB80);
    for (unsigned di = 0; di < 6; di++) {
        for (unsigned bi = 0; bi < 3; bi++) {
            for (unsigned si = 0; si < 3; si++) {
                for (unsigned fi = 0; fi < 4; fi++) {
                    for (unsigned pi = 0; pi < 3; pi++) {
                        CPU c;
                        memset(&c, 0, sizeof c);
                        c.ax = 0xABCD;
                        c.bx = bxs[bi];
                        c.cx = 0xA511;
                        c.dx = dxs[di];
                        c.si = 0x1111;
                        c.di = 0x2222;
                        c.bp = 0x3333;
                        c.ds = dss[si];
                        c.es = 0x5000;
                        c.ss = 0x4000;
                        c.cs = 0x1111;
                        c.ip = 0xBEEF;
                        c.flags = flagsets[fi];
                        c.dir = (c.flags & FLAG_DF) ? 1 : 0;
                        c.sp = (uint16_t)(sps[pi] + 2);
                        fid_near_frame(&c, NULL, 0, 0x1234);
                        run_case(c);
                    }
                }
            }
        }
    }
    for (int i = 0; i < 100; i++) {
        CPU c = fid_random_cpu();
        if ((uint16_t)(c.bx + 0xA) == 0xFFFF || (uint16_t)(c.bx + 0xC) == 0xFFFF)
            c.bx = (uint16_t)(c.bx + 3);
        fid_near_frame(&c, NULL, 0, fid_rand16());
        run_case(c);
    }
    fid_done("fn_2FB80");
    return 0;
}
