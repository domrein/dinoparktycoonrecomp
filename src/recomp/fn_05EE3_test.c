/*
 * fn_05EE3_test.c - fidelity test for fn_05EE3 (linear 0x05EE3), the cleaned body in
 * src/recomp/far_strlen_or_zero.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_05EE3_test \
 *          src/recomp/far_strlen_or_zero.c src/recomp/fn_05EE3_test.c
 * No window, no game image, no SDL.
 *
 * fn_05EE3_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_004.c (only the function name differs). Both run from the
 * same CPU state and the same memory, and afterwards every register
 * (32-bit), the flags, SP, the stack bytes around SP, all of memory, and any
 * dispatch the return made are compared. The test calls the address symbol
 * fn_05EE3, so it covers whatever that symbol runs.
 *
 * Inputs: strings of every length 0..300 plus 511, 4095, 65533 and 65534, a 0
 * just past the 65535 bytes the scan looks at, and no 0 in the whole segment;
 * at segments 0000, 1234, F000 and FFFF and offsets 0000, 0001, 7FFF, FF00,
 * FFF0 and FFFF (so strings wrap across the end of the segment); with DF clear
 * and set; random incoming flags and registers; then 30000 random
 * segment/offset/length/direction cases. The far return address is
 * the 0xFFFF marker in most cases and 0 or a real offset in the others.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The lifted retf may call recomp_dispatch; the game has it in runtime16.c.
 * Here it only records the call so both bodies can be compared. */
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

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_05EE3_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_05EE3");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_05EE3_000012;  /* jne 0x0012 */
    flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
    if (cc_e(cpu)) goto L_fn_05EE3_00001C;   /* je 0x001C */
L_fn_05EE3_000012:;
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->cx = (uint16_t)(0xFFFF);            /* mov cx, 0xFFFF */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    cpu->ax = (uint16_t)(~cpu->ax);          /* not ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
L_fn_05EE3_00001C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* ---- end lifted body ---- */

static uint32_t rng = 0x2468ACE1u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG   0x9000
#define SP_IN    0x0800
#define WIN_LO   0x07E0
#define WIN_HI   0x0820

static uint8_t *m1, *m2;
static long cases, failed;

static void put8(uint16_t seg, uint16_t off, uint8_t v)
{
    m1[seg_off(seg, off)] = v;
    m2[seg_off(seg, off)] = v;
}

/* nonzero bytes, then a 0 if nul is set, walking by step */
static void place(uint16_t seg, uint16_t off, uint32_t nonzero, int nul, int step)
{
    for (uint32_t i = 0; i < nonzero; i++)
        put8(seg, (uint16_t)(off + (int32_t)i * step), (uint8_t)(1 + rnd16() % 255));
    if (nul)
        put8(seg, (uint16_t)(off + (int32_t)nonzero * step), 0);
}

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->eax == b->eax && a->ebx == b->ebx && a->ecx == b->ecx && a->edx == b->edx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip && a->flags == b->flags &&
           a->dir == b->dir && a->halted == b->halted;
}

static void run(uint16_t seg, uint16_t off, int dflag, uint16_t ret_ip, uint16_t want)
{
    CPU a;
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        put8(SS_SEG, o, (uint8_t)rnd16());
    a.eax = rnd32(); a.ebx = rnd32(); a.ecx = rnd32(); a.edx = rnd32();
    a.si = rnd16(); a.di = rnd16(); a.bp = rnd16();
    a.cs = rnd16(); a.ds = rnd16(); a.es = rnd16(); a.fs = rnd16(); a.gs = rnd16();
    a.ip = rnd16(); a.dir = rnd16() & 1;
    a.flags = (uint16_t)((rnd16() & ~FLAG_DF) | (dflag ? FLAG_DF : 0));
    /* far call frame: return IP, return CS, then the far pointer (offset, segment) */
    mem_write16(&a, SS_SEG, SP_IN, ret_ip);
    mem_write16(&a, SS_SEG, SP_IN + 2, rnd16());
    mem_write16(&a, SS_SEG, SP_IN + 4, off);
    mem_write16(&a, SS_SEG, SP_IN + 6, seg);
    for (uint16_t o = WIN_LO; o < WIN_HI; o++)
        m2[seg_off(SS_SEG, o)] = m1[seg_off(SS_SEG, o)];
    CPU b = a;
    b.mem = m2;

    long d0 = g_dispatched;
    fn_05EE3_lifted(&a);
    long da = g_dispatched - d0; unsigned sa = g_disp_seg, oa = g_disp_off;
    d0 = g_dispatched;
    fn_05EE3(&b);
    long db = g_dispatched - d0; unsigned sb = g_disp_seg, ob = g_disp_off;
    cases++;

    int bad = !same_cpu(&a, &b) || da != db || (da && (sa != sb || oa != ob));
    for (uint16_t o = WIN_LO; o < WIN_HI && !bad; o++)
        if (m1[seg_off(SS_SEG, o)] != m2[seg_off(SS_SEG, o)]) bad = 1;
    if (bad && failed < 10)
        fprintf(stderr, "FAIL %04X:%04X df %d: lifted ax %04X ax %04X cx %04X di %04X fl %04X sp %04X | clean ax %04X cx %04X di %04X fl %04X sp %04X\n",
                seg, off, dflag, a.ax, a.ax, a.cx, a.di, a.flags, a.sp, b.ax, b.cx, b.di, b.flags, b.sp);
    if (bad) failed++;

    /* the contract, checked on the lifted result */
    if (a.ax != want) { if (failed < 10) fprintf(stderr, "FAIL lifted ax %04X want %04X\n", a.ax, want); failed++; }
    if ((uint16_t)(a.sp - SP_IN) != 4) { if (failed < 10) fprintf(stderr, "FAIL sp delta\n"); failed++; }

    if ((cases & 1023) == 0 && memcmp(m1, m2, MEM_SIZE) != 0) { fprintf(stderr, "FAIL memory differs\n"); failed++; }
}

static uint16_t expect_len(uint16_t seg, uint16_t off, uint32_t nonzero, int nul)
{
    if (seg == 0 && off == 0) return 0;
    return (nul && nonzero <= 65534) ? (uint16_t)nonzero : 0xFFFE;
}

static int dir_step(int dflag) { return (void)dflag, 1;   /* cld: always forward */ }

int main(void)
{
    m1 = calloc(1, MEM_SIZE); m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }
    static const uint16_t segs[] = { 0x0000, 0x1234, 0xF000, 0xFFFF };
    static const uint16_t offs[] = { 0x0000, 0x0001, 0x7FFF, 0xFF00, 0xFFF0, 0xFFFF };
    static const uint32_t longs[] = { 511, 4095, 65533, 65534 };
    static const uint16_t ips[] = { 0xFFFF, 0xFFFF, 0xFFFF, 0x0000, 0x1234 };
    long k = 0;

    for (unsigned si = 0; si < 4; si++)
        for (unsigned oi = 0; oi < 6; oi++)
            for (int dflag = 0; dflag <= 1; dflag++) {
                uint16_t seg = segs[si], off = offs[oi];
                int step = dir_step(dflag);
                for (uint32_t len = 0; len < 301 + 4; len++) {
                    uint32_t n = len < 301 ? len : longs[len - 301];
                    place(seg, off, n, 1, step);
                    run(seg, off, dflag, ips[k++ % 5], expect_len(seg, off, n, 1));
                }
                /* a 0 just past the 65535 bytes the scan looks at */
                place(seg, off, 65535, 1, step);
                run(seg, off, dflag, ips[k++ % 5], expect_len(seg, off, 65535, 1));
                /* no 0 anywhere in the segment */
                place(seg, off, 65536, 0, step);
                run(seg, off, dflag, ips[k++ % 5], expect_len(seg, off, 65536, 0));
            }

    for (int i = 0; i < 30000; i++) {
        uint16_t seg;
        do seg = rnd16(); while (seg >= 0x807E && seg <= 0x9081);   /* keep clear of the stack window */
        uint16_t off = rnd16();
        int dflag = rnd16() & 1;
        uint32_t n = rnd16() % 2048;
        place(seg, off, n, 1, dir_step(dflag));
        run(seg, off, dflag, ips[k++ % 5], expect_len(seg, off, n, 1));
    }

    if (memcmp(m1, m2, MEM_SIZE) != 0) { fprintf(stderr, "FAIL memory differs at end\n"); failed++; }
    free(m1); free(m2);
    if (failed) {
        fprintf(stderr, "fn_05EE3: %ld checks failed\n", failed);
        return 1;
    }
    printf("fn_05EE3: ok, %ld cases, lifted and clean agree on registers, flags, SP, stack, memory and dispatch\n", cases);
    return 0;
}
