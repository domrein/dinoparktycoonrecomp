/*
 * fn_017DD_test.c - fidelity test for fn_017DD (linear 0x017DD), the cleaned
 * body in src/recomp/fn_017DD.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_017DD_test \
 *          src/recomp/fn_017DD.c src/recomp/fn_017DD_test.c
 * No window, no game image, no SDL.
 *
 * fn_017DD_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_001.c (only the function name differs), including its
 * unreachable tail after the second retf. That tail names fn_017FE, so the
 * test defines a stub that fails if it is ever reached. Both bodies run from
 * the same CPU state, and every register (32-bit), the flags, SP, the stack
 * bytes around SP and any dispatch the retf made are compared. The test calls
 * the address symbol fn_017DD.
 *
 * Inputs: every CL from 0 to 255 (CH random), and for each one every AX
 * (65536, DX random) and every DX (65536, AX random): 33554432 cases, with
 * random incoming flags and registers. The return IP is the 0xFFFF marker
 * except every 4096th case, which uses a real offset so the dispatch path is
 * compared too.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long g_dispatched;
static unsigned g_disp_seg, g_disp_off;
int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatched++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

static uint32_t rng = 0x13579BDFu;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG   0x9000
#define SP_IN    0x0800
#define WIN_LO   0x07F0
#define WIN_HI   0x0810

static uint8_t *m1, *m2;
static long cases, failed;

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->eax == b->eax && a->ebx == b->ebx && a->ecx == b->ecx && a->edx == b->edx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip && a->flags == b->flags &&
           a->dir == b->dir && a->halted == b->halted;
}

/* Random registers and flags, a random stack window, both memories equal. */
static void setup(CPU *a)
{
    memset(a, 0, sizeof *a);
    a->mem = m1;
    a->ss = SS_SEG;
    a->sp = SP_IN;
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        m1[seg_off(SS_SEG, o)] = (uint8_t)rnd16();
    a->eax = rnd32(); a->ebx = rnd32(); a->ecx = rnd32(); a->edx = rnd32();
    a->si = rnd16(); a->di = rnd16(); a->bp = rnd16();
    a->cs = rnd16(); a->ds = rnd16(); a->es = rnd16(); a->fs = rnd16(); a->gs = rnd16();
    a->ip = rnd16(); a->dir = rnd16() & 1;
    a->flags = rnd16();
}

static int same_window(void)
{
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        if (m1[seg_off(SS_SEG, o)] != m2[seg_off(SS_SEG, o)]) return 0;
    return 1;
}

static long g_fallthrough;
void fn_017FE(CPU *cpu) { (void)cpu; g_fallthrough++; }

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_017DD_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_017DD");
    flags_cmp8(cpu, cpu->cl, 0x10);          /* cmp cl, 0x10 */
    if (cc_ae(cpu)) goto L_fn_017DD_000015;  /* jae 0x0015 */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _v = cpu->dx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, cl */
    cpu->cl = (uint8_t)(flags_sub8(cpu, 0, cpu->cl)); /* neg cl */
    cpu->cl = (uint8_t)(flags_add8(cpu, cpu->cl, 0x10)); /* add cl, 0x10 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    { uint16_t _r = cpu->ax | cpu->bx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, bx */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_017DD_000015:;
    cpu->cl = (uint8_t)(flags_sub8(cpu, cpu->cl, 0x10)); /* sub cl, 0x10 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, SEG_0000);                   /* push cs */
    push16(cpu, cpu->es);                    /* push es */
    fn_017FE(cpu); return;                   /* fallthrough 0x0017FE */
}
/* ---- end lifted body ---- */

/* DX:AX >> CL as the lift computes it: below 16, a plain shift; from 16 up,
 * the high word shifted by (CL - 16) masked to 5 bits, 0 past 15. */
static uint32_t want_value(uint32_t v, uint8_t cl)
{
    if (cl < 16) return v >> cl;
    uint8_t c = (uint8_t)((cl - 16) & 0x1F);
    return c >= 16 ? 0 : (v >> 16) >> c;
}

static void run(uint16_t ax, uint16_t dx, uint8_t cl, uint16_t ret_ip)
{
    CPU a;
    setup(&a);
    a.ax = ax; a.dx = dx; a.cl = cl;
    mem_write16(&a, SS_SEG, SP_IN, ret_ip);           /* far call: IP, CS */
    mem_write16(&a, SS_SEG, SP_IN + 2, rnd16());
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        m2[seg_off(SS_SEG, o)] = m1[seg_off(SS_SEG, o)];
    CPU b = a;
    b.mem = m2;

    long d0 = g_dispatched;
    fn_017DD_lifted(&a);
    long da = g_dispatched - d0; unsigned sa = g_disp_seg, oa = g_disp_off;
    d0 = g_dispatched;
    fn_017DD(&b);
    long db = g_dispatched - d0; unsigned sb = g_disp_seg, ob = g_disp_off;
    cases++;

    int bad = !same_cpu(&a, &b) || !same_window() || da != db || (da && (sa != sb || oa != ob));
    if (bad && failed < 10)
        fprintf(stderr, "FAIL dx:ax %04X:%04X cl %u: lifted %04X:%04X bx %04X cx %04X fl %04X | clean %04X:%04X bx %04X cx %04X fl %04X\n",
                dx, ax, cl, a.dx, a.ax, a.bx, a.cx, a.flags, b.dx, b.ax, b.bx, b.cx, b.flags);
    if (bad) failed++;

    /* the contract, checked on the lifted result */
    uint32_t got = ((uint32_t)a.dx << 16) | a.ax;
    if (got != want_value(((uint32_t)dx << 16) | ax, cl) || (uint16_t)(a.sp - SP_IN) != 4) {
        if (failed < 10) fprintf(stderr, "FAIL contract dx:ax %04X:%04X cl %u -> %08X\n", dx, ax, cl, got);
        failed++;
    }
}

int main(void)
{
    m1 = calloc(1, MEM_SIZE); m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }

    for (unsigned cl = 0; cl < 256; cl++)
        for (uint32_t w = 0; w < 0x10000; w++) {
            uint16_t ip = ((w & 0xFFF) == 0) ? 0x1234 : 0xFFFF;
            run((uint16_t)w, rnd16(), (uint8_t)cl, ip);
            run(rnd16(), (uint16_t)w, (uint8_t)cl, ip);
        }

    if (g_fallthrough) { fprintf(stderr, "FAIL the tail after retf ran\n"); failed++; }
    if (memcmp(m1, m2, MEM_SIZE) != 0) { fprintf(stderr, "FAIL memory differs\n"); failed++; }
    free(m1); free(m2);
    if (failed) {
        fprintf(stderr, "fn_017DD: %ld checks failed\n", failed);
        return 1;
    }
    printf("fn_017DD: ok, %ld cases (CL 0..255 x every AX and every DX), lifted and clean agree on registers, flags, SP, stack and dispatch\n", cases);
    return 0;
}
