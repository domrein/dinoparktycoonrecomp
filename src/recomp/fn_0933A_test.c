/*
 * Fidelity test for fn_0933A. The lifted body is renamed fn_0933A_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the copy into segment 0xA000.
 * 0xA000 is not widened and the stride is not replaced.
 * A row count of 0 is not tested: the image does not terminate.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0933A_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0933A");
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
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bp = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bp, word ss:[bp+0xA] */
L_fn_0933A_000031:;
    cpu->cx = (uint16_t)(cpu->bp);           /* mov cx, bp */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0933A_000031;  /* jne 0x0031 */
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
    uint16_t x, y, width, rows, stride;
    uint16_t src_off, src_seg;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, SRC_SEG = 0xC000 };

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    uint32_t i;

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
    cpu->ip = 0x016A; /* 091D:016A */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    for (i = 0; i < 0x4000; i++)
        mem[0xC0000u + i] = (uint8_t)(i * 17u + 3u);
    mem_write16(cpu, SEG_091D, 0x2C, c->stride);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->width);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->rows);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->src_off);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 14), c->src_seg);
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
    if (a->es != b->es) fprintf(stderr, "  es %04x %04x\n", a->es, b->es);
    if (a->ds != b->ds) fprintf(stderr, "  ds %04x %04x\n", a->ds, b->ds);
    if (a->sp != b->sp) fprintf(stderr, "  sp %04x %04x\n", a->sp, b->sp);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static void expect_independent(CPU *cpu, const Case *c)
{
    uint16_t di = (uint16_t)((uint32_t)c->stride * c->y + c->x);
    uint16_t si = c->src_off;
    uint16_t dx = di;
    uint16_t rows = c->rows;
    int step = (c->entry_flags & FLAG_DF) ? -1 : 1;

    uint16_t wrote_at[64];
    uint8_t wrote_byte[64];
    unsigned wrote = 0;
    unsigned w;

    if (c->rows == 0)
        die("rows");
    do {
        uint16_t n;
        uint16_t src = si;
        uint16_t dst = dx;
        for (n = 0; n < c->width; n++) {
            if (wrote >= 64)
                die("wrote");
            wrote_at[wrote] = dst;
            wrote_byte[wrote] = mem_read8(cpu, c->src_seg, src);
            wrote++;
            src = (uint16_t)(src + step);
            dst = (uint16_t)(dst + step);
        }
        dx = (uint16_t)(dx + c->stride);
        si = src;
        rows--;
    } while (rows != 0);

    for (w = 0; w < wrote; w++) {
        unsigned later;
        for (later = w + 1; later < wrote; later++) {
            if (wrote_at[later] == wrote_at[w])
                break;
        }
        if (later < wrote)
            continue;
        if (mem_read8(cpu, 0xA000, wrote_at[w]) != wrote_byte[w])
            die("copy");
    }

    if (cpu->ax != c->stride || cpu->bx != 0 || cpu->cx != 0 || cpu->dx != dx)
        die("AX/BX/CX/DX");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->cs != SEG_091D)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4))
        die("sp");
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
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
    int disp_l;
    uint16_t cs_l, ip_l;
    size_t i;

    if (!mem_l || !mem_c)
        die("oom");
    g_case++;

    plant(&lifted, mem_l, c);
    g_dispatches = 0;
    fn_0933A_lifted(&lifted);
    disp_l = g_dispatches;
    cs_l = g_disp_cs;
    ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_dispatches = 0;
    fn_0933A(&cleaned);

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d x=%u y=%u w=%u rows=%u stride=%04x fl=%04x\n",
            g_case, c->x, c->y, c->width, c->rows, c->stride, c->entry_flags);
        cpu_diff(&lifted, &cleaned);
        die("cpu");
    }
    if (disp_l != g_dispatches || g_disp_cs != cs_l || g_disp_ip != ip_l)
        die("side calls");
    for (i = 0; i < MEM_SIZE; i++) {
        if (mem_l[i] != mem_c[i]) {
            fprintf(stderr, "case %d mem %zx: %02x %02x\n", g_case, i, mem_l[i], mem_c[i]);
            die("memory");
        }
    }
    expect_independent(&cleaned, c);
    free(mem_l);
    free(mem_c);
}

static Case base_case(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.stride = 0x140;
    c.width = 4;
    c.rows = 2;
    c.src_off = 0x100;
    c.src_seg = SRC_SEG;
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
    static const uint16_t xs[] = { 0, 1, 3 };
    static const uint16_t ys[] = { 0, 1, 2 };
    static const uint16_t widths[] = { 0, 1, 3, 4 };
    static const uint16_t row_counts[] = { 1, 2, 3 };
    static const uint16_t flag_sets[] = {
        FLAG_CF | FLAG_IF,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    Case c;
    unsigned si, xi, yi, wi, ri, fi;
    int n;

    for (si = 0; si < sizeof strides / sizeof strides[0]; si++) {
        for (xi = 0; xi < sizeof xs / sizeof xs[0]; xi++) {
            for (yi = 0; yi < sizeof ys / sizeof ys[0]; yi++) {
                for (wi = 0; wi < sizeof widths / sizeof widths[0]; wi++) {
                    for (ri = 0; ri < sizeof row_counts / sizeof row_counts[0]; ri++) {
                        for (fi = 0; fi < 2; fi++) {
                            c = base_case();
                            c.stride = strides[si];
                            c.x = xs[xi];
                            c.y = ys[yi];
                            c.width = widths[wi];
                            c.rows = row_counts[ri];
                            c.entry_flags = flag_sets[fi];
                            c.src_off = (fi & 1) ? 0x101 : 0x100;
                            check(&c);
                        }
                    }
                }
            }
        }
    }

    c = base_case();
    c.stride = 0x8000;
    c.y = 3;
    c.x = 1;
    c.width = 2;
    c.rows = 1;
    c.ret_ip = 0;
    c.ret_cs = SEG_091D;
    check(&c);

    c.ret_ip = 0x1234;
    c.stride = 0x140;
    c.y = 0;
    c.x = 0;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.width = 1;
    c.rows = 1;
    check(&c);

    for (n = 0; n < 24; n++) {
        c = base_case();
        c.stride = (uint16_t)((n & 3) * 8);
        c.x = (uint16_t)(n & 3);
        c.y = (uint16_t)((n >> 2) & 3);
        c.width = (uint16_t)(1 + (n & 3));
        c.rows = (uint16_t)(1 + (n & 1));
        c.entry_flags = (uint16_t)(n * 0x111);
        c.src_off = (uint16_t)(0x80 + n);
        check(&c);
    }

    printf("fn_0933A_test: %d cases\n", g_case);
    return 0;
}
