/*
 * Fidelity test for fn_09283. The lifted body is renamed fn_09283_lifted.
 * Full CPU (except the mem pointer), full memory, the port log, and the
 * retf dispatch are compared. An independent check covers the packed
 * source at segment 0xA000, the strided destination, the mask 0xFC, the
 * following OR 1, and the map-mask word 0x0F02. 0xA000, the stride, and
 * those port words were not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_09283_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09283");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov si, word ss:[bp+0x10] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    { uint8_t _r = cpu->al | 0x1; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x1 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    flags_logic16(cpu, cpu->ax & 0x3);       /* test ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_09283_00005D;   /* je 0x005D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
L_fn_09283_00005D:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bp = (uint16_t)(cpu->ax);           /* mov bp, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->bp)); /* sub ax, bp */
L_fn_09283_000066:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09283_000066;  /* jne 0x0066 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


static int g_case;

static void die(const char *msg)
{
    fprintf(stderr, "case %d: %s\n", g_case, msg);
    exit(1);
}

enum { EV_MAX = 8 };

typedef struct {
    char kind;
    uint16_t port;
    uint16_t val;
} Ev;

static Ev g_log[EV_MAX];
static int g_nlog;
static uint8_t g_in;
static int g_dispatches;
static uint16_t g_disp_cs, g_disp_ip;

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    (void)cpu;
    if (g_nlog >= EV_MAX)
        die("log");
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
    uint16_t window, x, y, width, rows, src, stride;
    uint16_t seg0, seg1, seg2;
    uint8_t gc;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, FILL = 0x5000 };

static void observe_reset(void)
{
    g_nlog = 0;
    g_dispatches = 0;
    g_disp_cs = 0;
    g_disp_ip = 0;
    memset(g_log, 0, sizeof g_log);
}

static uint8_t pattern(uint16_t seg, uint16_t off)
{
    if (off >= FILL)
        return 0x5A;
    return (uint8_t)(off + (seg >> 8));
}

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    int off;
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
    cpu->ip = 0x00B3; /* 091D:00B3 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, SEG_091D, 0x2C, c->stride);
    mem_write16(cpu, SEG_091D, 0x2E, c->seg0);
    mem_write16(cpu, SEG_091D, 0x30, c->seg1);
    mem_write16(cpu, SEG_091D, 0x32, c->seg2);
    for (off = 0; off < FILL; off++)
        mem_write8(cpu, 0xA000, (uint16_t)off, pattern(0xA000, (uint16_t)off));
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->window);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->width);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->rows);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 14), c->src);
    g_in = c->gc;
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

static uint16_t byte_count(uint16_t width)
{
    if (width & 3)
        width = (uint16_t)(width + 4);
    return (uint16_t)(width >> 2);
}

static void expect_ports(const Case *c)
{
    uint8_t masked = (uint8_t)((c->gc & 0xFC) | 0x1);
    if (g_nlog != 4)
        die("port count");
    if (g_log[0].kind != 'T' || g_log[0].port != 0x3C4 || g_log[0].val != 0x0F02)
        die("map mask");
    if (g_log[1].kind != 'W' || g_log[1].port != 0x3CE || g_log[1].val != 5)
        die("gc index");
    if (g_log[2].kind != 'R' || g_log[2].port != 0x3CF || g_log[2].val != c->gc)
        die("gc read");
    if (g_log[3].kind != 'W' || g_log[3].port != 0x3CF || g_log[3].val != masked)
        die("gc write");
}

static void check(const Case *c, CPU *cpu)
{
    uint16_t seg = window_seg(c);
    uint16_t bytes = byte_count(c->width);
    uint16_t origin = (uint16_t)((uint16_t)(c->y * c->stride) + (c->x >> 2));
    uint16_t gap = (uint16_t)(c->stride - bytes);
    uint16_t si = c->src;
    uint16_t di = origin;
    uint16_t left = c->rows;
    int step = (c->entry_flags & FLAG_DF) ? -1 : 1;
    uint16_t n;
    if (cpu->cs != SEG_091D)
        die("cs");
    if (cpu->ax != gap || cpu->bx != 0 || cpu->cx != 0 || cpu->dx != origin)
        die("ax/bx/cx/dx");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || cpu->ip != 0x00B3)
        die("sp/ip");
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
    expect_ports(c);
    /* A stride shorter than the row wraps the destination onto itself.
     * The last write at an offset is the one that remains. */
    {
        static uint8_t seen[65536];
        static uint8_t expb[65536];
        unsigned off;
        memset(seen, 0, sizeof seen);
        do {
            for (n = 0; n < bytes; n++) {
                expb[di] = pattern(0xA000, si);
                seen[di] = 1;
                si = (uint16_t)(si + step);
                di = (uint16_t)(di + step);
            }
            di = (uint16_t)(di + gap);
            left--;
        } while (left != 0);
        for (off = 0; off < 65536; off++) {
            if (seen[off] && mem_read8(cpu, seg, (uint16_t)off) != expb[off])
                die("copy");
        }
    }
    if (c->ret_ip != 0 && c->ret_ip != 0xFFFF) {
        if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip)
            die("live retf");
    } else if (g_dispatches != 0) {
        die("unexpected dispatch");
    }
}

static int same_cpu(const CPU *a, const CPU *b)
{
    CPU ca = *a;
    CPU cb = *b;
    ca.mem = NULL;
    cb.mem = NULL;
    return memcmp(&ca, &cb, sizeof ca) == 0;
}

enum { MAX_CASES = 2000 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.window = 0;
    c.x = 4;
    c.y = 1;
    c.width = 5;
    c.rows = 1;
    c.src = 0x100;
    c.stride = 0x50;
    c.seg0 = 0xB800;
    c.seg1 = 0xC000;
    c.seg2 = 0xC800;
    c.gc = 0xFF;
    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.ret_cs = 0x091D;
    c.ax = 0x1111;
    c.bx = 0x2222;
    c.cx = 0x3333;
    c.dx = 0x4444;
    c.si = 0x5555;
    c.di = 0x6666;
    c.bp = 0x7777;
    c.es = 0x8888;
    c.ds = 0x9999;
    return c;
}

static void add(Case c)
{
    if (g_ncases >= MAX_CASES)
        die("too many cases");
    g_cases[g_ncases++] = c;
}

int main(void)
{
    static const uint16_t widths[] = {0, 1, 4, 5};
    static const uint16_t xs[] = {0, 1, 0xFFFF};
    static const uint16_t ys[] = {0, 2};
    static const uint16_t strides[] = {0, 0x50};
    static const uint16_t windows[] = {0, 1, 2};
    static const uint16_t rows[] = {1, 2};
    static const uint8_t gcs[] = {0x00, 0xFF, 0x03};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b;
    int wi, xi, yi, si, wini, ri, gi, fi, n;
    Case extra;

    if (!mem_a || !mem_b)
        die("alloc");

    for (wi = 0; wi < 4; wi++)
    for (xi = 0; xi < 3; xi++)
    for (yi = 0; yi < 2; yi++)
    for (si = 0; si < 2; si++)
    for (wini = 0; wini < 3; wini++)
    for (ri = 0; ri < 2; ri++)
    for (gi = 0; gi < 3; gi++)
    for (fi = 0; fi < 2; fi++) {
        Case c = base();
        c.width = widths[wi];
        c.x = xs[xi];
        c.y = ys[yi];
        c.stride = strides[si];
        c.window = windows[wini];
        c.rows = rows[ri];
        c.gc = gcs[gi];
        c.entry_flags = flagw[fi];
        add(c);
    }

    extra = base();
    extra.rows = 0;
    extra.width = 0;
    extra.stride = 0;
    extra.x = 0;
    extra.y = 0;
    add(extra);

    extra = base();
    extra.width = 2;
    add(extra);
    extra = base();
    extra.width = 3;
    add(extra);
    extra = base();
    extra.width = 0xFFFF;
    extra.x = 0;
    extra.y = 0;
    extra.stride = 4;
    add(extra);
    extra = base();
    extra.window = 0x8000;
    add(extra);
    extra = base();
    extra.src = 0xFFFF;
    extra.width = 1;
    extra.entry_flags = FLAG_DF;
    extra.rows = 1;
    add(extra);
    extra = base();
    extra.ret_ip = 0x1234;
    extra.ret_cs = 0x5678;
    add(extra);
    extra = base();
    extra.ret_ip = 0;
    extra.ret_cs = 0x5678;
    add(extra);
    extra = base();
    extra.gc = 0x0B;
    extra.entry_flags = 0x0CD5;
    add(extra);

    for (n = 0; n < g_ncases; n++) {
        const Case *c = &g_cases[n];
        Ev first[EV_MAX];
        int first_n, first_d;
        uint16_t first_cs, first_ip;
        size_t i;

        g_case = n;
        plant(&cpu_a, mem_a, c);
        observe_reset();
        fn_09283_lifted(&cpu_a);
        check(c, &cpu_a);
        memcpy(first, g_log, sizeof first);
        first_n = g_nlog;
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_09283(&cpu_b);
        check(c, &cpu_b);
        if (g_nlog != first_n || g_dispatches != first_d ||
            g_disp_cs != first_cs || g_disp_ip != first_ip ||
            memcmp(first, g_log, sizeof g_log) != 0)
            die("log mismatch");
        if (!same_cpu(&cpu_a, &cpu_b))
            die("cpu mismatch");
        if (memcmp(mem_a, mem_b, MEM_SIZE) != 0) {
            for (i = 0; i < MEM_SIZE; i++) {
                if (mem_a[i] != mem_b[i]) {
                    fprintf(stderr, "case %d: mem 0x%zx %02x vs %02x\n",
                        g_case, i, mem_a[i], mem_b[i]);
                    exit(1);
                }
            }
        }
    }

    printf("%d cases\n", g_ncases);
    free(mem_a);
    free(mem_b);
    return 0;
}
