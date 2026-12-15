/*
 * Fidelity test for fn_27075. The lifted body is renamed fn_27075_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the 0x140 snap, the mirror
 * copy, and ds:[0xA8B8].
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_27075_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_27075");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26E05_00027B;   /* ja 0x027B */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26E05_00027B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_26E05_00028B;  /* jne 0x028B */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
L_fn_26E05_00028B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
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
    uint16_t selector, scroll, mirror, flag;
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
    cpu->ip = 0x0EE5; /* 2619:0EE5 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, ENTRY_DS, DG_STACK_LIM, c->limit);
    mem_write16(cpu, ENTRY_DS, 0xBB3E, c->selector);
    mem_write16(cpu, ENTRY_DS, DG_SCROLL, c->scroll);
    mem_write16(cpu, ENTRY_DS, 0x3C58, c->mirror);
    mem_write16(cpu, ENTRY_DS, 0xA8B8, c->flag);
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
    if (a->si != b->si) fprintf(stderr, "  si %04x %04x\n", a->si, b->si);
    if (a->di != b->di) fprintf(stderr, "  di %04x %04x\n", a->di, b->di);
    if (a->bp != b->bp) fprintf(stderr, "  bp %04x %04x\n", a->bp, b->bp);
    if (a->sp != b->sp) fprintf(stderr, "  sp %04x %04x\n", a->sp, b->sp);
    if (a->cs != b->cs) fprintf(stderr, "  cs %04x %04x\n", a->cs, b->cs);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static void expect_independent(CPU *cpu, const Case *c)
{
    int snap = c->selector == 0xFFFF;
    int stack = c->limit <= ENTRY_SP;
    uint16_t scroll = snap ? 0x140 : c->scroll;

    if (cpu->ax != 0)
        die("AX");
    if (cpu->bx != c->bx || cpu->cx != c->cx || cpu->dx != c->dx)
        die("BX/CX/DX");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("SI/DI/BP");
    if (cpu->ds != ENTRY_DS || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->cs != SEG_2619)
        die("CS");
    if (mem_read16(cpu, ENTRY_DS, DG_SCROLL) != scroll)
        die("scroll");
    if (mem_read16(cpu, ENTRY_DS, 0x3C58) != scroll)
        die("mirror");
    if (mem_read16(cpu, ENTRY_DS, 0xA8B8) != 1)
        die("flag");
    if (mem_read16(cpu, ENTRY_DS, 0xBB3E) != c->selector)
        die("selector");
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
    fn_27075_lifted(&lifted);
    disp_l = g_dispatches;
    stack_l = g_stack_calls;
    cs_l = g_disp_cs;
    ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_dispatches = 0;
    g_stack_calls = 0;
    fn_27075(&cleaned);
    disp_c = g_dispatches;
    stack_c = g_stack_calls;

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d sel=%04x scroll=%04x fl=%04x lim=%04x\n",
            g_case, c->selector, c->scroll, c->entry_flags, c->limit);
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
    c.flag = 0xA5A5;
    c.mirror = 0x55AA;
    return c;
}

int main(void)
{
    static const uint16_t sels[] = { 0xFFFF, 0, 1, 0x13, 0xFFFE, 0x140, 0x8000 };
    static const uint16_t scrolls[] = { 0, 1, 0x13F, 0x140, 0x141, 0x7FFF };
    static const uint16_t mirrors[] = { 0, 0xFFFF, 0x55AA };
    static const uint16_t flags[] = {
        FLAG_CF | FLAG_IF,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    Case c;
    unsigned si, sci, mi, fi;
    uint32_t rng = 0x27075u;
    int n;

    for (si = 0; si < sizeof sels / sizeof sels[0]; si++) {
        for (sci = 0; sci < sizeof scrolls / sizeof scrolls[0]; sci++) {
            for (mi = 0; mi < sizeof mirrors / sizeof mirrors[0]; mi++) {
                for (fi = 0; fi < sizeof flags / sizeof flags[0]; fi++) {
                    c = base_case();
                    c.selector = sels[si];
                    c.scroll = scrolls[sci];
                    c.mirror = mirrors[mi];
                    c.entry_flags = flags[fi];
                    check(&c);
                    c.limit = 0;
                    check(&c);
                }
            }
        }
    }

    c = base_case();
    c.selector = 0xFFFF;
    c.scroll = 0x10;
    c.ret_ip = 0;
    c.ret_cs = SEG_2619;
    check(&c);

    c.selector = 0x2;
    c.ret_ip = 0x1234;
    c.ret_cs = SEG_2619;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    c.selector = 0x13;
    c.scroll = 0x80;
    check(&c);

    for (n = 0; n < 48; n++) {
        rng = rng * 1664525u + 1013904223u;
        c = base_case();
        c.selector = (uint16_t)rng;
        rng = rng * 1664525u + 1013904223u;
        c.scroll = (uint16_t)rng;
        rng = rng * 1664525u + 1013904223u;
        c.mirror = (uint16_t)rng;
        c.flag = (uint16_t)(0x1000 + n);
        c.entry_flags = (uint16_t)(n * 0x111);
        c.bx = (uint16_t)(0x3000 + n);
        c.cx = (uint16_t)(0x5A00 + n);
        c.limit = (n & 1) ? 0xFFFE : 0;
        check(&c);
    }

    printf("fn_27075_test: %d cases\n", g_case);
    return 0;
}
