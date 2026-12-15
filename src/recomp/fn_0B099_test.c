/*
 * fn_0B099_test.c - fidelity test for fn_0B099 (linear 0x0B099), the cleaned
 * body set_plane_stride in src/recomp/set_plane_stride.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_0B099_test \
 *          src/recomp/set_plane_stride.c src/recomp/fn_0B099_test.c
 * No window, no game image, no SDL.
 *
 * fn_0B099_lifted below is the lifted body copied verbatim from
 * src/recomp/gen/recomp_006.c (only the function name differs). Both run from
 * the same CPU state and the same memory. Afterwards every register, the
 * flags, SP, both memories, and any dispatch the retf made are compared.
 * The stride word, AX, and BX are also checked against the formula.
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

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_0B099_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0B099");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA27E)); /* mov bx, word ds:[0xA27E] */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_ne(cpu)) goto L_fn_0B099_00001C;  /* jne 0x001C */
    goto L_fn_0B099_000020;                  /* jmp 0x0020 */
    /* nop */                                /* nop */
L_fn_0B099_00001C:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
L_fn_0B099_000020:;
    mem_write16(cpu, SEG_091D, 0x2C, (uint16_t)(cpu->ax)); /* mov word cs:[0x2C], ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* ---- end lifted body ---- */

static uint32_t rng = 0x0B099u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define DGROUP  0x3020
#define SS_SEG  0x4000
#define SP_IN   0x1000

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

static long run(void (*fn)(CPU *), CPU *cpu, unsigned *seg, unsigned *off)
{
    g_dispatched = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
    fn(cpu);
    *seg = g_disp_seg;
    *off = g_disp_off;
    return g_dispatched;
}

static void check(uint16_t width, uint16_t mode, uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    CPU a, b;
    cases++;
    memset(m1, 0, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.eax = rnd32(); a.ebx = rnd32(); a.ecx = rnd32(); a.edx = rnd32();
    a.si = rnd16(); a.di = rnd16(); a.bp = rnd16();
    a.ds = rnd16(); a.es = rnd16(); a.fs = rnd16(); a.gs = rnd16();
    a.cs = rnd16(); a.ip = rnd16(); a.dir = rnd16() & 1;
    a.flags = flags;
    a.halted = 0;

    /* Scatter the stack window so the five saved registers are not zeros. */
    for (uint16_t o = (uint16_t)(SP_IN - 0x20); o < SP_IN; o++)
        m1[seg_off(SS_SEG, o)] = (uint8_t)rnd16();

    mem_write16(&a, DGROUP, 0xA27E, mode);
    mem_write16(&a, SEG_091D, 0x2C, 0xAAAA);
    push16(&a, width);
    push16(&a, ret_cs);
    push16(&a, ret_ip);

    uint16_t sp_entry = a.sp;
    uint16_t si = a.si, di = a.di, bp = a.bp, ds = a.ds, es = a.es;
    uint16_t cx = a.cx, dx = a.dx;
    uint32_t ecx = a.ecx, edx = a.edx;

    memcpy(m2, m1, MEM_SIZE);
    b = a;
    b.mem = m2;

    unsigned seg_l = 0, off_l = 0, seg_c = 0, off_c = 0;
    long disp_l = run(fn_0B099_lifted, &a, &seg_l, &off_l);
    long disp_c = run(fn_0B099, &b, &seg_c, &off_c);

    uint16_t want = mode != 0 ? (uint16_t)(width >> 2) : width;
    int bad = 0;
    if (!same_cpu(&a, &b) || memcmp(m1, m2, MEM_SIZE) != 0 ||
        disp_l != disp_c || seg_l != seg_c || off_l != off_c)
        bad = 1;
    if (a.ax != want || b.ax != want || a.bx != mode || b.bx != mode)
        bad = 1;
    if (mem_read16(&a, SEG_091D, 0x2C) != want || mem_read16(&b, SEG_091D, 0x2C) != want)
        bad = 1;
    if (a.sp != (uint16_t)(sp_entry + 4) || a.si != si || a.di != di || a.bp != bp ||
        a.ds != ds || a.es != es || a.cx != cx || a.dx != dx || a.ecx != ecx || a.edx != edx)
        bad = 1;
    if (a.cs != SEG_091D)
        bad = 1;
    long want_disp = (ret_ip != 0 && ret_ip != 0xFFFF) ? 1 : 0;
    if (disp_l != want_disp || (want_disp && (seg_l != ret_cs || off_l != ret_ip)))
        bad = 1;
    /* The five pushes stay in memory under the entry SP: bp, es, si, di, ds. */
    if (mem_read16(&a, SS_SEG, (uint16_t)(sp_entry - 2)) != bp ||
        mem_read16(&a, SS_SEG, (uint16_t)(sp_entry - 4)) != es ||
        mem_read16(&a, SS_SEG, (uint16_t)(sp_entry - 6)) != si ||
        mem_read16(&a, SS_SEG, (uint16_t)(sp_entry - 8)) != di ||
        mem_read16(&a, SS_SEG, (uint16_t)(sp_entry - 10)) != ds)
        bad = 1;

    if (bad) {
        failed++;
        if (failed <= 8) {
            printf("fail width=0x%04X mode=0x%04X flags=0x%04X ret=%04X:%04X\n",
                   width, mode, flags, ret_cs, ret_ip);
            printf("  lift ax=%04X bx=%04X sp=%04X fl=%04X cs=%04X ds=%04X es=%04X disp=%ld\n",
                   a.ax, a.bx, a.sp, a.flags, a.cs, a.ds, a.es, disp_l);
            printf("  host ax=%04X bx=%04X sp=%04X fl=%04X cs=%04X ds=%04X es=%04X disp=%ld\n",
                   b.ax, b.bx, b.sp, b.flags, b.cs, b.ds, b.es, disp_c);
            if (memcmp(m1, m2, MEM_SIZE) != 0) {
                for (size_t i = 0; i < MEM_SIZE; i++) {
                    if (m1[i] != m2[i]) {
                        printf("  mem[0x%zX] lift=%02X host=%02X\n", i, m1[i], m2[i]);
                        break;
                    }
                }
            }
        }
    }
}

int main(void)
{
    static const uint16_t widths[] = {
        0, 1, 2, 3, 4, 5, 0x7F, 0x80, 0xFF, 0x100,
        0x140, 0x141, 0x280, 0x281, 0x7FFF, 0x8000, 0xAAAA, 0xFFFF
    };
    static const uint16_t modes[] = {
        0, 1, 2, 0xFF, 0x100, 0x7FFF, 0x8000, 0xFFFF
    };
    static const uint16_t flagsets[] = {
        0, FLAG_DF, FLAG_AF, (uint16_t)(FLAG_DF | FLAG_AF), 0xFFFF
    };
    static const uint16_t rets[] = { 0xFFFF, 0, 0x1234 };

    m1 = calloc(1, MEM_SIZE);
    m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) {
        printf("fn_0B099: out of memory\n");
        return 1;
    }

    for (unsigned w = 0; w < sizeof widths / sizeof widths[0]; w++)
        for (unsigned mo = 0; mo < sizeof modes / sizeof modes[0]; mo++)
            for (unsigned f = 0; f < sizeof flagsets / sizeof flagsets[0]; f++)
                for (unsigned r = 0; r < sizeof rets / sizeof rets[0]; r++)
                    check(widths[w], modes[mo], flagsets[f], rets[r], 0x091D);

    for (int i = 0; i < 4000; i++) {
        uint16_t ret = rnd16();
        if ((i % 5) == 0) ret = 0xFFFF;
        if ((i % 5) == 1) ret = 0;
        check(rnd16(), rnd16(), rnd16(), ret, rnd16());
    }

    free(m1);
    free(m2);
    if (failed) {
        printf("fn_0B099: %ld failure(s) in %ld cases\n", failed, cases);
        return 1;
    }
    printf("fn_0B099: ok, %ld cases\n", cases);
    return 0;
}
