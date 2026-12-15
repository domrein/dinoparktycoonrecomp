/*
 * Fidelity test for fn_096C6. The lifted body is renamed fn_096C6_lifted.
 * Full CPU (except the mem pointer), full memory, the port log, and the
 * retf dispatch are compared. An independent check covers the inclusive
 * span, the mask 0xFC, and the map-mask and bit-mask words. 0x3CE, 0x3C4,
 * the masks, and the stride are not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_096C6_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_096C6");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_l(cpu)) goto L_fn_096C6_00002A;   /* jl 0x002A */
    goto L_fn_096C6_00002C;                  /* jmp 0x002C */
    /* nop */                                /* nop */
L_fn_096C6_00002A:;
    { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
L_fn_096C6_00002C:;
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->bx)); /* sub cx, bx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->ax = (uint16_t)(0xFF08);            /* mov ax, 0xFF08 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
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

enum { EV_MAX = 8 };

typedef struct {
    char kind;
    uint16_t port;
    uint16_t val;
} Ev;

static Ev g_log[EV_MAX];
static int g_nlog;
static uint8_t g_in;
static int g_in_used;

static void die(const char *msg)
{
    fprintf(stderr, "case %d: %s\n", g_case, msg);
    exit(1);
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    (void)cpu;
    if (g_in_used)
        die("extra port read");
    if (g_nlog >= EV_MAX)
        die("log");
    g_in_used = 1;
    g_log[g_nlog++] = (Ev){ 'R', port, g_in };
    return g_in;
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val)
{
    (void)cpu;
    if (g_nlog >= EV_MAX)
        die("log");
    g_log[g_nlog++] = (Ev){ 'W', port, val };
}

void port_out16(CPU *cpu, uint16_t port, uint16_t val)
{
    (void)cpu;
    if (g_nlog >= EV_MAX)
        die("log");
    g_log[g_nlog++] = (Ev){ 'T', port, val };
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
    uint16_t window, row_a, row_b, stride;
    uint16_t seg0, seg1, seg2;
    uint8_t gc;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000 };

static void span_of(const Case *c, uint16_t *start, uint16_t *count)
{
    uint16_t lo = c->row_a;
    uint16_t hi = c->row_b;
    if ((int16_t)hi < (int16_t)lo) {
        uint16_t t = lo;
        lo = hi;
        hi = t;
    }
    *start = lo;
    *count = (uint16_t)((uint16_t)(hi - lo) + 1);
    *count = (uint16_t)((uint32_t)c->stride * *count);
}

static uint16_t window_seg(const Case *c)
{
    uint16_t index = (uint16_t)(c->window << 1);
    if (index == 0)
        return c->seg0;
    if (index == 2)
        return c->seg1;
    if (index == 4)
        return c->seg2;
    return 0x5A5A;
}

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x5A, MEM_SIZE);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ax = c->ax;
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
    cpu->ip = 0x04F6; /* 091D:04F6 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, SEG_091D, 0x2C, c->stride);
    mem_write16(cpu, SEG_091D, 0x2E, c->seg0);
    mem_write16(cpu, SEG_091D, 0x30, c->seg1);
    mem_write16(cpu, SEG_091D, 0x32, c->seg2);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->window);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->row_a);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->row_b);
}

static int cpu_same(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx
        && a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp
        && a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss
        && a->fs == b->fs && a->gs == b->gs && a->ip == b->ip
        && a->flags == b->flags && a->dir == b->dir && a->halted == b->halted;
}

static void cpu_diff(const CPU *a, const CPU *b)
{
    if (a->ax != b->ax) fprintf(stderr, "  ax %04x %04x\n", a->ax, b->ax);
    if (a->bx != b->bx) fprintf(stderr, "  bx %04x %04x\n", a->bx, b->bx);
    if (a->cx != b->cx) fprintf(stderr, "  cx %04x %04x\n", a->cx, b->cx);
    if (a->dx != b->dx) fprintf(stderr, "  dx %04x %04x\n", a->dx, b->dx);
    if (a->si != b->si) fprintf(stderr, "  si %04x %04x\n", a->si, b->si);
    if (a->di != b->di) fprintf(stderr, "  di %04x %04x\n", a->di, b->di);
    if (a->sp != b->sp) fprintf(stderr, "  sp %04x %04x\n", a->sp, b->sp);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static int log_same(const Ev *a, int na, const Ev *b, int nb)
{
    int i;
    if (na != nb)
        return 0;
    for (i = 0; i < na; i++) {
        if (a[i].kind != b[i].kind || a[i].port != b[i].port || a[i].val != b[i].val)
            return 0;
    }
    return 1;
}

static void expect_independent(CPU *cpu, const uint8_t *mem, const Case *c)
{
    uint16_t start, count, di, n;
    uint16_t seg = window_seg(c);
    int step = (c->entry_flags & FLAG_DF) ? -1 : 1;

    span_of(c, &start, &count);
    di = (uint16_t)((uint32_t)c->stride * start);
    for (n = count; n != 0; n--) {
        if (mem_read8(cpu, seg, di) != 0)
            die("clear");
        di = (uint16_t)(di + step);
    }
    if (mem[0] != 0x5A)
        die("untouched");
    if (cpu->ax != 0 || cpu->cx != 0 || cpu->dx != 0x3CE || cpu->bx != start)
        die("AX/BX/CX/DX");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->cs != SEG_091D)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4))
        die("sp");
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
    if (g_nlog != 5)
        die("ports");
    if (g_log[0].kind != 'W' || g_log[0].port != 0x3CE || g_log[0].val != 5)
        die("index 5");
    if (g_log[1].kind != 'R' || g_log[1].port != 0x3CF || g_log[1].val != c->gc)
        die("read mode");
    if (g_log[2].kind != 'W' || g_log[2].port != 0x3CF ||
        g_log[2].val != (uint8_t)(c->gc & 0xFC))
        die("mask");
    if (g_log[3].kind != 'T' || g_log[3].port != 0x3C4 || g_log[3].val != 0x0F02)
        die("map mask");
    if (g_log[4].kind != 'T' || g_log[4].port != 0x3CE || g_log[4].val != 0xFF08)
        die("bit mask");
    if (c->ret_ip == 0 || c->ret_ip == 0xFFFF) {
        if (g_dispatches != 0)
            die("dispatch");
    } else if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip) {
        die("dispatch target");
    }
}

static void check(const Case *c)
{
    uint8_t *mem_l = calloc(1, MEM_SIZE);
    uint8_t *mem_c = calloc(1, MEM_SIZE);
    CPU lifted, cleaned;
    Ev log_l[EV_MAX];
    int n_l, disp_l;
    uint16_t cs_l, ip_l;
    size_t i;

    if (!mem_l || !mem_c)
        die("oom");
    g_case++;

    plant(&lifted, mem_l, c);
    g_nlog = 0;
    g_in = c->gc;
    g_in_used = 0;
    g_dispatches = 0;
    fn_096C6_lifted(&lifted);
    n_l = g_nlog;
    memcpy(log_l, g_log, sizeof log_l);
    disp_l = g_dispatches;
    cs_l = g_disp_cs;
    ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_nlog = 0;
    g_in = c->gc;
    g_in_used = 0;
    g_dispatches = 0;
    fn_096C6(&cleaned);

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d win=%u a=%u b=%u stride=%04x\n",
            g_case, c->window, c->row_a, c->row_b, c->stride);
        cpu_diff(&lifted, &cleaned);
        die("cpu");
    }
    if (!log_same(log_l, n_l, g_log, g_nlog) || disp_l != g_dispatches ||
        g_disp_cs != cs_l || g_disp_ip != ip_l)
        die("ports or dispatch");
    for (i = 0; i < MEM_SIZE; i++) {
        if (mem_l[i] != mem_c[i]) {
            fprintf(stderr, "case %d mem %zx: %02x %02x\n", g_case, i, mem_l[i], mem_c[i]);
            die("memory");
        }
    }
    expect_independent(&cleaned, mem_c, c);
    free(mem_l);
    free(mem_c);
}

static Case base_case(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.stride = 0x50;
    c.row_a = 1;
    c.row_b = 3;
    c.window = 0;
    c.seg0 = 0xB800;
    c.seg1 = 0xC000;
    c.seg2 = 0xC800;
    c.gc = 0xFF;
    c.entry_flags = (uint16_t)(FLAG_CF | FLAG_IF);
    c.ret_ip = 0xFFFF;
    c.ret_cs = 0x5555;
    c.ax = 0x1111;
    c.bx = 0xBEEF;
    c.cx = 0xAB00;
    c.dx = 0xD00D;
    c.si = 0x1111;
    c.di = 0x2222;
    c.bp = 0x3333;
    c.es = 0x4444;
    c.ds = 0x5555;
    return c;
}

int main(void)
{
    static const uint16_t strides[] = { 0, 1, 4, 0x50, 0x140 };
    static const uint16_t row_a[] = { 0, 0, 2, 1, 0xFFFF, 3 };
    static const uint16_t row_b[] = { 0, 1, 0, 4, 1, 3 };
    static const uint16_t windows[] = { 0, 1, 2 };
    static const uint8_t gcs[] = { 0x00, 0xFF, 0x03, 0x0B };
    static const uint16_t flag_sets[] = {
        FLAG_CF | FLAG_IF,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    Case c;
    unsigned si, ri, wi, gi, fi;
    int n;

    for (si = 0; si < 5; si++) {
        for (ri = 0; ri < 6; ri++) {
            for (wi = 0; wi < 3; wi++) {
                for (gi = 0; gi < 4; gi++) {
                    for (fi = 0; fi < 2; fi++) {
                        c = base_case();
                        c.stride = strides[si];
                        c.row_a = row_a[ri];
                        c.row_b = row_b[ri];
                        c.window = windows[wi];
                        c.gc = gcs[gi];
                        c.entry_flags = flag_sets[fi];
                        check(&c);
                    }
                }
            }
        }
    }

    c = base_case();
    c.row_a = 0x8000;
    c.row_b = 0x7FFF;
    c.stride = 0x50;
    c.ret_ip = 0;
    c.ret_cs = SEG_091D;
    check(&c);

    c.ret_ip = 0x1234;
    c.row_a = 0;
    c.row_b = 0;
    c.stride = 4;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.gc = 0x01;
    c.window = 2;
    c.row_a = 4;
    c.row_b = 1;
    check(&c);

    c = base_case();
    c.window = 0x8000;
    c.row_a = 0;
    c.row_b = 1;
    c.stride = 1;
    check(&c);

    for (n = 0; n < 16; n++) {
        c = base_case();
        c.stride = (uint16_t)(1 + (n & 3));
        c.row_a = (uint16_t)(n & 3);
        c.row_b = (uint16_t)((n >> 2) & 3);
        c.window = (uint16_t)(n % 3);
        c.gc = (uint8_t)(0x20 + n);
        c.entry_flags = (uint16_t)(n * 0x111);
        check(&c);
    }

    printf("fn_096C6_test: %d cases\n", g_case);
    return 0;
}
