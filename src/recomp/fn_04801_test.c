/*
 * Exhaustive test for the readable fn_04801 (linear 0x04801).
 *
 * Build: gcc -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o /tmp/fn_04801_test \
 *          src/recomp/examples/fn_04801_clean.c src/recomp/fn_04801_test.c
 * No window, no game image, no SDL.
 *
 * fn_04801_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_003.c, renamed so both can be linked together.
 * For every one of the 65536 argument words, both run from the same CPU
 * state (random registers, random flags, a recognisable stack) and the whole
 * CPU and the stack neighbourhood are compared afterwards.
 */
#include "gen/recomp_all.h"
#include "examples/fn_04801_clean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIFTED_NAME fn_04801_lifted
/* ---- lifted body, verbatim (only the function name differs) ---- */
void LIFTED_NAME(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_04801");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov ax, word ss:[bp+0x4] */
    flags_cmp16(cpu, cpu->ax, 0x5C);         /* cmp ax, 0x5C */
    if (cc_e(cpu)) goto L_fn_04801_000010;   /* je 0x0010 */
    flags_cmp16(cpu, cpu->ax, 0x2F);         /* cmp ax, 0x2F */
    if (cc_ne(cpu)) goto L_fn_04801_000015;  /* jne 0x0015 */
L_fn_04801_000010:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_04801_000017;                  /* jmp 0x0017 */
L_fn_04801_000015:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_04801_000017:;
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    cpu->sp += 0x4; return;                  /* ret 0x2 */
}
/* ---- end lifted body ---- */

static int g_failed;

static uint32_t rng = 0x12345678u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}

#define SS_SEG   0x2000
#define SP_IN    0x0800
#define WIN_LO   0x07F0
#define WIN_HI   0x0810

/* Memory is allocated once and only the stack neighbourhood is reset, so the
 * exhaustive sweep stays fast. Nothing in either body touches memory outside
 * the stack. */
static void setup(CPU *cpu, uint8_t *mem, uint16_t arg, uint16_t flags)
{
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ss = SS_SEG;
    cpu->sp = SP_IN;
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        mem_write8(cpu, SS_SEG, o, (uint8_t)(rnd16() >> 3));
    cpu->ds = rnd16(); cpu->es = rnd16(); cpu->cs = rnd16();
    cpu->ax = rnd16(); cpu->bx = rnd16(); cpu->cx = rnd16(); cpu->dx = rnd16();
    cpu->si = rnd16(); cpu->di = rnd16(); cpu->bp = rnd16();
    cpu->flags = flags;
    cpu->dir = 0;
    /* near call frame: return word, then the argument word */
    mem_write16(cpu, SS_SEG, SP_IN, 0xFFFF);
    mem_write16(cpu, SS_SEG, (uint16_t)(SP_IN + 2), arg);
}

static int same_regs(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->flags == b->flags;
}

int main(void)
{
    uint8_t *m1 = calloc(1, MEM_SIZE), *m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }
    long cases = 0, ones = 0;

    for (uint32_t w = 0; w < 0x10000; w++) {
        /* several flag patterns, so incoming AF/CF/etc. are varied */
        for (int k = 0; k < 4; k++) {
            uint16_t flags = (k == 0) ? 0 : (k == 1) ? 0xFFFF : rnd16();
            CPU a, b;
            setup(&a, m1, (uint16_t)w, flags);
            memcpy(&b, &a, sizeof b);
            b.mem = m2;
            for (uint16_t o = WIN_LO; o < WIN_HI; o++)
                mem_write8(&b, SS_SEG, o, mem_read8(&a, SS_SEG, o));

            fn_04801_lifted(&a);
            fn_04801_clean(&b);
            cases++;

            int bad = !same_regs(&a, &b);
            for (uint16_t o = WIN_LO; o < WIN_HI && !bad; o++)
                if (mem_read8(&a, SS_SEG, o) != mem_read8(&b, SS_SEG, o)) bad = 1;
            if (bad && g_failed < 10) {
                fprintf(stderr, "FAIL word %04X flags %04X: lifted ax %04X sp %04X fl %04X | clean ax %04X sp %04X fl %04X\n",
                        w, flags, a.ax, a.sp, a.flags, b.ax, b.sp, b.flags);
            }
            if (bad) g_failed++;

            /* contract checks against the lifted result */
            uint16_t want = (w == 0x5C || w == 0x2F) ? 1 : 0;
            if (a.ax != want) { if (g_failed < 10) fprintf(stderr, "FAIL lifted ax for %04X\n", w); g_failed++; }
            if (fn_04801_word((uint16_t)w) != want) { g_failed++; }
            if ((uint16_t)(a.sp - SP_IN) != 4) { if (g_failed < 10) fprintf(stderr, "FAIL sp delta\n"); g_failed++; }
            if (want) ones++;
        }
    }

    free(m1); free(m2);
    if (g_failed) {
        fprintf(stderr, "fn_04801: %d checks failed\n", g_failed);
        return 1;
    }
    printf("fn_04801: ok, %ld cases (65536 words x 4 flag patterns), lifted and clean agree on registers, flags, stack\n", cases);
    (void)ones;
    return 0;
}
