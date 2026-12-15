/*
 * Fidelity test for fn_0A1C5. The lifted body is renamed fn_0A1C5_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the inclusive row span, the
 * plane stride, and the zeros stored at segment 0xA000. 0xA000 is not
 * widened and the stride is not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0A1C5_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A1C5");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->cx, cpu->bx);      /* cmp cx, bx */
    if (cc_l(cpu)) goto L_fn_0A1C5_00001F;   /* jl 0x001F */
    goto L_fn_0A1C5_000021;                  /* jmp 0x0021 */
    /* nop */                                /* nop */
L_fn_0A1C5_00001F:;
    { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg bx, cx */
L_fn_0A1C5_000021:;
    cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, cpu->bx)); /* sub cx, bx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(0x0);               /* mov ax, 0x0 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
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
    uint16_t row_a, row_b, unused, stride;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000 };

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x3C, MEM_SIZE);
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
    cpu->ip = 0x0FF5; /* 091D:0FF5 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, SEG_091D, 0x2C, c->stride);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->unused);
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
    if (a->di != b->di) fprintf(stderr, "  di %04x %04x\n", a->di, b->di);
    if (a->es != b->es) fprintf(stderr, "  es %04x %04x\n", a->es, b->es);
    if (a->sp != b->sp) fprintf(stderr, "  sp %04x %04x\n", a->sp, b->sp);
    if (a->cs != b->cs) fprintf(stderr, "  cs %04x %04x\n", a->cs, b->cs);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static void expect_independent(CPU *cpu, const Case *c)
{
    int16_t a = (int16_t)c->row_a;
    int16_t b = (int16_t)c->row_b;
    uint16_t lo = a < b ? c->row_a : c->row_b;
    uint16_t hi = a < b ? c->row_b : c->row_a;
    uint16_t span = (uint16_t)((uint16_t)(hi - lo) + 1);
    uint32_t bytes = (uint32_t)c->stride * span;
    uint32_t origin = (uint32_t)c->stride * lo;
    uint16_t words = (uint16_t)((uint16_t)bytes >> 1);
    uint16_t di = (uint16_t)origin;
    int down = (c->entry_flags & FLAG_DF) != 0;
    uint16_t i;

    if (cpu->ax != 0 || cpu->cx != 0 || cpu->bx != lo)
        die("AX/BX/CX");
    if (cpu->dx != (uint16_t)(origin >> 16))
        die("DX");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->cs != SEG_091D || cpu->sp != (uint16_t)(ENTRY_SP + 4))
        die("return");
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
    if (mem_read16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4)) != c->unused)
        die("unused arg");
    for (i = 0; i < words; i++) {
        if (mem_read16(cpu, 0xA000, di) != 0)
            die("vga");
        di = (uint16_t)(di + (down ? -2 : 2));
    }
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
    size_t i;

    if (!mem_l || !mem_c)
        die("oom");
    g_case++;

    plant(&lifted, mem_l, c);
    g_dispatches = 0;
    fn_0A1C5_lifted(&lifted);
    int disp_l = g_dispatches;
    uint16_t cs_l = g_disp_cs;
    uint16_t ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_dispatches = 0;
    fn_0A1C5(&cleaned);

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d rows %04x %04x stride %04x fl %04x\n",
            g_case, c->row_a, c->row_b, c->stride, c->entry_flags);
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
    c.entry_flags = (uint16_t)(FLAG_CF | FLAG_IF);
    c.ret_ip = 0xFFFF;
    c.ret_cs = 0x5555;
    c.unused = 0xABCD;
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
    static const uint16_t strides[] = {
        0, 1, 2, 4, 0x50, 0x140, 0x141, 0x8000
    };
    static const uint16_t rows[][2] = {
        {0, 0}, {0, 1}, {1, 0}, {2, 5}, {5, 2},
        {0, 3}, {7, 7}, {0x10, 0x12}, {0xFFFE, 0xFFFF}, {0xFFFF, 0}
    };
    static const uint16_t flag_sets[] = {
        FLAG_CF | FLAG_IF,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    Case c;
    unsigned si, ri, fi, ui;
    uint32_t rng = 0x0A1C5u;
    int n;

    for (si = 0; si < sizeof strides / sizeof strides[0]; si++) {
        for (ri = 0; ri < sizeof rows / sizeof rows[0]; ri++) {
            for (fi = 0; fi < 2; fi++) {
                for (ui = 0; ui < 2; ui++) {
                    c = base_case();
                    c.stride = strides[si];
                    c.row_a = rows[ri][0];
                    c.row_b = rows[ri][1];
                    c.entry_flags = flag_sets[fi];
                    c.unused = ui ? 0x0102 : 0xABCD;
                    check(&c);
                }
            }
        }
    }

    c = base_case();
    c.row_a = 1;
    c.row_b = 2;
    c.ret_ip = 0;
    c.ret_cs = SEG_091D;
    check(&c);

    c.ret_ip = 0x1234;
    c.ret_cs = SEG_091D;
    c.row_a = 4;
    c.row_b = 4;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.stride = 2;
    check(&c);

    for (n = 0; n < 24; n++) {
        rng = rng * 1664525u + 1013904223u;
        c = base_case();
        c.stride = (uint16_t)((n & 7) * 2);
        c.row_a = (uint16_t)(rng & 7);
        c.row_b = (uint16_t)((rng >> 8) & 7);
        c.entry_flags = (uint16_t)(n * 0x111);
        c.ds = 0x6000;
        check(&c);
    }

    printf("fn_0A1C5_test: %d cases\n", g_case);
    return 0;
}
