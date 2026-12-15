/*
 * Fidelity test for fn_0A2D2. The lifted body is renamed fn_0A2D2_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the bitmap stride, the 4-byte
 * header skip, the paragraph normalize, and the words written in segment
 * 0xA000. The row offset is y shifted left six times, plus y with its
 * bytes swapped, plus x. That equals y * 0x140 when y is below 256.
 * 0x140 and 0xA000 were not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0A2D2_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A2D2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov cx, word ds:[si] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov bx, word ss:[bp+0x10] */
    { uint8_t _t = cpu->bl; cpu->bl = (uint8_t)(cpu->bh); cpu->bh = (uint8_t)(_t); } /* xchg bl, bh */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov bp, word ss:[bp+0x12] */
    cpu->dx = (uint16_t)(0x140);             /* mov dx, 0x140 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->bp)); /* sub dx, bp */
    cpu->bx = (uint16_t)(cpu->cx);           /* mov bx, cx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->bp)); /* sub bx, bp */
    { uint16_t _v = cpu->bp; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bp = (uint16_t)(_r); } } /* shr bp, 0x1 */
L_fn_0A2D2_000069:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0A2D2_000069;  /* jne 0x0069 */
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

static int g_dispatches;
static uint16_t g_disp_cs, g_disp_ip;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatches++;
    g_disp_cs = (uint16_t)seg;
    g_disp_ip = (uint16_t)off;
    return 1;
}

typedef struct {
    uint16_t src_off, src_seg, src_x, src_y, x, y, width, rows, stride;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000 };
enum { SRC_LO = 0x70000u, SRC_HI = 0x82000u };

static void observe_reset(void)
{
    g_dispatches = 0;
    g_disp_cs = 0;
    g_disp_ip = 0;
}

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    uint32_t addr;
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
    cpu->ip = 0x1102; /* 091D:1102 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    for (addr = SRC_LO; addr < SRC_HI; addr++)
        mem[addr] = (uint8_t)addr;
    mem_write16(cpu, c->src_seg, c->src_off, c->stride);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->src_off);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->src_seg);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->src_x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->src_y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 14), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 16), c->width);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 18), c->rows);
}

static void check(const Case *c, CPU *cpu)
{
    uint16_t ds = c->src_seg;
    uint16_t si = c->src_off;
    uint16_t stride = mem_read16(cpu, c->src_seg, c->src_off);
    uint16_t ax = (uint16_t)(c->src_y * stride);
    uint16_t words, src_gap, dest_gap, di, left, n;
    int step;
    static uint8_t seen[0x10002];
    static uint8_t expb[0x10002];
    unsigned rel;

    if (stride != c->stride)
        die("stride word");
    ax = (uint16_t)(ax + 4);
    ax = (uint16_t)(ax + c->src_x);
    si = (uint16_t)(si + ax);
    ds = (uint16_t)(ds + (uint16_t)((si & 0xFFF0) >> 4));
    si = (uint16_t)(si & 0xF);
    di = (uint16_t)(c->y << 6);
    di = (uint16_t)(di + (uint16_t)((c->y << 8) | (c->y >> 8)));
    di = (uint16_t)(di + c->x);
    words = (uint16_t)(c->width >> 1);
    src_gap = (uint16_t)(c->stride - c->width);
    dest_gap = (uint16_t)(0x140 - c->width);
    step = (c->entry_flags & FLAG_DF) ? -2 : 2;
    left = c->rows;

    if (cpu->cs != SEG_091D)
        die("cs");
    if (cpu->ax != 0 || cpu->bx != src_gap || cpu->cx != 0 || cpu->dx != dest_gap)
        die("ax/bx/cx/dx");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || cpu->ip != 0x1102)
        die("sp/ip");

    memset(seen, 0, sizeof seen);
    do {
        for (n = 0; n < words; n++) {
            uint16_t word = mem_read16(cpu, ds, si);
            uint32_t addr = seg_off(0xA000, di);
            uint32_t off = addr - 0xA0000u;
            expb[off] = (uint8_t)word;
            expb[off + 1] = (uint8_t)(word >> 8);
            seen[off] = 1;
            seen[off + 1] = 1;
            si = (uint16_t)(si + step);
            di = (uint16_t)(di + step);
        }
        si = (uint16_t)(si + src_gap);
        di = (uint16_t)(di + dest_gap);
        left--;
    } while (left != 0);
    for (rel = 0; rel < sizeof seen; rel++) {
        if (seen[rel] && cpu->mem[0xA0000u + rel] != expb[rel])
            die("copy");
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

enum { MAX_CASES = 1200 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.src_off = 0;
    c.src_seg = 0x7000;
    c.src_x = 0;
    c.src_y = 0;
    c.x = 0;
    c.y = 0;
    c.width = 4;
    c.rows = 1;
    c.stride = 8;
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
    static const uint16_t widths[] = {0, 1, 2, 4};
    static const uint16_t heights[] = {1, 2};
    static const uint16_t xs[] = {0, 1, 0x10};
    static const uint16_t ys[] = {0, 1};
    static const uint16_t src_xs[] = {0, 3};
    static const uint16_t src_ys[] = {0, 1};
    static const uint16_t strides[] = {4, 0x10};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b;
    int wi, hi, xi, yi, sxi, syi, sti, fi, n;
    Case extra;

    if (!mem_a || !mem_b)
        die("alloc");

    for (wi = 0; wi < 4; wi++)
    for (hi = 0; hi < 2; hi++)
    for (xi = 0; xi < 3; xi++)
    for (yi = 0; yi < 2; yi++)
    for (sxi = 0; sxi < 2; sxi++)
    for (syi = 0; syi < 2; syi++)
    for (sti = 0; sti < 2; sti++)
    for (fi = 0; fi < 2; fi++) {
        Case c = base();
        c.width = widths[wi];
        c.rows = heights[hi];
        c.x = xs[xi];
        c.y = ys[yi];
        c.src_x = src_xs[sxi];
        c.src_y = src_ys[syi];
        c.stride = strides[sti];
        c.entry_flags = flagw[fi];
        add(c);
    }

    extra = base();
    extra.rows = 0;
    extra.width = 0;
    extra.stride = 0;
    add(extra);

    extra = base();
    extra.width = 3;
    add(extra);

    extra = base();
    extra.y = 0xFFFF;
    extra.x = 0;
    extra.width = 2;
    extra.rows = 1;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.x = 0xFFFF;
    extra.y = 0;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_off = 0xFFF0;
    extra.src_x = 0x20;
    extra.src_y = 0;
    extra.stride = 4;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_seg = 0x7100;
    extra.src_off = 0x18;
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
    extra.stride = 0;
    extra.width = 2;
    extra.rows = 2;
    add(extra);

    extra = base();
    extra.width = 0x142;
    extra.rows = 2;
    extra.stride = 0x142;
    add(extra);

    extra = base();
    extra.src_y = 0x100;
    extra.stride = 0x80;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.entry_flags = 0x0CD5;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    for (n = 0; n < g_ncases; n++) {
        const Case *c = &g_cases[n];
        int first_d;
        uint16_t first_cs, first_ip;
        size_t i;

        g_case = n;
        plant(&cpu_a, mem_a, c);
        observe_reset();
        fn_0A2D2_lifted(&cpu_a);
        check(c, &cpu_a);
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_0A2D2(&cpu_b);
        check(c, &cpu_b);
        if (g_dispatches != first_d || g_disp_cs != first_cs || g_disp_ip != first_ip)
            die("dispatch mismatch");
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
