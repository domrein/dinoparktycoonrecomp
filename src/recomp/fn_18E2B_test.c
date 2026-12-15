/*
 * Fidelity test for fn_18E2B. The lifted body is renamed fn_18E2B_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers 0xA0 minus half the font
 * width, the fixed y 0x34, and the three setup words.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_18E2B_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_18E2B");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_18E2B_00000B;   /* ja 0x000B */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_18E2B_00000B:;
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x168)); /* mov word ds:[0xBB42], 0x168 */
    mem_write16(cpu, cpu->ds, 0xBA92, (uint16_t)(0x0)); /* mov word ds:[0xBA92], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    mem_write16(cpu, cpu->ds, 0xBE54, (uint16_t)(cpu->ax)); /* mov word ds:[0xBE54], ax */
    mem_write16(cpu, cpu->ds, 0xBE52, (uint16_t)(0x32)); /* mov word ds:[0xBE52], 0x32 */
    mem_write16(cpu, cpu->ds, 0x5850, (uint16_t)(cpu->ax)); /* mov word ds:[0x5850], ax */
    mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0xFFFF)); /* mov word ds:[0xBE58], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBE4E, (uint16_t)(0x0)); /* mov word ds:[0xBE4E], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


static int g_case;
static int g_dispatches;
static int g_stack_calls;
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

void fn_031FF(CPU *cpu)
{
    (void)cpu;
    g_stack_calls++;
}

typedef struct {
    uint16_t font_off, font_seg, width;
    uint16_t limit;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, ENTRY_DS = 0x3020 };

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
    cpu->ds = ENTRY_DS;
    cpu->es = c->es;
    cpu->ss = ENTRY_SS;
    cpu->sp = ENTRY_SP;
    cpu->cs = 0x2222;
    cpu->ip = 0x0FDB; /* 17E5:0FDB */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, ENTRY_DS, DG_STACK_LIM, c->limit);
    mem_write16(cpu, ENTRY_DS, DG_FONT, c->font_off);
    mem_write16(cpu, ENTRY_DS, (uint16_t)(DG_FONT + 2), c->font_seg);
    mem_write16(cpu, c->font_seg, c->font_off, c->width);
    mem_write16(cpu, ENTRY_DS, 0xBB42, 0x2222);
    mem_write16(cpu, ENTRY_DS, 0xBA92, 0x1111);
    mem_write16(cpu, ENTRY_DS, 0xBE54, 0x4444);
    mem_write16(cpu, ENTRY_DS, 0xBE52, 0x5555);
    mem_write16(cpu, ENTRY_DS, 0x5850, 0x3333);
    mem_write16(cpu, ENTRY_DS, 0xBE58, 0x6666);
    mem_write16(cpu, ENTRY_DS, 0xBE4E, 0x7777);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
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
    if (a->es != b->es) fprintf(stderr, "  es %04x %04x\n", a->es, b->es);
    if (a->sp != b->sp) fprintf(stderr, "  sp %04x %04x\n", a->sp, b->sp);
    if (a->cs != b->cs) fprintf(stderr, "  cs %04x %04x\n", a->cs, b->cs);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static void expect_independent(CPU *cpu, const Case *c)
{
    int stack = c->limit <= ENTRY_SP;
    uint16_t x = (uint16_t)((uint16_t)(0x140 - c->width) >> 1);

    if (cpu->ax != 0 || cpu->dx != c->dx)
        die("AX/DX");
    if (cpu->bx != c->font_off || cpu->es != c->font_seg)
        die("font pointer");
    if (cpu->cx != c->cx || cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("preserved");
    if (cpu->ds != ENTRY_DS || cpu->ss != ENTRY_SS || cpu->cs != SEG_17E5)
        die("segments");
    if (mem_read16(cpu, ENTRY_DS, 0xBE54) != x || mem_read16(cpu, ENTRY_DS, 0x5850) != x)
        die("center");
    if (mem_read16(cpu, ENTRY_DS, 0xBE52) != 0x32)
        die("BE52");
    if (mem_read16(cpu, ENTRY_DS, 0xBE58) != 0xFFFF)
        die("BE58");
    if (mem_read16(cpu, ENTRY_DS, 0xBE4E) != 0)
        die("BE4E");
    if (mem_read16(cpu, ENTRY_DS, 0xBB42) != 0x168)
        die("BB42");
    if (mem_read16(cpu, ENTRY_DS, 0xBA92) != 0)
        die("BA92");
    if (mem_read16(cpu, c->font_seg, c->font_off) != c->width)
        die("width word");
    if (stack) {
        if (cpu->sp != ENTRY_SP || g_stack_calls != 1 || g_dispatches != 0)
            die("stack path");
    } else {
        if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || g_stack_calls != 0)
            die("skip path");
        if (c->ret_ip == 0 || c->ret_ip == 0xFFFF) {
            if (g_dispatches != 0)
                die("dispatch");
        } else if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip) {
            die("dispatch target");
        }
    }
}

static void check(const Case *c)
{
    uint8_t *mem_l = calloc(1, MEM_SIZE);
    uint8_t *mem_c = calloc(1, MEM_SIZE);
    CPU lifted, cleaned;
    int disp_l, disp_c, stack_l, stack_c;
    uint16_t cs_l, ip_l;
    size_t i;

    if (!mem_l || !mem_c)
        die("oom");
    g_case++;

    plant(&lifted, mem_l, c);
    g_dispatches = 0;
    g_stack_calls = 0;
    fn_18E2B_lifted(&lifted);
    disp_l = g_dispatches;
    stack_l = g_stack_calls;
    cs_l = g_disp_cs;
    ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_dispatches = 0;
    g_stack_calls = 0;
    fn_18E2B(&cleaned);
    disp_c = g_dispatches;
    stack_c = g_stack_calls;

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d width=%04x fl=%04x lim=%04x\n",
            g_case, c->width, c->entry_flags, c->limit);
        cpu_diff(&lifted, &cleaned);
        die("cpu");
    }
    if (disp_l != disp_c || stack_l != stack_c || g_disp_cs != cs_l || g_disp_ip != ip_l)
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
    c.font_off = 0x20;
    c.font_seg = 0x6000;
    c.limit = 0xFFFE;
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
    return c;
}

int main(void)
{
    static const uint16_t widths[] = {
        0, 1, 2, 3, 0x0E, 0x10, 0x20, 0xA0, 0xA1, 0xBE, 0xFF,
        0x100, 0x13F, 0x140, 0x141, 0x7FFF, 0x8000, 0xFFFF
    };
    static const uint16_t flag_sets[] = {
        FLAG_CF | FLAG_IF,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    static const uint16_t fonts[][2] = { { 0x20, 0x6000 }, { 0x21, 0x7000 } };
    Case c;
    unsigned wi, fi, pi;
    uint32_t rng = 0x18E2Bu;
    int n;

    for (wi = 0; wi < sizeof widths / sizeof widths[0]; wi++) {
        for (fi = 0; fi < sizeof flag_sets / sizeof flag_sets[0]; fi++) {
            for (pi = 0; pi < 2; pi++) {
                c = base_case();
                c.width = widths[wi];
                c.entry_flags = flag_sets[fi];
                c.font_off = fonts[pi][0];
                c.font_seg = fonts[pi][1];
                check(&c);
                c.limit = 0;
                check(&c);
            }
        }
    }

    c = base_case();
    c.width = 0x30;
    c.ret_ip = 0;
    c.ret_cs = SEG_17E5;
    check(&c);

    c.width = 0x31;
    c.ret_ip = 0x1234;
    c.ret_cs = SEG_17E5;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.width = 8;
    check(&c);

    for (n = 0; n < 48; n++) {
        rng = rng * 1664525u + 1013904223u;
        c = base_case();
        c.width = (uint16_t)rng;
        c.font_off = (uint16_t)(0x40 + (n & 7));
        c.font_seg = 0x6800;
        c.entry_flags = (uint16_t)(n * 0x111);
        c.bx = (uint16_t)(0x3000 + n);
        c.cx = (uint16_t)(0x5A00 + n);
        c.limit = (n & 1) ? 0xFFFE : 0;
        check(&c);
    }

    printf("fn_18E2B_test: %d cases\n", g_case);
    return 0;
}
