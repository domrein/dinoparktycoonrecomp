/*
 * Fidelity test for fn_0A4C0. The lifted body is renamed fn_0A4C0_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the screen stride 0x140, the
 * bitmap width step, and the exit registers.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0A4C0_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A4C0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_0A4C0_00001A;   /* jb 0x001A */
    { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->di); cpu->di = (uint16_t)(_t); } /* xchg bx, di */
L_fn_0A4C0_00001A:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_0A4C0_00007C;   /* je 0x007C */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->bx)); /* mov word cs:[0x1C], bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0A4C0_000040;  /* jne 0x0040 */
    goto L_fn_0A4C0_000048;                  /* jmp 0x0048 */
    /* nop */                                /* nop */
L_fn_0A4C0_000040:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_0A4C0_000048:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
L_fn_0A4C0_000071:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0A4C0_000071; /* loop 0x0071 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0A4C0_00007C:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->bx = (uint16_t)(0x13F);             /* mov bx, 0x13F */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
L_fn_0A4C0_000096:;
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0A4C0_000096; /* loop 0x0096 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static int g_case;
static int g_dispatches;
static uint16_t g_disp_cs, g_disp_ip;

static void die(const char *msg)
{
    fprintf(stderr, "case %d: %s\n", g_case, msg);
    exit(1);
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatches++;
    g_disp_cs = (uint16_t)seg;
    g_disp_ip = (uint16_t)off;
    return 1;
}

typedef struct {
    int screen;
    uint16_t y0, y1, x, color;
    uint16_t far_off, far_seg, width;
    uint16_t window;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t si, di, bp, ds, es, bx, cx, dx;
} Case;

enum { ENTRY_SP = 0x3000, ENTRY_SS = 0x5000 };

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x3C, MEM_SIZE);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ax = 0x1111;
    cpu->bx = c->bx;
    cpu->cx = c->cx;
    cpu->dx = c->dx;
    cpu->si = c->si;
    cpu->di = c->di;
    cpu->bp = c->bp;
    cpu->ds = c->ds;
    cpu->es = c->es;
    cpu->ss = ENTRY_SS;
    cpu->sp = ENTRY_SP;
    cpu->cs = 0x2222;
    cpu->ip = 0xA4C0;
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, SEG_091D, 0x1C, 0x5555);
    mem_write16(cpu, SEG_091D, 0x2E, c->window);
    if (!c->screen)
        mem_write16(cpu, c->far_seg, c->far_off, c->width);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->far_off);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->screen ? 0 : c->far_seg);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 0xA), c->y0);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 0xC), c->y1);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 0xE), c->color);
}

static int cpu_same(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx
        && a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp
        && a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss
        && a->fs == b->fs && a->gs == b->gs && a->ip == b->ip
        && a->flags == b->flags && a->dir == b->dir && a->halted == b->halted;
}

static void expect_flags(CPU *cpu, uint16_t entry_flags, uint16_t di_before, uint16_t step)
{
    CPU scratch;
    memset(&scratch, 0, sizeof scratch);
    scratch.flags = entry_flags;
    flags_add16(&scratch, di_before, step);
    if (cpu->flags != scratch.flags)
        die("flags");
}

static void expect_pixels(CPU *cpu, uint16_t es, uint16_t start, uint32_t iters,
                          uint16_t net, uint8_t al)
{
    uint32_t i;
    for (i = 0; i < iters; i++) {
        uint16_t off = (uint16_t)(start + i * net);
        if (mem_read8(cpu, es, off) != al)
            die("pixel");
    }
}

static void expect_independent(CPU *cpu, const Case *c)
{
    int df_set = (c->entry_flags & FLAG_DF) != 0;
    int dir = df_set ? -1 : 1;
    uint16_t y_lo = c->y0 < c->y1 ? c->y0 : c->y1;
    uint16_t y_hi = c->y0 < c->y1 ? c->y1 : c->y0;
    uint16_t span = (uint16_t)(y_hi - y_lo + 1);
    uint32_t iters = span == 0 ? 65536u : span;
    uint16_t step, start, es, net, di_before;

    if (cpu->ax != c->color || cpu->cx != 0)
        die("AX/CX");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("SI/DI/BP");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->cs != SEG_091D || cpu->sp != (uint16_t)(ENTRY_SP + 4))
        die("CS/SP");
    if (((cpu->flags & FLAG_DF) != 0) != df_set)
        die("DF");
    if (mem_read16(cpu, SEG_091D, 0x2E) != c->window)
        die("window slot");

    if (c->screen) {
        uint32_t prod = (uint32_t)y_lo * 0x140u;
        step = 0x13F;
        start = (uint16_t)((uint16_t)prod + c->x);
        es = c->window;
        if (cpu->bx != 0x13F)
            die("screen BX");
        if (cpu->dx != (uint16_t)(prod >> 16))
            die("screen DX");
        if (mem_read16(cpu, SEG_091D, 0x1C) != 0x5555)
            die("screen wrote cs:[0x1C]");
    } else {
        uint32_t prod = (uint32_t)c->y0 * c->width;
        uint16_t prod_low = (uint16_t)prod;
        step = (uint16_t)(c->width - 1);
        es = c->far_seg;
        if ((prod >> 16) != 0)
            es = (uint16_t)(es + 0x1000);
        es = (uint16_t)(es + ((prod_low & 0xFFF0u) >> 4));
        start = (uint16_t)((prod_low & 0xF) + (uint16_t)(c->x + c->far_off + 4));
        if (cpu->bx != (uint16_t)(c->x + c->far_off + 4))
            die("bitmap BX");
        if (cpu->dx != step)
            die("bitmap DX");
        if (mem_read16(cpu, SEG_091D, 0x1C) != span)
            die("cs:[0x1C]");
    }

    net = (uint16_t)(step + dir);
    di_before = (uint16_t)((uint16_t)(start + (iters - 1) * net) + dir);
    expect_pixels(cpu, es, start, iters, net, (uint8_t)c->color);
    expect_flags(cpu, c->entry_flags, di_before, step);

    if (c->ret_ip == 0 || c->ret_ip == 0xFFFF) {
        if (g_dispatches != 0)
            die("unexpected dispatch");
    } else if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip) {
        die("dispatch");
    }
}

static void run_case(const Case *c, uint8_t *mem_a, uint8_t *mem_b)
{
    CPU lifted, cleaned;
    int dispatches;
    uint16_t disp_cs, disp_ip;

    plant(&lifted, mem_a, c);
    g_dispatches = 0;
    fn_0A4C0_lifted(&lifted);
    dispatches = g_dispatches;
    disp_cs = g_disp_cs;
    disp_ip = g_disp_ip;

    plant(&cleaned, mem_b, c);
    g_dispatches = 0;
    fn_0A4C0(&cleaned);

    if (!cpu_same(&lifted, &cleaned))
        die("cpu mismatch");
    if (memcmp(mem_a, mem_b, MEM_SIZE) != 0)
        die("memory mismatch");
    if (g_dispatches != dispatches || g_disp_cs != disp_cs || g_disp_ip != disp_ip)
        die("dispatch mismatch");
    expect_independent(&cleaned, c);
}

static uint32_t rng_state = 0x0A4C0u;

static uint16_t rnd(void)
{
    rng_state = rng_state * 1664525u + 1013904223u;
    return (uint16_t)(rng_state >> 16);
}

int main(void)
{
    static const uint16_t pairs[][2] = {
        {0, 0}, {0, 3}, {5, 1}, {0x100, 0x100}, {0xFFFE, 0xFFFF}
    };
    static const uint16_t xs[] = {0, 1, 0x13F, 0xFFF0};
    static const uint16_t colors[] = {0x0000, 0x00A5, 0x12FF};
    static const uint16_t windows[] = {0xA000, 0xB000};
    static const uint16_t flag_bits[] = {0, FLAG_IF | FLAG_TF | FLAG_CF | FLAG_OF};
    static const uint16_t rets[] = {0xFFFF, 0x1234};
    static const uint16_t widths[] = {0, 1, 4, 0x10, 0x140, 0x200};
    static const uint16_t bpairs[][2] = {
        {0, 0}, {0, 2}, {4, 1}, {0x80, 0x10}
    };
    static const uint16_t bxs[] = {0, 3};
    static const uint16_t offs[] = {0, 0x20};
    static const uint16_t bcolors[] = {0x007F, 0xBEEF};
    uint8_t *mem_a = calloc(MEM_SIZE, 1);
    uint8_t *mem_b = calloc(MEM_SIZE, 1);
    int n = 0;
    int p, xi, ci, wi, fi, di, ri;
    Case cs;

    if (!mem_a || !mem_b)
        die("calloc");
    memset(&cs, 0, sizeof cs);
    cs.ret_cs = 0xBEEF;
    cs.si = 0x0101;
    cs.di = 0x0202;
    cs.bp = 0x0303;
    cs.ds = 0x0404;
    cs.es = 0x0505;
    cs.bx = 0x0606;
    cs.cx = 0x0707;
    cs.dx = 0x0808;
    cs.far_seg = 0x7000;

    cs.screen = 1;
    for (p = 0; p < 5; p++) {
        for (xi = 0; xi < 4; xi++) {
            for (ci = 0; ci < 3; ci++) {
                for (wi = 0; wi < 2; wi++) {
                    for (fi = 0; fi < 2; fi++) {
                        for (di = 0; di < 2; di++) {
                            for (ri = 0; ri < 2; ri++) {
                                cs.y0 = pairs[p][0];
                                cs.y1 = pairs[p][1];
                                cs.x = xs[xi];
                                cs.color = colors[ci];
                                cs.window = windows[wi];
                                cs.entry_flags = (uint16_t)(flag_bits[fi] | (di ? FLAG_DF : 0));
                                cs.ret_ip = rets[ri];
                                g_case = n;
                                run_case(&cs, mem_a, mem_b);
                                n++;
                            }
                        }
                    }
                }
            }
        }
    }

    /* Length wraps to 0, so loop runs 65536 times. One case. */
    cs.y0 = 0;
    cs.y1 = 0xFFFF;
    cs.x = 0;
    cs.color = 0x0001;
    cs.window = 0xA000;
    cs.entry_flags = 0;
    cs.ret_ip = 0xFFFF;
    g_case = n;
    run_case(&cs, mem_a, mem_b);
    n++;

    cs.screen = 0;
    for (p = 0; p < 4; p++) {
        for (wi = 0; wi < 6; wi++) {
            for (xi = 0; xi < 2; xi++) {
                for (ci = 0; ci < 2; ci++) {
                    for (fi = 0; fi < 2; fi++) {
                        for (di = 0; di < 2; di++) {
                            for (ri = 0; ri < 2; ri++) {
                                cs.y0 = bpairs[p][0];
                                cs.y1 = bpairs[p][1];
                                cs.width = widths[wi];
                                cs.x = bxs[xi];
                                cs.far_off = offs[ci];
                                cs.color = bcolors[di];
                                cs.window = 0xA000;
                                cs.entry_flags = (uint16_t)(flag_bits[fi] | (ri ? FLAG_DF : 0));
                                cs.ret_ip = rets[fi];
                                g_case = n;
                                run_case(&cs, mem_a, mem_b);
                                n++;
                            }
                        }
                    }
                }
            }
        }
    }

    for (ri = 0; ri < 32; ri++) {
        static const uint16_t ips[] = {0, 0xFFFF, 0x0100, 0x2222};
        cs.screen = rnd() & 1;
        cs.y0 = rnd();
        cs.y1 = (uint16_t)(cs.y0 + (rnd() & 7));
        cs.x = rnd();
        cs.color = rnd();
        cs.far_off = (uint16_t)(rnd() & 0x7F);
        cs.far_seg = 0x7000;
        cs.width = (uint16_t)(rnd() & 0x1F);
        cs.window = (rnd() & 1) ? 0xA000 : 0xB000;
        cs.entry_flags = rnd();
        cs.ret_ip = ips[rnd() & 3];
        cs.ret_cs = rnd();
        cs.si = rnd();
        cs.di = rnd();
        cs.bp = rnd();
        cs.ds = rnd();
        cs.es = rnd();
        cs.bx = rnd();
        cs.cx = rnd();
        cs.dx = rnd();
        g_case = n;
        run_case(&cs, mem_a, mem_b);
        n++;
    }

    printf("fn_0A4C0_test: %d cases\n", n);
    free(mem_a);
    free(mem_b);
    return 0;
}
