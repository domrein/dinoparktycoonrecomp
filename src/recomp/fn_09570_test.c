/*
 * Fidelity test for fn_09570. The lifted body is renamed fn_09570_lifted.
 * Full CPU (except the mem pointer), full memory, the port log, and the
 * retf dispatch are compared. An independent check covers the window
 * segment, the low 16 bits of y * stride, the high half equal to 1, the
 * mask 0xFC with no following OR, the map-mask words, and DF. The stride
 * was not replaced. 0x140 is only a stride value in a few cases, not a
 * constant in the body. 0xC8 is not a clip in this function.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_09570_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09570");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_09570_000040;  /* jne 0x0040 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
L_fn_09570_000040:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_09570_000055;   /* jb 0x0055 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x8], di */
L_fn_09570_000055:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_000088;   /* je 0x0088 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
    cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
    cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
L_fn_09570_000074:;
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09570_000074; /* loopnz 0x0074 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_09570_000088:;
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_09570_0000AC:;
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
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

enum { EV_MAX = 16 };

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
    uint16_t window, x0, x1, y, color;
    uint16_t stride;
    uint16_t seg0, seg1, seg2;
    uint8_t gc;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, FILL = 0x5000, ENTRY_IP = 0x03A0 };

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
    uint16_t segs[3];
    int s, off;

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
    cpu->ip = ENTRY_IP;
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, SEG_091D, 0x2C, c->stride);
    mem_write16(cpu, SEG_091D, 0xA, 0xBEEF);
    mem_write16(cpu, SEG_091D, 0x2E, c->seg0);
    mem_write16(cpu, SEG_091D, 0x30, c->seg1);
    mem_write16(cpu, SEG_091D, 0x32, c->seg2);
    segs[0] = c->seg0;
    segs[1] = c->seg1;
    segs[2] = c->seg2;
    for (s = 0; s < 3; s++) {
        for (off = 0; off < FILL; off++)
            mem_write8(cpu, segs[s], (uint16_t)off, pattern(segs[s], (uint16_t)off));
    }
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->window);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->x0);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->x1);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->color);
    g_in = c->gc;
}

static uint16_t window_seg(const Case *c, uint16_t index)
{
    uint16_t slot = (uint16_t)(index << 1);

    if (slot == 0)
        return c->seg0;
    if (slot == 2)
        return c->seg1;
    if (slot == 4)
        return c->seg2;
    die("window");
    return 0;
}

static int af_of_add(uint16_t a, uint16_t b)
{
    CPU scratch;

    memset(&scratch, 0, sizeof scratch);
    flags_add16(&scratch, a, b);
    return (scratch.flags & FLAG_AF) != 0;
}

static void log_out16(uint16_t port, uint16_t val, Ev *exp, int *n)
{
    if (*n >= EV_MAX)
        die("expect log");
    exp[*n] = (Ev){ 'T', port, val };
    (*n)++;
}

static void log_out8(uint16_t port, uint16_t val, Ev *exp, int *n)
{
    if (*n >= EV_MAX)
        die("expect log");
    exp[*n] = (Ev){ 'W', port, val };
    (*n)++;
}

static void log_in8(uint16_t port, uint16_t val, Ev *exp, int *n)
{
    if (*n >= EV_MAX)
        die("expect log");
    exp[*n] = (Ev){ 'R', port, val };
    (*n)++;
}

static void sim_line(CPU *cpu, const Case *c, Ev *exp, int *nexp, uint16_t *expect_flags)
{
    uint16_t lower, span, seg, di, bx, row;
    uint32_t product;
    int step = (c->entry_flags & FLAG_DF) ? -1 : 1;
    int early = 0;
    int aux;
    uint16_t keep;

    product = (uint32_t)c->y * (uint32_t)c->stride;
    row = (uint16_t)product;
    seg = window_seg(c, c->window);
    if ((uint16_t)(product >> 16) == 1)
        seg = (uint16_t)(seg + 0x1000);
    if (c->x0 < c->x1) {
        lower = c->x0;
        span = (uint16_t)(c->x1 - c->x0 + 1);
    } else {
        lower = c->x1;
        span = (uint16_t)(c->x0 - c->x1 + 1);
    }
    di = (uint16_t)((lower >> 2) + row);
    aux = af_of_add((uint16_t)(lower >> 2), row);
    bx = span;

    log_out16(0x3C4, 0x0F02, exp, nexp);
    log_out8(0x3CE, 5, exp, nexp);
    log_in8(0x3CF, c->gc, exp, nexp);
    log_out8(0x3CF, (uint16_t)(c->gc & 0xFC), exp, nexp);

    if ((lower & 3) != 0) {
        uint16_t cl = (uint16_t)(4 - (lower & 3));
        uint16_t plane = (uint16_t)(lower & 3);

        for (;;) {
            log_out16(0x3C4, (uint16_t)((0x0100u << plane) | 0x0002u), exp, nexp);
            mem_write8(cpu, seg, di, (uint8_t)c->color);
            plane++;
            bx--;
            if (bx == 0) {
                early = 1;
                break;
            }
            cl--;
            if (cl == 0)
                break;
        }
        if (!early) {
            aux = af_of_add(di, 1);
            di = (uint16_t)(di + 1);
        }
    }

    if (!early) {
        uint16_t bytes = (uint16_t)(bx >> 2);
        uint16_t tail = (uint16_t)(bx & 3);

        log_out16(0x3C4, 0x0F02, exp, nexp);
        while (bytes != 0) {
            bytes--;
            mem_write8(cpu, seg, di, (uint8_t)c->color);
            di = (uint16_t)(di + step);
        }
        if (tail != 0) {
            uint16_t mask = (uint16_t)((1u << tail) - 1u);
            log_out16(0x3C4, (uint16_t)((mask << 8) | 0x0002u), exp, nexp);
            mem_write8(cpu, seg, di, (uint8_t)c->color);
        }
    }

    log_out16(0x3C4, 0x0F02, exp, nexp);

    keep = (uint16_t)(c->entry_flags &
        ~(FLAG_CF | FLAG_OF | FLAG_AF | FLAG_SF | FLAG_ZF | FLAG_PF));
    if (early) {
        keep = (uint16_t)(keep | FLAG_ZF | FLAG_PF);
    } else if ((bx & 3) == 0) {
        keep = (uint16_t)(keep | FLAG_ZF | FLAG_PF);
        if (aux)
            keep = (uint16_t)(keep | FLAG_AF);
    } else {
        uint16_t shifted = (uint16_t)(0x00F0u << (bx & 3));
        if (parity8((uint8_t)shifted))
            keep = (uint16_t)(keep | FLAG_PF);
        if (aux)
            keep = (uint16_t)(keep | FLAG_AF);
    }
    *expect_flags = keep;
}

static void check(const Case *c, CPU *cpu, uint8_t *shadow_mem, CPU *shadow)
{
    Ev expect[EV_MAX];
    int nexp = 0;
    uint16_t want_flags = 0;
    uint16_t lower, seg;
    uint32_t product;
    uint32_t base;

    if (cpu->cs != SEG_091D)
        die("cs");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || cpu->ip != ENTRY_IP)
        die("sp/ip");
    if (cpu->fs != 0x3333 || cpu->gs != 0x4444 || cpu->dir != 3)
        die("untouched");
    if (cpu->ax != 0x0F02 || cpu->dx != 0x3C4)
        die("ax/dx");
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
    product = (uint32_t)c->y * (uint32_t)c->stride;
    if (mem_read16(cpu, SEG_091D, 0xA) != (uint16_t)product)
        die("row scratch");
    if (c->x0 < c->x1)
        lower = c->x0;
    else
        lower = c->x1;
    if (mem_read16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6)) != lower && c->x0 >= c->x1)
        die("swapped x");
    if (c->x0 < c->x1 &&
        mem_read16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6)) != c->x0)
        die("kept x");

    plant(shadow, shadow_mem, c);
    sim_line(shadow, c, expect, &nexp, &want_flags);
    if (cpu->flags != want_flags) {
        fprintf(stderr, "case %d: flags %04x vs %04x\n",
            g_case, cpu->flags, want_flags);
        exit(1);
    }
    if (g_nlog != nexp || memcmp(g_log, expect, (size_t)nexp * sizeof(Ev)) != 0)
        die("ports");
    if (c->ret_ip != 0 && c->ret_ip != 0xFFFF) {
        if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip)
            die("live retf");
    } else if (g_dispatches != 0) {
        die("unexpected dispatch");
    }

    seg = window_seg(c, c->window);
    if ((uint16_t)(product >> 16) == 1)
        seg = (uint16_t)(seg + 0x1000);
    base = (uint32_t)seg << 4;
    if (memcmp(cpu->mem + base, shadow_mem + base, 0x10000) != 0)
        die("window bytes");
}

static int same_cpu(const CPU *a, const CPU *b)
{
    CPU ca = *a;
    CPU cb = *b;

    ca.mem = NULL;
    cb.mem = NULL;
    return memcmp(&ca, &cb, sizeof ca) == 0;
}

enum { MAX_CASES = 1600 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;

    memset(&c, 0, sizeof c);
    c.window = 0;
    c.x0 = 0;
    c.x1 = 7;
    c.y = 1;
    c.color = 0x00AB;
    c.stride = 8;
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
    static const uint16_t xs0[] = {0, 1, 2, 3, 5, 7};
    static const uint16_t xs1[] = {0, 1, 4, 8, 0x10};
    static const uint16_t wins[] = {0, 1, 2};
    static const uint16_t ys[] = {0, 1, 3};
    static const uint16_t strides[] = {8, 0x50};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    uint8_t *mem_s = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b, cpu_s;
    int a, b, w, y, s, f, n;
    Case extra;

    if (!mem_a || !mem_b || !mem_s)
        die("alloc");

    for (a = 0; a < 6; a++)
    for (b = 0; b < 5; b++)
    for (w = 0; w < 3; w++)
    for (y = 0; y < 3; y++)
    for (s = 0; s < 2; s++)
    for (f = 0; f < 2; f++) {
        Case c = base();
        c.x0 = xs0[a];
        c.x1 = xs1[b];
        c.window = wins[w];
        c.y = ys[y];
        c.stride = strides[s];
        c.entry_flags = flagw[f];
        add(c);
    }

    extra = base();
    extra.gc = 0x00;
    add(extra);
    extra.gc = 0x03;
    add(extra);
    extra.gc = 0x0B;
    add(extra);

    extra = base();
    extra.color = 0x12AB;
    add(extra);
    extra.color = 0x0000;
    add(extra);
    extra.color = 0x00FF;
    add(extra);

    extra = base();
    extra.y = 205;
    extra.stride = 0x140;
    extra.x0 = 4;
    extra.x1 = 8;
    add(extra);
    extra.entry_flags = FLAG_DF;
    add(extra);
    extra = base();
    extra.y = 410;
    extra.stride = 0x140;
    extra.x0 = 1;
    extra.x1 = 9;
    add(extra);

    extra = base();
    extra.y = 2;
    extra.stride = 0x8000;
    extra.x0 = 2;
    extra.x1 = 6;
    add(extra);
    extra.y = 4;
    add(extra);

    extra = base();
    extra.y = 0xFFFF;
    extra.stride = 2;
    extra.x0 = 0;
    extra.x1 = 3;
    add(extra);

    extra = base();
    extra.x0 = 0;
    extra.x1 = 0xFFFF;
    extra.y = 0;
    extra.stride = 8;
    add(extra);
    extra.entry_flags = FLAG_DF;
    add(extra);
    extra.x0 = 0xFFFF;
    extra.x1 = 0;
    extra.entry_flags = 0;
    add(extra);

    extra = base();
    extra.stride = 0;
    extra.y = 4;
    extra.x0 = 3;
    extra.x1 = 3;
    add(extra);

    extra = base();
    extra.x0 = 0;
    extra.x1 = 4;
    extra.entry_flags = FLAG_DF;
    add(extra);
    extra.x0 = 1;
    extra.x1 = 11;
    add(extra);

    extra = base();
    extra.ret_ip = 0x1234;
    extra.ret_cs = 0x5678;
    add(extra);
    extra.ret_ip = 0;
    add(extra);

    extra = base();
    extra.entry_flags = (uint16_t)(FLAG_DF | FLAG_IF | FLAG_AF | 0x0002 | 0x0008);
    add(extra);
    extra.x0 = 1;
    extra.x1 = 1;
    add(extra);
    extra.x0 = 2;
    extra.x1 = 6;
    add(extra);

    extra = base();
    extra.window = 2;
    extra.x0 = 6;
    extra.x1 = 1;
    extra.y = 2;
    extra.stride = 0x50;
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
        fn_09570_lifted(&cpu_a);
        check(c, &cpu_a, mem_s, &cpu_s);
        memcpy(first, g_log, sizeof first);
        first_n = g_nlog;
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_09570(&cpu_b);
        check(c, &cpu_b, mem_s, &cpu_s);
        if (g_nlog != first_n || g_dispatches != first_d ||
            g_disp_cs != first_cs || g_disp_ip != first_ip ||
            memcmp(first, g_log, sizeof g_log) != 0)
            die("log mismatch");
        if (!same_cpu(&cpu_a, &cpu_b)) {
            fprintf(stderr,
                "case %d: cpu ax %04x/%04x bx %04x/%04x cx %04x/%04x dx %04x/%04x "
                "fl %04x/%04x si %04x/%04x di %04x/%04x bp %04x/%04x "
                "ds %04x/%04x es %04x/%04x cs %04x/%04x sp %04x/%04x\n",
                g_case,
                cpu_a.ax, cpu_b.ax, cpu_a.bx, cpu_b.bx,
                cpu_a.cx, cpu_b.cx, cpu_a.dx, cpu_b.dx,
                cpu_a.flags, cpu_b.flags,
                cpu_a.si, cpu_b.si, cpu_a.di, cpu_b.di,
                cpu_a.bp, cpu_b.bp,
                cpu_a.ds, cpu_b.ds, cpu_a.es, cpu_b.es,
                cpu_a.cs, cpu_b.cs, cpu_a.sp, cpu_b.sp);
            exit(1);
        }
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
    free(mem_s);
    return 0;
}
