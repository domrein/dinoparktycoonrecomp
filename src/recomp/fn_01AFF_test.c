/*
 * fn_01AFF_test.c - fidelity test for fn_01AFF (linear 0x01AFF), the cleaned
 * body in src/recomp/huge_ptr_cmp.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_01AFF_test \
 *          src/recomp/huge_ptr_cmp.c src/recomp/fn_01AFF_test.c
 * No window, no game image, no SDL.
 *
 * fn_01AFF_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_001.c (only the function name differs). Both run from
 * the same CPU state, and every register (32-bit), the flags, SP and the stack
 * bytes around SP are compared. The test calls the address symbol fn_01AFF.
 *
 * Inputs (AX, BX, CX, DX; random incoming flags and other registers):
 *   - all 8^4 combinations of 0, 1, 0xF, 0x10, 0x7FFF, 0x8000, 0xFFF0, 0xFFFF,
 *     with 4 flag patterns each;
 *   - every AX (65536) x 64 random BX/CX/DX;
 *   - every BX (65536) x 64 random AX/CX/DX;
 *   - 2^20 random pairs whose normalized segments are equal, so the second
 *     compare runs (equal, below and above offsets).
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

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_01AFF_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01AFF");
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ch = (uint8_t)(cpu->al);            /* mov ch, al */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->al = (uint8_t)(cpu->ch);            /* mov al, ch */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
    cpu->bl = (uint8_t)(cpu->ah);            /* mov bl, ah */
    { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
    { uint16_t _r = cpu->bx & 0xF; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* and bx, 0xF */
    flags_cmp16(cpu, cpu->dx, cpu->cx);      /* cmp dx, cx */
    if (cc_ne(cpu)) goto L_fn_01AFF_000020;  /* jne 0x0020 */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
L_fn_01AFF_000020:;
    cpu->sp += 2; return;                    /* ret */
}
/* ---- end lifted body ---- */

static void run(uint16_t ax, uint16_t bx, uint16_t cx, uint16_t dx, int flag_kind)
{
    CPU a;
    setup(&a);
    a.ax = ax; a.bx = bx; a.cx = cx; a.dx = dx;
    if (flag_kind == 1) a.flags = 0;
    if (flag_kind == 2) a.flags = 0xFFFF;
    mem_write16(&a, SS_SEG, SP_IN, 0xFFFF);          /* near call return marker */
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        m2[seg_off(SS_SEG, o)] = m1[seg_off(SS_SEG, o)];
    CPU b = a;
    b.mem = m2;

    fn_01AFF_lifted(&a);
    fn_01AFF(&b);
    cases++;

    int bad = !same_cpu(&a, &b) || !same_window();
    if (bad && failed < 10)
        fprintf(stderr, "FAIL ax %04X bx %04X cx %04X dx %04X: lifted ax %04X bx %04X cx %04X dx %04X fl %04X | clean ax %04X bx %04X cx %04X dx %04X fl %04X\n",
                ax, bx, cx, dx, a.ax, a.bx, a.cx, a.dx, a.flags, b.ax, b.bx, b.cx, b.dx, b.flags);
    if (bad) failed++;

    /* the contract, checked on the lifted result */
    uint16_t s1 = (uint16_t)(dx + (ax >> 4)), s2 = (uint16_t)(cx + (bx >> 4));
    uint16_t o1 = ax & 0xF, o2 = bx & 0xF;
    int below = s1 != s2 ? s1 < s2 : o1 < o2;
    int equal = s1 == s2 && o1 == o2;
    if (a.dx != s1 || a.cx != s2 || a.ax != o1 || a.bx != o2 ||
        !!(a.flags & FLAG_CF) != below || !!(a.flags & FLAG_ZF) != equal ||
        (uint16_t)(a.sp - SP_IN) != 2 || mem_read16(&a, SS_SEG, SP_IN - 2) != cx) {
        if (failed < 10) fprintf(stderr, "FAIL contract ax %04X bx %04X cx %04X dx %04X\n", ax, bx, cx, dx);
        failed++;
    }
}

int main(void)
{
    m1 = calloc(1, MEM_SIZE); m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }
    static const uint16_t edge[] = { 0, 1, 0xF, 0x10, 0x7FFF, 0x8000, 0xFFF0, 0xFFFF };

    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++)
        for (int k = 0; k < 8; k++) for (int l = 0; l < 8; l++)
            for (int f = 0; f < 4; f++)
                run(edge[i], edge[j], edge[k], edge[l], f);

    for (uint32_t w = 0; w < 0x10000; w++)
        for (int r = 0; r < 64; r++)
            run((uint16_t)w, rnd16(), rnd16(), rnd16(), r & 3);

    for (uint32_t w = 0; w < 0x10000; w++)
        for (int r = 0; r < 64; r++)
            run(rnd16(), (uint16_t)w, rnd16(), rnd16(), r & 3);

    for (int i = 0; i < (1 << 20); i++) {
        uint16_t ax = rnd16(), dx = rnd16(), bx = rnd16();
        uint16_t cx = (uint16_t)(dx + (ax >> 4) - (bx >> 4));   /* same normalized segment */
        if (i & 1) bx = (uint16_t)((bx & 0xFFF0) | (ax & 0xF));  /* and half the time the same offset */
        run(ax, bx, cx, dx, i & 3);
    }

    if (memcmp(m1, m2, MEM_SIZE) != 0) { fprintf(stderr, "FAIL memory differs\n"); failed++; }
    free(m1); free(m2);
    if (failed) {
        fprintf(stderr, "fn_01AFF: %ld checks failed\n", failed);
        return 1;
    }
    printf("fn_01AFF: ok, %ld cases, lifted and clean agree on registers, flags, SP and stack\n", cases);
    return 0;
}
