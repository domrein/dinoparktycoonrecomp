/*
 * Fidelity test for fn_06A12 (linear 0x06A12), the cleaned body in
 * src/recomp/restore_cursor.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_06A12_test \
 *          src/recomp/restore_cursor.c src/recomp/fn_06A12_test.c
 * No window, no game image, no SDL.
 *
 * fn_06A12_lifted is the lifted body copied verbatim from
 * src/recomp/gen/recomp_004.c, renamed so both can be linked. The
 * height clip stays 0xC8. Slots and the stack check are stubbed.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_06A12_lifted(CPU *cpu)
{
    cpu->cs = SEG_0693;
    RECOMP_ENTER("fn_06A12");
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_06A12_00000C;   /* ja 0x000C */
    push16(cpu, SEG_0693); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_06A12_00000C:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x7BC3)); /* mov al, byte ds:[0x7BC3] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAB)); /* mov ax, word ds:[0xAB] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_06A12_000026;  /* jle 0x0026 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xAB))); /* sub ax, word ds:[0xAB] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_06A12_000026:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A12_000079;   /* je 0x0079 */
    mem_write16(cpu, cpu->ds, 0xAF, (uint16_t)(0x0)); /* mov word ds:[0xAF], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_06A12_00005D;   /* je 0x005D */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7B88)); /* push word ds:[0x7B88] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xAD)); /* mov ax, word ds:[0xAD] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2C2; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2C2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_06A12_00005D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x4290)); /* push word ds:[0x4290] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x428E)); /* push word ds:[0x428E] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAD)); /* push word ds:[0xAD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xAB)); /* push word ds:[0xAB] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA9)); /* push word ds:[0xA9] */
    { uint16_t _o=0xA248; uint16_t _s=cpu->ds; push16(cpu,SEG_0693); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA248] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_06A12_000079:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* ---- end lifted body ---- */

static int g_failed;
static int g_chk;
static int g_disp;
static unsigned g_disp_seg, g_disp_off;

static int g_far_n;
static unsigned g_far_seg, g_far_off;
static uint16_t g_far_words[6];

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_disp++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    g_far_n++;
    g_far_seg = seg;
    g_far_off = off;
    for (int i = 0; i < 6; i++)
        g_far_words[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + 2 * i));
    cpu->sp = (uint16_t)(cpu->sp + 4);
    cpu->ax = 0xDEAD;
    cpu->es = 0xEEE1;
}

void fn_031FF(CPU *cpu)
{
    (void)cpu;
    g_chk++;
    cpu->ax = 0xBEEF;
    cpu->bx = 0x1111;
}

static uint32_t rng = 0x06A12u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}

#define SS_SEG 0x5000
#define SP_IN  0x2000
#define DS_SEG 0x3020

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip &&
           a->flags == b->flags && a->dir == b->dir && a->halted == b->halted;
}

static void plant(CPU *cpu, uint8_t *mem, uint16_t x, uint16_t y, uint16_t w, uint16_t saved,
                  uint8_t height, uint16_t mode, uint16_t lim, uint16_t buf,
                  uint16_t p428e, uint16_t p4290, uint8_t p4292,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ss = SS_SEG;
    cpu->ds = DS_SEG;
    cpu->sp = SP_IN;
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
    mem_write16(cpu, SS_SEG, SP_IN, ret_ip);
    mem_write16(cpu, SS_SEG, (uint16_t)(SP_IN + 2), ret_cs);
    mem_write16(cpu, DS_SEG, DG_CURSOR_X, x);
    mem_write16(cpu, DS_SEG, DG_CURSOR_Y, y);
    mem_write16(cpu, DS_SEG, DG_CURSOR_W, w);
    mem_write16(cpu, DS_SEG, DG_CURSOR_SAVED, saved);
    mem_write8(cpu, DS_SEG, DG_CURSOR_H, height);
    mem_write16(cpu, DS_SEG, 0xA27E, mode);
    mem_write16(cpu, DS_SEG, DG_STACK_LIM, lim);
    mem_write16(cpu, DS_SEG, 0x7B88, buf);
    mem_write16(cpu, DS_SEG, 0x428E, p428e);
    mem_write16(cpu, DS_SEG, 0x4290, p4290);
    mem_write8(cpu, DS_SEG, 0x4292, p4292);
    mem_write16(cpu, DS_SEG, 0xA248, 0x2480);
    mem_write16(cpu, DS_SEG, 0xA24A, 0x2481);
    mem_write16(cpu, DS_SEG, 0xA2C2, 0x2C20);
    mem_write16(cpu, DS_SEG, 0xA2C4, 0x2C21);
}

static void fail(const char *msg)
{
    if (g_failed < 8)
        fprintf(stderr, "FAIL %s\n", msg);
    g_failed++;
}

static uint16_t clipped_height(uint16_t y, uint8_t height)
{
    uint16_t sum = (uint16_t)(y + height);
    if ((int16_t)sum > 200)
        return (uint16_t)(0xC8 - y);
    return height;
}

static void check(uint8_t *m1, uint8_t *m2, uint16_t x, uint16_t y, uint16_t w,
                  uint16_t saved, uint8_t height, uint16_t mode, uint16_t lim,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    uint16_t buf = (uint16_t)(0xB000 ^ x);
    uint16_t p428e = (uint16_t)(0x428E ^ y);
    uint16_t p4290 = (uint16_t)(0x4290 ^ w);
    uint8_t p4292 = (uint8_t)(0x92 ^ height);
    CPU a, b;
    plant(&a, m1, x, y, w, saved, height, mode, lim, buf, p428e, p4290, p4292,
          flags, ret_ip, ret_cs);
    memcpy(m2, m1, MEM_SIZE);
    memcpy(&b, &a, sizeof b);
    b.mem = m2;

    uint16_t si = a.si, es = a.es;
    int taken = !(lim > (uint16_t)(SP_IN - 2));
    uint16_t clip = clipped_height(y, height);
    uint16_t want_ax = ((int16_t)(uint16_t)(y + height) > 200)
                           ? (uint16_t)(0xC8 - y)
                           : (uint16_t)(y + height);

    g_chk = 0;
    g_disp = 0;
    g_far_n = 0;
    fn_06A12_lifted(&a);
    int lchk = g_chk, ldisp = g_disp;
    unsigned lseg = g_disp_seg, loff = g_disp_off;
    int lfar = g_far_n;
    unsigned lfseg = g_far_seg, lfoff = g_far_off;
    uint16_t lwords[6];
    memcpy(lwords, g_far_words, sizeof lwords);

    g_chk = 0;
    g_disp = 0;
    g_far_n = 0;
    fn_06A12(&b);
    if (!same_cpu(&a, &b) || memcmp(m1, m2, MEM_SIZE) != 0)
        fail("cpu or memory");
    if (lchk != g_chk || ldisp != g_disp || lfar != g_far_n)
        fail("call counts");
    if (lfar && (lfseg != g_far_seg || lfoff != g_far_off ||
                 memcmp(lwords, g_far_words, sizeof lwords) != 0))
        fail("far args");
    if (ldisp && (lseg != g_disp_seg || loff != g_disp_off))
        fail("dispatch");

    if (g_chk != taken)
        fail("stack check");
    if (saved == 0) {
        if (g_far_n != 0) fail("blit when nothing saved");
        if (mem_read16(&b, DS_SEG, DG_CURSOR_SAVED) != 0) fail("saved flag");
        if (b.ax != want_ax) fail("ax on skip");
    } else {
        if (mem_read16(&b, DS_SEG, DG_CURSOR_SAVED) != 0) fail("saved not cleared");
        if (g_far_n != 1) fail("blit count");
        if (b.ax != 0xDEAD || b.es != 0xEEE1) fail("callee result");
        if (mode == 0) {
            if (g_far_seg != 0x2481 || g_far_off != 0x2480) fail("mode0 slot");
            uint16_t expect[6] = {x, y, w, clip, p428e, p4290};
            if (memcmp(g_far_words, expect, sizeof expect) != 0) fail("mode0 args");
        } else {
            if (g_far_seg != 0x2C21 || g_far_off != 0x2C20) fail("modex slot");
            uint16_t expect[6] = {p4292, x, y, (uint16_t)(w + 3), clip, buf};
            if (memcmp(g_far_words, expect, sizeof expect) != 0) fail("modex args");
        }
    }
    if (!taken) {
        if (b.si != si) fail("si");
        if (b.sp != (uint16_t)(SP_IN + 4)) fail("sp");
        if (b.cs != SEG_0693) fail("cs");
        if (saved == 0 && b.es != es) fail("es");
        int want_disp = ret_ip != 0 && ret_ip != 0xFFFF;
        if (g_disp != want_disp) fail("retf");
        if (want_disp && (g_disp_seg != ret_cs || g_disp_off != ret_ip))
            fail("retf target");
    }
}

int main(void)
{
    uint8_t *m1 = calloc(1, MEM_SIZE);
    uint8_t *m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) { perror("calloc"); return 1; }

    static const uint8_t hs[] = {0, 1, 16, 0xC8, 0xFF};
    static const uint16_t ys[] = {0, 1, 0xC7, 0xC8, 0xC9, 0x64, 0xFFFF, 0x7FFF};
    static const uint16_t sav[] = {0, 1, 2, 0x8000};
    static const uint16_t modes[] = {0, 1};
    static const uint16_t lims[] = {0xFFFF, 0};
    static const uint16_t rets[] = {0xFFFF, 0, 0x1234};
    long cases = 0;

    for (size_t ih = 0; ih < sizeof hs; ih++)
        for (size_t iy = 0; iy < sizeof ys / sizeof ys[0]; iy++)
            for (size_t is = 0; is < sizeof sav / sizeof sav[0]; is++)
                for (size_t im = 0; im < sizeof modes / sizeof modes[0]; im++)
                    for (size_t il = 0; il < sizeof lims / sizeof lims[0]; il++)
                        for (size_t ir = 0; ir < sizeof rets / sizeof rets[0]; ir++) {
                            check(m1, m2, (uint16_t)(0x10 + iy), ys[iy],
                                  (uint16_t)(0x20 + ih), sav[is], hs[ih], modes[im],
                                  lims[il], (ir & 1) ? FLAG_DF : 0, rets[ir], 0x1111);
                            cases++;
                        }
    for (int n = 0; n < 400; n++) {
        check(m1, m2, rnd16(), rnd16(), rnd16(), rnd16(), (uint8_t)rnd16(),
              (uint16_t)(rnd16() & 1), rnd16() > 0x8000 ? 0xFFFF : 0, rnd16(),
              rnd16(), rnd16());
        cases++;
    }

    free(m1);
    free(m2);
    if (g_failed) {
        fprintf(stderr, "fn_06A12: %d checks failed\n", g_failed);
        return 1;
    }
    printf("fn_06A12: ok, %ld cases, lifted and clean agree\n", cases);
    return 0;
}
