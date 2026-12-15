/*
 * Fidelity test for fn_09078. The lifted body is renamed fn_09078_lifted and
 * compiled beside the cleaned body. Both see the same scripted BIOS and port
 * stubs. The compare is the full CPU (except the mem pointer), the full
 * memory image, and the ordered int/port log.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_09078_lifted(CPU *cpu)
{
    cpu->cs = SEG_0862;
    RECOMP_ENTER("fn_09078");
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->al = (uint8_t)(0x4);                /* mov al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xF7; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF7 */
    { uint8_t _r = cpu->al | 0x4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x4 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x6);                /* mov al, 0x6 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFD; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFD */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ah = (uint8_t)(0xF);                /* mov ah, 0xF */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->di)); /* sub di, di */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->cx = (uint16_t)(0x8000);            /* mov cx, 0x8000 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    cpu->al = (uint8_t)(0x14);               /* mov al, 0x14 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x17);               /* mov al, 0x17 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al | 0x40; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x40 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

enum { EV_MAX = 24 };

typedef struct {
    char kind;
    uint16_t port;
    uint16_t val;
} Ev;

static uint8_t g_in[5];
static int g_in_i;
static uint16_t g_bios_flags;
static Ev g_log[EV_MAX];
static int g_nlog;
static int g_nwrite;
static uint8_t g_byte_at_6th;
static uint8_t g_byte_at_7th;
static int g_dispatches;
static uint16_t g_disp_cs;
static uint16_t g_disp_ip;

static void die(const char *msg)
{
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

static void reset_io(void)
{
    g_in_i = 0;
    g_nlog = 0;
    g_nwrite = 0;
    g_byte_at_6th = 0xFF;
    g_byte_at_7th = 0xFF;
    g_dispatches = 0;
    g_disp_cs = 0;
    g_disp_ip = 0;
}

void bios_int10(CPU *cpu)
{
    if (g_nlog >= EV_MAX)
        die("int log overflow");
    g_log[g_nlog++] = (Ev){ 'I', 0x10, cpu->ax };
    cpu->flags = g_bios_flags;
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    (void)cpu;
    if (g_in_i >= 5)
        die("too many port reads");
    if (g_nlog >= EV_MAX)
        die("read log overflow");
    uint8_t val = g_in[g_in_i++];
    g_log[g_nlog++] = (Ev){ 'R', port, val };
    return val;
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val)
{
    if (g_nlog >= EV_MAX)
        die("write log overflow");
    g_log[g_nlog++] = (Ev){ 'W', port, val };
    g_nwrite++;
    if (g_nwrite == 6)
        g_byte_at_6th = cpu->mem[0xA0000];
    if (g_nwrite == 7)
        g_byte_at_7th = cpu->mem[0xA0000];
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
    uint8_t in[5];
    uint16_t bios_flags;
    uint16_t ret_ip;
    uint16_t ret_cs;
    uint16_t bx, si, bp, ds;
    uint16_t ax, cx, dx, di, es;
    uint16_t entry_flags;
} Case;

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x3C, MEM_SIZE);
    memset(mem + 0xA0000, 0xA5, 0x10000);
    mem[0x9FFFF] = 0x5A;
    mem[0xB0000] = 0x5A;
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
    cpu->ss = 0x5000;
    cpu->sp = 0x2000;
    cpu->cs = 0x1111;
    cpu->ip = 0x9078;
    cpu->flags = c->entry_flags;
    cpu->fs = 0x2222;
    cpu->gs = 0x3333;
    cpu->dir = 7;
    mem_write16(cpu, cpu->ss, cpu->sp, c->ret_ip);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2), c->ret_cs);
}

static int cpu_same(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx
        && a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp
        && a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss
        && a->fs == b->fs && a->gs == b->gs && a->ip == b->ip
        && a->flags == b->flags && a->dir == b->dir && a->halted == b->halted;
}

static void expect_independent(const CPU *cpu, const Case *c)
{
    static const uint16_t read_port[5] = { 0x3C5, 0x3CF, 0x3CF, 0x3D5, 0x3D5 };
    uint8_t seq = (uint8_t)((c->in[0] & 0xF7) | 0x04);
    uint8_t g5 = (uint8_t)(c->in[1] & 0xEF);
    uint8_t g6 = (uint8_t)(c->in[2] & 0xFD);
    uint8_t c14 = (uint8_t)(c->in[3] & 0xBF);
    uint8_t c17 = (uint8_t)(c->in[4] | 0x40);
    Ev want[16];
    int i;

    if (g_nlog != 16)
        die("event count");
    want[0] = (Ev){ 'I', 0x10, 0x0013 };
    want[1] = (Ev){ 'W', 0x3C4, 0x04 };
    want[2] = (Ev){ 'R', 0x3C5, c->in[0] };
    want[3] = (Ev){ 'W', 0x3C5, seq };
    want[4] = (Ev){ 'W', 0x3CE, 0x05 };
    want[5] = (Ev){ 'R', 0x3CF, c->in[1] };
    want[6] = (Ev){ 'W', 0x3CF, g5 };
    want[7] = (Ev){ 'W', 0x3CE, 0x06 };
    want[8] = (Ev){ 'R', 0x3CF, c->in[2] };
    want[9] = (Ev){ 'W', 0x3CF, g6 };
    want[10] = (Ev){ 'W', 0x3D4, 0x14 };
    want[11] = (Ev){ 'R', 0x3D5, c->in[3] };
    want[12] = (Ev){ 'W', 0x3D5, c14 };
    want[13] = (Ev){ 'W', 0x3D4, 0x17 };
    want[14] = (Ev){ 'R', 0x3D5, c->in[4] };
    want[15] = (Ev){ 'W', 0x3D5, c17 };
    for (i = 0; i < 16; i++) {
        if (g_log[i].kind != want[i].kind || g_log[i].port != want[i].port
            || g_log[i].val != want[i].val)
            die("port log");
        if (g_log[i].kind == 'R' && g_log[i].port != read_port[(i == 2) ? 0 : (i == 5) ? 1 : (i == 8) ? 2 : (i == 11) ? 3 : 4])
            die("read port");
    }
    if (g_byte_at_6th != 0xA5)
        die("clear ran before the graphics ports");
    if (g_byte_at_7th != 0x00)
        die("clear did not finish before the CRTC ports");
    if (cpu->ax != c17)
        die("AX");
    if (cpu->dx != 0x3D5)
        die("DX");
    if (cpu->cx != 0 || cpu->di != 0)
        die("CX/DI");
    if (cpu->es != 0xA000 || cpu->cs != SEG_0862)
        die("ES/CS");
    if (cpu->bx != c->bx || cpu->si != c->si || cpu->bp != c->bp || cpu->ds != c->ds)
        die("preserved register");
    if (cpu->ss != 0x5000 || cpu->sp != 0x2004)
        die("stack");
    if (cpu->mem[0x9FFFF] != 0x5A || cpu->mem[0xB0000] != 0x5A)
        die("sentinel");
    for (i = 0; i < 0x10000; i++) {
        if (cpu->mem[0xA0000 + i] != 0)
            die("A000 not cleared");
    }
    {
        uint8_t result = c17;
        uint16_t flags = (uint16_t)(c->bios_flags & ~(FLAG_CF | FLAG_OF | FLAG_AF | FLAG_SF | FLAG_ZF | FLAG_PF | FLAG_DF));
        if (result == 0)
            flags |= FLAG_ZF;
        if (result & 0x80)
            flags |= FLAG_SF;
        if (parity8(result))
            flags |= FLAG_PF;
        if (cpu->flags != flags)
            die("flags");
    }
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
    Ev log_a[EV_MAX];
    int nlog, nwrite, dispatches;
    uint8_t at6, at7;
    uint16_t disp_cs, disp_ip;
    int i;

    plant(&lifted, mem_a, c);
    g_bios_flags = c->bios_flags;
    memcpy(g_in, c->in, 5);
    reset_io();
    fn_09078_lifted(&lifted);
    nlog = g_nlog;
    nwrite = g_nwrite;
    at6 = g_byte_at_6th;
    at7 = g_byte_at_7th;
    dispatches = g_dispatches;
    disp_cs = g_disp_cs;
    disp_ip = g_disp_ip;
    memcpy(log_a, g_log, sizeof log_a);

    plant(&cleaned, mem_b, c);
    g_bios_flags = c->bios_flags;
    memcpy(g_in, c->in, 5);
    reset_io();
    fn_09078(&cleaned);

    if (!cpu_same(&lifted, &cleaned))
        die("cpu mismatch");
    if (memcmp(mem_a, mem_b, MEM_SIZE) != 0)
        die("memory mismatch");
    if (g_nlog != nlog || g_nwrite != nwrite || g_byte_at_6th != at6 || g_byte_at_7th != at7
        || g_dispatches != dispatches || g_disp_cs != disp_cs || g_disp_ip != disp_ip)
        die("log mismatch");
    for (i = 0; i < nlog; i++) {
        if (g_log[i].kind != log_a[i].kind || g_log[i].port != log_a[i].port
            || g_log[i].val != log_a[i].val)
            die("log mismatch");
    }
    expect_independent(&cleaned, c);
}

static uint32_t rng_state = 0x09078u;

static uint16_t rnd(void)
{
    rng_state = rng_state * 1664525u + 1013904223u;
    return (uint16_t)(rng_state >> 16);
}

int main(void)
{
    static const uint8_t vals[3] = { 0x00, 0xFF, 0xA5 };
    static const uint16_t bios_sets[2] = {
        0,
        FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF
    };
    static const uint16_t ret_ips[2] = { 0xFFFF, 0x1234 };
    uint8_t *mem_a = calloc(MEM_SIZE, 1);
    uint8_t *mem_b = calloc(MEM_SIZE, 1);
    int n = 0;
    int a, b, c, d, e, f, r;
    Case cs;

    if (!mem_a || !mem_b)
        die("calloc");

    memset(&cs, 0, sizeof cs);
    cs.ret_cs = 0xBEEF;
    for (a = 0; a < 3; a++) {
        for (b = 0; b < 3; b++) {
            for (c = 0; c < 3; c++) {
                for (d = 0; d < 3; d++) {
                    for (e = 0; e < 3; e++) {
                        cs.in[0] = vals[a];
                        cs.in[1] = vals[b];
                        cs.in[2] = vals[c];
                        cs.in[3] = vals[d];
                        cs.in[4] = vals[e];
                        for (f = 0; f < 2; f++) {
                            int ip;
                            cs.bios_flags = bios_sets[f];
                            cs.entry_flags = (uint16_t)(0xF0F0 ^ (uint16_t)f);
                            cs.bx = (uint16_t)(0x1111 + n);
                            cs.si = (uint16_t)(0x2222 + n);
                            cs.bp = (uint16_t)(0x3333 + n);
                            cs.ds = (uint16_t)(0x4444 + n);
                            cs.ax = 0x5555;
                            cs.cx = 0x6666;
                            cs.dx = 0x7777;
                            cs.di = (uint16_t)(0x8000 + n);
                            cs.es = 0x9999;
                            for (ip = 0; ip < 2; ip++) {
                                cs.ret_ip = ret_ips[ip];
                                run_case(&cs, mem_a, mem_b);
                                n++;
                            }
                        }
                    }
                }
            }
        }
    }

    for (r = 0; r < 48; r++) {
        int i;
        static const uint16_t ips[4] = { 0x0000, 0xFFFF, 0x0100, 0xBEEF };
        for (i = 0; i < 5; i++)
            cs.in[i] = (uint8_t)rnd();
        cs.bios_flags = rnd();
        cs.entry_flags = rnd();
        cs.ret_ip = ips[rnd() & 3];
        cs.ret_cs = rnd();
        cs.bx = rnd();
        cs.si = rnd();
        cs.bp = rnd();
        cs.ds = rnd();
        cs.ax = rnd();
        cs.cx = rnd();
        cs.dx = rnd();
        cs.di = rnd();
        cs.es = rnd();
        run_case(&cs, mem_a, mem_b);
        n++;
    }

    printf("fn_09078_test: %d cases\n", n);
    free(mem_a);
    free(mem_b);
    return 0;
}
