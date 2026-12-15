/*
 * fn_0765B_test.c - fidelity test for fn_0765B (linear 0x0765B).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_0765B_test \
 *          src/recomp/set_cursor_rect.c src/recomp/fn_0765B_test.c
 *
 * The lifted copy is verbatim. fn_031FF is a stub: the real helper prints
 * and tail-jumps, and both bodies call this stub instead. It counts and
 * clobbers AX, BX, and AF so a skipped or doubled call cannot match.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void fn_0765B_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_0765B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0765B_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0765B_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ds, 0x7BC6, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x7BC8, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BC8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ds, 0x7BCA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ds, 0x7BCC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BCC], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static uint32_t rng = 0x0765Bu;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG  0x5000
#define SP_IN   0x2000

static uint8_t *m1, *m2;
static long cases, failed;
static int g_dispatched, g_stk;
static unsigned g_disp_seg, g_disp_off;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatched++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

void fn_031FF(CPU *cpu)
{
    g_stk++;
    cpu->ax = (uint16_t)(cpu->ax ^ 0x1111);
    cpu->bx = (uint16_t)(cpu->bx ^ 0xA5A5);
    cpu->flags = (uint16_t)(cpu->flags ^ FLAG_AF);
}

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->eax == b->eax && a->ebx == b->ebx && a->ecx == b->ecx && a->edx == b->edx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip && a->flags == b->flags &&
           a->dir == b->dir && a->halted == b->halted;
}

static int run(void (*fn)(CPU *), CPU *cpu, unsigned *seg, unsigned *off, int *stk)
{
    g_dispatched = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
    g_stk = 0;
    fn(cpu);
    *seg = g_disp_seg;
    *off = g_disp_off;
    *stk = g_stk;
    return g_dispatched;
}

static void check(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom,
                  uint16_t limit, uint16_t flags, uint16_t ret_ip, uint16_t ret_cs,
                  uint16_t ds)
{
    CPU a, b;
    cases++;
    memset(m1, 0xA5, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.eax = rnd32(); a.ebx = rnd32(); a.ecx = rnd32(); a.edx = rnd32();
    a.si = rnd16(); a.di = rnd16(); a.bp = rnd16();
    a.ds = ds; a.es = rnd16(); a.fs = rnd16(); a.gs = rnd16();
    a.cs = rnd16(); a.ip = rnd16(); a.dir = rnd16() & 1;
    a.flags = flags;
    a.halted = 0;
    for (uint16_t o = (uint16_t)(SP_IN - 0x40); o < SP_IN; o++)
        m1[seg_off(SS_SEG, o)] = (uint8_t)rnd16();
    mem_write16(&a, ds, 0x3DE4, limit);
    /* Poison the rectangle so a missed store cannot look like success. */
    mem_write16(&a, ds, 0x7BC6, 0x1111);
    mem_write16(&a, ds, 0x7BC8, 0x2222);
    mem_write16(&a, ds, 0x7BCA, 0x3333);
    mem_write16(&a, ds, 0x7BCC, 0x4444);

    push16(&a, bottom);
    push16(&a, right);
    push16(&a, top);
    push16(&a, left);
    push16(&a, ret_cs);
    push16(&a, ret_ip);

    uint16_t sp_entry = a.sp;
    uint16_t sp_at_cmp = (uint16_t)(sp_entry - 2);
    uint16_t si = a.si, di = a.di, bp = a.bp, es = a.es, bx = a.bx;
    int skip = (uint16_t)limit > sp_at_cmp;

    memcpy(m2, m1, MEM_SIZE);
    b = a;
    b.mem = m2;

    unsigned seg_l = 0, off_l = 0, seg_c = 0, off_c = 0;
    int stk_l = 0, stk_c = 0;
    int disp_l = run(fn_0765B_lifted, &a, &seg_l, &off_l, &stk_l);
    int disp_c = run(fn_0765B, &b, &seg_c, &off_c, &stk_c);

    int bad = 0;
    if (!same_cpu(&a, &b) || memcmp(m1, m2, MEM_SIZE) != 0 ||
        disp_l != disp_c || seg_l != seg_c || off_l != off_c || stk_l != stk_c)
        bad = 1;
    if (mem_read16(&b, ds, 0x7BC6) != top || mem_read16(&b, ds, 0x7BC8) != left ||
        mem_read16(&b, ds, 0x7BCA) != bottom || mem_read16(&b, ds, 0x7BCC) != right)
        bad = 1;
    if (b.ax != right || b.cs != SEG_0693 || b.ds != ds || b.si != si ||
        b.di != di || b.es != es)
        bad = 1;
    if (skip) {
        if (stk_c != 0 || b.sp != (uint16_t)(sp_entry + 4) || b.bp != bp || b.bx != bx)
            bad = 1;
        int want = (ret_ip != 0 && ret_ip != 0xFFFF) ? 1 : 0;
        if (disp_c != want || (want && (seg_c != ret_cs || off_c != ret_ip)))
            bad = 1;
    } else {
        if (stk_c != 1 || b.bp != 0xFFFF || disp_c != 1 ||
            off_c != SEG_0693 || seg_c != bp)
            bad = 1;
    }
    if (bad && failed < 8) {
        printf("fail left=%04x top=%04x right=%04x bottom=%04x limit=%04x flags=%04x ret=%04x:%04x ds=%04x skip=%d\n",
               left, top, right, bottom, limit, flags, ret_cs, ret_ip, ds, skip);
        printf("  lift ax=%04x bp=%04x sp=%04x fl=%04x bx=%04x stk=%d disp=%d %04x:%04x\n",
               a.ax, a.bp, a.sp, a.flags, a.bx, stk_l, disp_l, seg_l, off_l);
        printf("  clean ax=%04x bp=%04x sp=%04x fl=%04x bx=%04x stk=%d disp=%d %04x:%04x\n",
               b.ax, b.bp, b.sp, b.flags, b.bx, stk_c, disp_c, seg_c, off_c);
    }
    if (bad)
        failed++;
}

int main(void)
{
    m1 = calloc(1, MEM_SIZE);
    m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) {
        printf("fn_0765B: out of memory\n");
        return 1;
    }
    static const uint16_t lefts[] = {0, 1, 0xFFFF};
    static const uint16_t tops[] = {0, 1, 0xFFFF};
    static const uint16_t rights[] = {0, 0x140, 0x145, 0xFFFF};
    static const uint16_t bottoms[] = {0, 0xC8, 0xFFFF};
    static const uint16_t flagsets[] = {0, FLAG_AF, FLAG_CF | FLAG_OF, FLAG_DF};
    static const uint16_t rets[] = {0xFFFF, 0, 0x1234};
    /* SP at the compare is SP_IN - 6 words - the push bp. */
    uint16_t sp_at_cmp = (uint16_t)(SP_IN - 12 - 2);
    uint16_t limits[] = {
        (uint16_t)(sp_at_cmp + 1),
        sp_at_cmp,
        (uint16_t)(sp_at_cmp - 1)
    };
    for (unsigned il = 0; il < 3; il++)
    for (unsigned it = 0; it < 3; it++)
    for (unsigned ir = 0; ir < 4; ir++)
    for (unsigned ib = 0; ib < 3; ib++)
    for (unsigned im = 0; im < 3; im++)
    for (unsigned iff = 0; iff < 4; iff++)
    for (unsigned ip = 0; ip < 3; ip++)
        check(lefts[il], tops[it], rights[ir], bottoms[ib],
              limits[im], flagsets[iff], rets[ip], 0x0ABC, 0x3020);

    for (int n = 0; n < 2000; n++)
        check(rnd16(), rnd16(), rnd16(), rnd16(), rnd16(), rnd16(),
              rnd16(), rnd16(), rnd16());

    free(m1);
    free(m2);
    if (failed) {
        printf("fn_0765B: %ld failure(s) in %ld cases\n", failed, cases);
        return 1;
    }
    printf("fn_0765B: ok, %ld cases\n", cases);
    return 0;
}
