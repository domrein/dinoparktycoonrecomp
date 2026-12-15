/*
 * Fidelity test for fn_09A10. The lifted body is renamed fn_09A10_lifted.
 * Full CPU (except the mem pointer), full memory, the port log, and the
 * retf dispatch are compared. An independent check covers the signed
 * clip at 0xC8, the fixed destination step 0x50, the source stride, the
 * 0x1000 segment bump, the mask 0xFC, and the map-mask word 0x0F02.
 * 0xC8, 0x50, and the stride were not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_09A10_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09A10");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_09A10_000032;  /* jle 0x0032 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* sub ax, word ss:[bp+0xE] */
    mem_write16(cpu, SEG_091D, 0x1E, (uint16_t)(cpu->ax)); /* mov word cs:[0x1E], ax */
L_fn_09A10_000032:;
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->cx = (uint16_t)(cpu->ds);           /* mov cx, ds */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->cx)); /* add dx, cx */
    cpu->ds = (uint16_t)(cpu->dx);           /* mov ds, dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(0x50);              /* mov cx, 0x50 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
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
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1E)); /* mov bx, word cs:[0x1E] */
L_fn_09A10_000094:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(flags_adc(cpu, cpu->di, 0x50, 16)); /* adc di, 0x50 */
    cpu->flags &= ~FLAG_CF;                  /* clc */
    cpu->si = (uint16_t)(flags_adc(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x2C), 16)); /* adc si, word cs:[0x2C] */
    if (cc_ae(cpu)) goto L_fn_09A10_0000B2;  /* jae 0x00B2 */
    cpu->cx = (uint16_t)(cpu->ds);           /* mov cx, ds */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, 0x1000)); /* add cx, 0x1000 */
    cpu->ds = (uint16_t)(cpu->cx);           /* mov ds, cx */
L_fn_09A10_0000B2:;
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_09A10_000094;  /* jne 0x0094 */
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
    uint16_t src_x, src_y, dst_win, dst_x, dst_y, width, height, stride;
    uint16_t seg0, seg1, seg2;
    uint8_t gc;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, FILL = 0x5000, ENTRY_IP = 0x0840 };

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
    mem_write16(cpu, SEG_091D, 0x1C, 0xABCD);
    mem_write16(cpu, SEG_091D, 0x1E, 0xEF01);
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
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->src_x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->src_y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->dst_win);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->dst_x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->dst_y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 14), c->width);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 16), c->height);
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

static uint16_t clipped_rows(const Case *c)
{
    uint16_t sum = (uint16_t)(c->height + c->dst_y);
    if ((int16_t)sum <= (int16_t)0xC8)
        return c->height;
    return (uint16_t)(0xC8 - c->dst_y);
}

static void expect_ports(const Case *c)
{
    uint16_t masked = (uint16_t)((c->gc & 0xFC) | 1);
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

typedef struct {
    uint16_t cx;
    int cf;
} ExitBits;

static ExitBits sim_copy(CPU *cpu, const Case *c)
{
    uint16_t bytes = (uint16_t)(c->width >> 2);
    uint16_t rows = clipped_rows(c);
    uint32_t prod = (uint32_t)c->src_y * c->stride;
    uint16_t ds = (uint16_t)(c->seg2 + (uint16_t)(prod >> 16));
    uint16_t es = window_seg(c, c->dst_win);
    uint16_t si = (uint16_t)((uint16_t)(c->src_x >> 2) + (uint16_t)prod);
    uint16_t di = (uint16_t)((uint16_t)(c->dst_x >> 2) + (uint16_t)((uint32_t)c->dst_y * 0x50));
    int step = (c->entry_flags & FLAG_DF) ? -1 : 1;
    uint32_t left = rows == 0 ? 65536u : rows;
    int cf = 0;
    ExitBits out;

    out.cx = 0;
    out.cf = 0;
    while (left != 0) {
        uint16_t n = bytes;
        uint32_t sum;
        left--;
        while (n != 0) {
            n--;
            mem_write8(cpu, es, di, mem_read8(cpu, ds, si));
            si = (uint16_t)(si + step);
            di = (uint16_t)(di + step);
        }
        si = (uint16_t)(si - (uint16_t)(step * (int)bytes));
        di = (uint16_t)(di - (uint16_t)(step * (int)bytes));
        sum = (uint32_t)di + 0x50u + (uint32_t)cf;
        di = (uint16_t)sum;
        sum = (uint32_t)si + c->stride;
        si = (uint16_t)sum;
        if (sum > 0xFFFF) {
            sum = (uint32_t)ds + 0x1000u;
            out.cf = sum > 0xFFFF;
            ds = (uint16_t)sum;
            out.cx = ds;
        } else {
            out.cf = 0;
            out.cx = 0;
        }
        cf = out.cf;
    }
    return out;
}

static void check(const Case *c, CPU *cpu, uint8_t *shadow_mem, CPU *shadow)
{
    uint16_t rows = clipped_rows(c);
    uint16_t masked = (uint16_t)((c->gc & 0xFC) | 1);
    uint16_t dest = window_seg(c, c->dst_win);
    uint32_t base;
    ExitBits bits;
    uint16_t keep;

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
    if (mem_read16(cpu, SEG_091D, 0x2C) != c->stride)
        die("stride");
    if (mem_read16(cpu, SEG_091D, 0x1C) != (uint16_t)(c->width >> 2))
        die("width scratch");
    if (mem_read16(cpu, SEG_091D, 0x1E) != rows)
        die("height scratch");
    if (cpu->ax != (uint16_t)(0x0F00 | masked) || cpu->dx != 0x3CF || cpu->bx != 0) {
        fprintf(stderr, "case %d: ax %04x dx %04x bx %04x\n",
            g_case, cpu->ax, cpu->dx, cpu->bx);
        exit(1);
    }
    expect_ports(c);

    plant(shadow, shadow_mem, c);
    bits = sim_copy(shadow, c);
    if (cpu->cx != bits.cx)
        die("cx");
    keep = (uint16_t)(c->entry_flags &
        ~(FLAG_CF | FLAG_OF | FLAG_AF | FLAG_SF | FLAG_ZF | FLAG_PF));
    keep = (uint16_t)(keep | FLAG_ZF | FLAG_PF);
    if (bits.cf)
        keep = (uint16_t)(keep | FLAG_CF);
    if (cpu->flags != keep) {
        fprintf(stderr, "case %d: flags %04x vs %04x\n", g_case, cpu->flags, keep);
        exit(1);
    }
    if (c->ret_ip != 0 && c->ret_ip != 0xFFFF) {
        if (g_dispatches != 1 || g_disp_cs != c->ret_cs || g_disp_ip != c->ret_ip)
            die("live retf");
    } else if (g_dispatches != 0) {
        die("unexpected dispatch");
    }
    base = (uint32_t)dest << 4;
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

enum { MAX_CASES = 800 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.src_x = 4;
    c.src_y = 1;
    c.dst_win = 0;
    c.dst_x = 8;
    c.dst_y = 2;
    c.width = 8;
    c.height = 1;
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
    static const uint16_t widths[] = {0, 4, 5};
    static const uint16_t src_xs[] = {0, 0xFFFF};
    static const uint16_t src_ys[] = {0, 1};
    static const uint16_t dst_ys[] = {0, 10};
    static const uint16_t heights[] = {1, 2};
    static const uint16_t strides[] = {8, 0x50};
    static const uint16_t wins[] = {0, 1};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    uint8_t *mem_s = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b, cpu_s;
    int wi, sx, sy, dy, hi, st, dw, fi, n;
    Case extra;

    if (!mem_a || !mem_b || !mem_s)
        die("alloc");

    for (wi = 0; wi < 3; wi++)
    for (sx = 0; sx < 2; sx++)
    for (sy = 0; sy < 2; sy++)
    for (dy = 0; dy < 2; dy++)
    for (hi = 0; hi < 2; hi++)
    for (st = 0; st < 2; st++)
    for (dw = 0; dw < 2; dw++)
    for (fi = 0; fi < 2; fi++) {
        Case c = base();
        c.width = widths[wi];
        c.src_x = src_xs[sx];
        c.src_y = src_ys[sy];
        c.dst_y = dst_ys[dy];
        c.height = heights[hi];
        c.stride = strides[st];
        c.dst_win = wins[dw];
        c.entry_flags = flagw[fi];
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
    extra.dst_y = 150;
    extra.height = 100;
    extra.width = 4;
    extra.stride = 8;
    extra.src_y = 0;
    extra.src_x = 0;
    add(extra);

    extra = base();
    extra.dst_y = 0;
    extra.height = 0xC8;
    extra.width = 4;
    extra.stride = 4;
    extra.src_y = 0;
    extra.src_x = 0;
    extra.dst_x = 0;
    add(extra);

    extra = base();
    extra.dst_y = 0x40;
    extra.height = 0x88;
    extra.width = 0;
    extra.src_y = 0;
    extra.src_x = 0;
    add(extra);

    extra = base();
    extra.dst_y = 0;
    extra.height = 0x8000;
    extra.width = 0;
    extra.src_y = 0;
    extra.src_x = 0;
    add(extra);

    extra = base();
    extra.dst_y = 0xFFFF;
    extra.height = 1;
    extra.width = 4;
    extra.stride = 2;
    extra.src_y = 0xFFFF;
    extra.src_x = 0;
    extra.dst_x = 0;
    add(extra);
    extra.entry_flags = FLAG_DF;
    add(extra);

    extra = base();
    extra.height = 0;
    extra.width = 0;
    extra.dst_y = 0;
    extra.src_y = 0;
    extra.src_x = 0;
    extra.stride = 8;
    add(extra);

    extra = base();
    extra.dst_y = 0xC8;
    extra.height = 5;
    extra.width = 0;
    extra.src_y = 0;
    extra.src_x = 0;
    add(extra);

    extra = base();
    extra.stride = 0x8000;
    extra.src_x = 0;
    extra.src_y = 0;
    extra.dst_x = 0;
    extra.dst_y = 0;
    extra.width = 4;
    extra.height = 3;
    add(extra);

    extra = base();
    extra.seg2 = 0xF000;
    extra.stride = 0x8000;
    extra.src_x = 0;
    extra.src_y = 1;
    extra.dst_x = 0;
    extra.dst_y = 0;
    extra.width = 4;
    extra.height = 3;
    extra.dst_win = 0;
    add(extra);

    extra = base();
    extra.src_y = 0x100;
    extra.stride = 0x100;
    extra.src_x = 0;
    extra.width = 4;
    extra.height = 1;
    extra.dst_y = 0;
    extra.dst_x = 0;
    add(extra);

    extra = base();
    extra.width = 0xFFFF;
    extra.height = 1;
    extra.stride = 4;
    extra.src_x = 0;
    extra.src_y = 0;
    extra.dst_x = 0;
    extra.dst_y = 0;
    add(extra);

    extra = base();
    extra.dst_win = 2;
    extra.src_x = 4;
    extra.dst_x = 4;
    extra.src_y = 1;
    extra.dst_y = 1;
    extra.width = 8;
    extra.height = 2;
    add(extra);

    extra = base();
    extra.stride = 0;
    extra.width = 4;
    extra.height = 2;
    extra.src_y = 0;
    extra.dst_y = 0;
    add(extra);

    extra = base();
    extra.ret_ip = 0x1234;
    extra.ret_cs = 0x5678;
    add(extra);
    extra.ret_ip = 0;
    add(extra);

    extra = base();
    extra.entry_flags = 0x0CD5;
    add(extra);

    extra = base();
    extra.dst_x = 0xFFFF;
    extra.width = 4;
    extra.height = 1;
    add(extra);
    extra.entry_flags = FLAG_DF;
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
        fn_09A10_lifted(&cpu_a);
        check(c, &cpu_a, mem_s, &cpu_s);
        memcpy(first, g_log, sizeof first);
        first_n = g_nlog;
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_09A10(&cpu_b);
        check(c, &cpu_b, mem_s, &cpu_s);
        if (g_nlog != first_n || g_dispatches != first_d ||
            g_disp_cs != first_cs || g_disp_ip != first_ip ||
            memcmp(first, g_log, sizeof g_log) != 0)
            die("log mismatch");
        if (!same_cpu(&cpu_a, &cpu_b)) {
            fprintf(stderr,
                "case %d: ax %04x/%04x bx %04x/%04x cx %04x/%04x dx %04x/%04x fl %04x/%04x\n",
                g_case, cpu_a.ax, cpu_b.ax, cpu_a.bx, cpu_b.bx,
                cpu_a.cx, cpu_b.cx, cpu_a.dx, cpu_b.dx, cpu_a.flags, cpu_b.flags);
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
