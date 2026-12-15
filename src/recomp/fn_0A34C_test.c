/*
 * Fidelity test for fn_0A34C (linear 0x0A34C), the cleaned body in
 * src/recomp/linear_getpixel.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_0A34C_test \
 *          src/recomp/linear_getpixel.c src/recomp/fn_0A34C_test.c
 * No window, no game image, no SDL. A000 reads are flat bytes.
 *
 * fn_0A34C_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_006.c, renamed so both can be linked together.
 * There is no direct caller, so each case compares the full CPU and the
 * full memory. The stride stays the immediate 0x140.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_0A34C_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A34C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
    cpu->bx = (uint16_t)(0xA000);            /* mov bx, 0xA000 */
    cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* ---- end lifted body ---- */

static int g_failed;
static int g_disp;
static unsigned g_disp_seg, g_disp_off;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_disp++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

static uint32_t rng = 0xA34C1234u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}

#define SS_SEG  0x5000
#define SP_IN   0x2000

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip &&
           a->flags == b->flags && a->dir == b->dir && a->halted == b->halted;
}

/* Far frame at entry SP: ret IP, ret CS, x, y. The pixel byte is planted at
 * A000:(y * 0x140 + x), low 16 bits only, and the next byte is its inverse. */
static void setup(CPU *cpu, uint8_t *mem, uint16_t x, uint16_t y,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ss = SS_SEG;
    cpu->sp = SP_IN;
    cpu->ds = rnd16();
    cpu->es = rnd16();
    cpu->cs = rnd16();
    cpu->fs = rnd16();
    cpu->gs = rnd16();
    cpu->ax = rnd16();
    cpu->bx = rnd16();
    cpu->cx = rnd16();
    cpu->dx = rnd16();
    cpu->si = rnd16();
    cpu->di = rnd16();
    cpu->bp = rnd16();
    cpu->ip = rnd16();
    cpu->flags = flags;
    cpu->dir = rnd16() & 1;
    cpu->halted = 0;
    mem_write16(cpu, SS_SEG, SP_IN, ret_ip);
    mem_write16(cpu, SS_SEG, (uint16_t)(SP_IN + 2), ret_cs);
    mem_write16(cpu, SS_SEG, (uint16_t)(SP_IN + 4), x);
    mem_write16(cpu, SS_SEG, (uint16_t)(SP_IN + 6), y);

    uint16_t off = (uint16_t)(x + (uint16_t)((uint32_t)y * 0x140));
    uint8_t pix = (uint8_t)(0xA5 ^ (uint8_t)x ^ (uint8_t)(y * 3));
    if (pix == 0) pix = 0x3C;
    mem_write8(cpu, VGA_SEGMENT, off, pix);
    mem_write8(cpu, VGA_SEGMENT, (uint16_t)(off + 1), (uint8_t)~pix);
}

static void fail(uint16_t x, uint16_t y, const char *msg)
{
    if (g_failed < 8)
        fprintf(stderr, "FAIL x=%04X y=%04X: %s\n", x, y, msg);
    g_failed++;
}

static void check(uint8_t *m1, uint8_t *m2, uint16_t x, uint16_t y,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    CPU a, b;
    setup(&a, m1, x, y, flags, ret_ip, ret_cs);
    memcpy(m2, m1, MEM_SIZE);
    memcpy(&b, &a, sizeof b);
    b.mem = m2;

    uint16_t si = a.si, di = a.di, bp = a.bp, ds = a.ds, es = a.es;
    uint16_t off = (uint16_t)(x + (uint16_t)((uint32_t)y * 0x140));
    uint32_t prod = (uint32_t)y * 0x140;
    uint8_t pix = mem_read8(&a, VGA_SEGMENT, off);
    uint16_t sum = (uint16_t)(x + (uint16_t)prod);
    uint16_t want_flags = (uint16_t)((flags & (uint16_t)~(FLAG_CF | FLAG_OF | FLAG_AF | FLAG_SF | FLAG_ZF | FLAG_PF)) |
                            FLAG_ZF | FLAG_PF |
                            (((x ^ (uint16_t)prod ^ sum) & 0x10) ? FLAG_AF : 0));
    int want_disp = (ret_ip != 0 && ret_ip != 0xFFFF);

    g_disp = 0;
    fn_0A34C_lifted(&a);
    int ld = g_disp;
    unsigned ls = g_disp_seg, lo = g_disp_off;
    g_disp = 0;
    fn_0A34C(&b);
    int cd = g_disp;
    unsigned cs = g_disp_seg, co = g_disp_off;

    if (!same_cpu(&a, &b))
        fail(x, y, "cpu");
    if (memcmp(m1, m2, MEM_SIZE) != 0)
        fail(x, y, "memory");
    if (ld != cd || (ld && (ls != cs || lo != co)))
        fail(x, y, "dispatch");

    if (b.ax != pix) fail(x, y, "ax");
    if (b.dx != (uint16_t)(prod >> 16)) fail(x, y, "dx");
    if (b.cx != 0x140) fail(x, y, "cx");
    if (b.bx != 0xA000) fail(x, y, "bx");
    if (b.si != si || b.di != di || b.bp != bp || b.ds != ds || b.es != es)
        fail(x, y, "restored");
    if (b.sp != (uint16_t)(SP_IN + 4)) fail(x, y, "sp");
    if (b.cs != SEG_091D) fail(x, y, "cs");
    if (b.ss != SS_SEG) fail(x, y, "ss");
    if (b.flags != want_flags) fail(x, y, "flags");
    if (cd != want_disp || (want_disp && (cs != ret_cs || co != ret_ip)))
        fail(x, y, "dispatch contract");
    /* The lift must meet the same contract, including the omitted 0x3020 loads. */
    if (a.ax != pix || a.dx != (uint16_t)(prod >> 16) || a.bx != 0xA000 || a.flags != want_flags)
        fail(x, y, "lifted contract");
}

int main(void)
{
    uint8_t *m1 = calloc(1, MEM_SIZE);
    uint8_t *m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }

    static const uint16_t xs[] = {0, 1, 0x13F, 0x140, 0xFFFF, 0x7FFF};
    static const uint16_t ys[] = {0, 1, 0xC7, 0xC8, 0x100, 0xFFFF, 0x7FFF};
    static const uint16_t fl[] = {0, FLAG_AF, FLAG_DF, FLAG_CF | FLAG_OF};
    static const uint16_t rets[] = {0xFFFF, 0, 0x1234};
    long cases = 0;

    for (size_t ix = 0; ix < sizeof xs / sizeof xs[0]; ix++)
        for (size_t iy = 0; iy < sizeof ys / sizeof ys[0]; iy++)
            for (size_t iff = 0; iff < sizeof fl / sizeof fl[0]; iff++)
                for (size_t ir = 0; ir < sizeof rets / sizeof rets[0]; ir++) {
                    check(m1, m2, xs[ix], ys[iy], fl[iff], rets[ir], 0x1111);
                    cases++;
                }
    for (int n = 0; n < 2000; n++) {
        check(m1, m2, rnd16(), rnd16(), rnd16(), rnd16(), rnd16());
        cases++;
    }

    free(m1);
    free(m2);
    if (g_failed) {
        fprintf(stderr, "fn_0A34C: %d checks failed\n", g_failed);
        return 1;
    }
    printf("fn_0A34C: ok, %ld cases, lifted and clean agree on cpu, memory, and dispatch\n", cases);
    return 0;
}
