/*
 * fn_09429_test.c - fidelity test for fn_09429 (linear 0x09429).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_09429_test \
 *          src/recomp/set_virtual_width.c src/recomp/fn_09429_test.c
 * No window, no game image, no SDL.
 *
 * The lifted body below is copied verbatim from src/recomp/gen/recomp_005.c
 * (only the function name differs). Both runs share a scripted port-in
 * sequence. Compared afterwards: registers, flags, SP, memory, dispatch,
 * and the port log. With DF clear the stride and the window table are also
 * checked against the width/height formula.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long g_dispatched;
static unsigned g_disp_seg, g_disp_off;
int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatched++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

enum { LOG_MAX = 64 };
typedef struct { char kind; uint16_t port; uint16_t val; } PortOp;
static PortOp g_log[LOG_MAX];
static int g_nlog;
static int g_in_n;
static int g_log_overflow;

static const uint8_t g_inscript[] = { 0x00, 0xFF, 0xA5, 0x5A, 0x12, 0xEF, 0x40, 0x10 };

static void log_op(char kind, uint16_t port, uint16_t val)
{
    if (g_nlog < LOG_MAX)
        g_log[g_nlog++] = (PortOp){ kind, port, val };
    else
        g_log_overflow++;
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    (void)cpu;
    uint8_t v = g_inscript[g_in_n % (int)(sizeof g_inscript)];
    g_in_n++;
    log_op('i', port, v);
    return v;
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val)
{
    (void)cpu;
    log_op('o', port, val);
}

void port_out16(CPU *cpu, uint16_t port, uint16_t val)
{
    (void)cpu;
    log_op('O', port, val);
}

uint16_t port_in16(CPU *cpu, uint16_t port)
{
    (void)cpu;
    log_op('I', port, 0);
    return 0;
}

/* ---- lifted body, verbatim (only the function name differs) ---- */
void fn_09429_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09429");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->di);                    /* push di */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    mem_write16(cpu, SEG_091D, 0x2C, (uint16_t)(cpu->ax)); /* mov word cs:[0x2C], ax */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->al = (uint8_t)(0x13);               /* mov al, 0x13 */
    cpu->dx = (uint16_t)(0x3D4);             /* mov dx, 0x3D4 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_09429_000080;   /* je 0x0080 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ah = (uint8_t)(cpu->bl);            /* mov ah, bl */
    cpu->al = (uint8_t)(0x18);               /* mov al, 0x18 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(0x7);                /* mov al, 0x7 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    cpu->bl = (uint8_t)(cpu->bh);            /* mov bl, bh */
    { uint8_t _r = cpu->bl & 0x10; flags_logic8(cpu, _r); cpu->bl = (uint8_t)(_r); } /* and bl, 0x10 */
    { uint8_t _r = cpu->al & 0xEF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xEF */
    { uint8_t _r = cpu->al | cpu->bl; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bl */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->al = (uint8_t)(0x9);                /* mov al, 0x9 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _v = cpu->bh; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->bh = (uint8_t)(_r); } } /* shl bh, 0x1 */
    { uint8_t _r = cpu->bh & 0x40; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* and bh, 0x40 */
    { uint8_t _r = cpu->al & 0xBF; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xBF */
    { uint8_t _r = cpu->al | cpu->bh; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, bh */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    { uint8_t _r = cpu->al | 0x20; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x20 */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x10);               /* mov al, 0x10 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->al = (uint8_t)(cpu->ah);            /* mov al, ah */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->dx = (uint16_t)(0x3C0);             /* mov dx, 0x3C0 */
    cpu->al = (uint8_t)(0x20);               /* mov al, 0x20 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov cx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->cx, 0xC8);         /* cmp cx, 0xC8 */
    if (cc_le(cpu)) goto L_fn_09429_000089;  /* jle 0x0089 */
L_fn_09429_000080:;
    cpu->bx = (uint16_t)(0xA000);            /* mov bx, 0xA000 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
    goto L_fn_09429_0000A9;                  /* jmp 0x00A9 */
L_fn_09429_000089:;
    cpu->ax = (uint16_t)(0xC9);              /* mov ax, 0xC9 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov bx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
    if (cc_e(cpu)) goto L_fn_09429_00009D;   /* je 0x009D */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
L_fn_09429_00009D:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA000)); /* add ax, 0xA000 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
L_fn_09429_0000A9:;
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    flags_logic16(cpu, cpu->ax & 0xF);       /* test ax, 0xF */
    if (cc_e(cpu)) goto L_fn_09429_0000B6;   /* je 0x00B6 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
L_fn_09429_0000B6:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->cx = (uint16_t)(cpu->ax);           /* mov cx, ax */
    push16(cpu, SEG_091D);                   /* push cs */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(0x2E);              /* mov di, 0x2E */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
    mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}
/* ---- end lifted body ---- */

static uint32_t rng = 0x09429u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG  0x5000
#define SP_IN   0x2000

static uint8_t *m1, *m2;
static long cases, failed;

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->eax == b->eax && a->ebx == b->ebx && a->ecx == b->ecx && a->edx == b->edx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip && a->flags == b->flags &&
           a->dir == b->dir && a->halted == b->halted;
}

static int same_log(const PortOp *a, int na, const PortOp *b, int nb)
{
    if (na != nb)
        return 0;
    for (int i = 0; i < na; i++)
        if (a[i].kind != b[i].kind || a[i].port != b[i].port || a[i].val != b[i].val)
            return 0;
    return 1;
}

static long run(void (*fn)(CPU *), CPU *cpu, unsigned *seg, unsigned *off,
                PortOp *saved, int *nsaved)
{
    g_dispatched = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
    g_nlog = 0;
    g_in_n = 0;
    g_log_overflow = 0;
    fn(cpu);
    *nsaved = g_nlog;
    memcpy(saved, g_log, (size_t)g_nlog * sizeof(PortOp));
    *seg = g_disp_seg;
    *off = g_disp_off;
    return g_dispatched;
}

/* Independent of both bodies. DF must be clear; stosw then walks forward. */
static void expect_table(uint16_t width, uint16_t windows, uint16_t height,
                         uint16_t *stride, uint16_t *base, uint16_t *step)
{
    *stride = (uint16_t)(width >> 2);
    if (height == 0 || (int16_t)height > 200) {
        *base = 0xA000;
    } else {
        uint16_t rows = (uint16_t)(0xC9 - height);
        uint16_t prod = (uint16_t)(rows * *stride);
        if (prod & 0xF)
            prod = (uint16_t)(prod + 0x10);
        *base = (uint16_t)((prod >> 4) + 0xA000);
    }
    uint16_t prod = (uint16_t)(*stride * windows);
    if (prod & 0xF)
        prod = (uint16_t)(prod + 0x10);
    *step = (uint16_t)(prod >> 4);
}

static void check(uint16_t width, uint16_t windows, uint16_t height,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    CPU a, b;
    PortOp log_l[LOG_MAX], log_c[LOG_MAX];
    int n_l = 0, n_c = 0;
    cases++;
    memset(m1, 0, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.eax = rnd32(); a.ebx = rnd32(); a.ecx = rnd32(); a.edx = rnd32();
    a.si = rnd16(); a.di = rnd16(); a.bp = rnd16();
    a.ds = rnd16(); a.es = rnd16(); a.fs = rnd16(); a.gs = rnd16();
    a.cs = rnd16(); a.ip = rnd16(); a.dir = rnd16() & 1;
    a.flags = flags;
    a.halted = 0;
    for (uint16_t o = (uint16_t)(SP_IN - 0x30); o < SP_IN; o++)
        m1[seg_off(SS_SEG, o)] = (uint8_t)rnd16();
    mem_write16(&a, SEG_091D, 0x2C, 0xBBBB);

    push16(&a, height);
    push16(&a, windows);
    push16(&a, width);
    push16(&a, ret_cs);
    push16(&a, ret_ip);

    uint16_t sp_entry = a.sp;
    uint16_t si = a.si, di = a.di, bp = a.bp, ds = a.ds;

    memcpy(m2, m1, MEM_SIZE);
    b = a;
    b.mem = m2;

    unsigned seg_l = 0, off_l = 0, seg_c = 0, off_c = 0;
    long disp_l = run(fn_09429_lifted, &a, &seg_l, &off_l, log_l, &n_l);
    long disp_c = run(fn_09429, &b, &seg_c, &off_c, log_c, &n_c);

    int bad = 0;
    if (!same_cpu(&a, &b) || memcmp(m1, m2, MEM_SIZE) != 0 ||
        !same_log(log_l, n_l, log_c, n_c) || g_log_overflow ||
        disp_l != disp_c || seg_l != seg_c || off_l != off_c)
        bad = 1;
    if (a.sp != (uint16_t)(sp_entry + 4) || a.si != si || a.di != di ||
        a.bp != bp || a.ds != ds || a.es != SEG_091D || a.cs != SEG_091D)
        bad = 1;
    long want_disp = (ret_ip != 0 && ret_ip != 0xFFFF) ? 1 : 0;
    if (disp_l != want_disp || (want_disp && (seg_l != ret_cs || off_l != ret_ip)))
        bad = 1;

    if ((flags & FLAG_DF) == 0) {
        uint16_t stride, base, step;
        expect_table(width, windows, height, &stride, &base, &step);
        if (mem_read16(&a, SEG_091D, 0x2C) != stride)
            bad = 1;
        uint16_t got[5];
        for (int i = 0; i < 5; i++)
            got[i] = mem_read16(&a, SEG_091D, (uint16_t)(0x2E + 2 * i));
        if (got[0] != base || got[1] != (uint16_t)(base + step) ||
            got[2] != (uint16_t)(base + 2 * step) ||
            got[3] != (uint16_t)(base + 3 * step) || got[4] != 0xA000)
            bad = 1;
        /* Height 0 is every live caller: one CRTC offset write, no attribute port. */
        if (height == 0) {
            int saw_crtc = 0, saw_attr = 0;
            for (int i = 0; i < n_l; i++) {
                if (log_l[i].kind == 'O' && log_l[i].port == 0x3D4)
                    saw_crtc++;
                if (log_l[i].port == 0x3C0)
                    saw_attr++;
            }
            uint16_t crtc = (uint16_t)((((width >> 3) & 0xFF) << 8) | 0x13);
            if (saw_crtc != 1 || saw_attr != 0 || log_l[0].kind != 'O' ||
                log_l[0].port != 0x3D4 || log_l[0].val != crtc)
                bad = 1;
        }
    }

    if (bad) {
        failed++;
        if (failed <= 6) {
            printf("fail w=%04X win=%04X h=%04X fl=%04X ret=%04X:%04X\n",
                   width, windows, height, flags, ret_cs, ret_ip);
            printf("  lift ax=%04X bx=%04X cx=%04X dx=%04X sp=%04X fl=%04X es=%04X di=%04X ports=%d\n",
                   a.ax, a.bx, a.cx, a.dx, a.sp, a.flags, a.es, a.di, n_l);
            printf("  host ax=%04X bx=%04X cx=%04X dx=%04X sp=%04X fl=%04X es=%04X di=%04X ports=%d\n",
                   b.ax, b.bx, b.cx, b.dx, b.sp, b.flags, b.es, b.di, n_c);
            if (!same_log(log_l, n_l, log_c, n_c)) {
                int n = n_l > n_c ? n_l : n_c;
                for (int i = 0; i < n && i < 12; i++) {
                    PortOp L = i < n_l ? log_l[i] : (PortOp){ '?', 0, 0 };
                    PortOp C = i < n_c ? log_c[i] : (PortOp){ '?', 0, 0 };
                    if (L.kind != C.kind || L.port != C.port || L.val != C.val)
                        printf("  port[%d] lift %c %04X=%04X host %c %04X=%04X\n",
                               i, L.kind, L.port, L.val, C.kind, C.port, C.val);
                }
            }
            if (memcmp(m1, m2, MEM_SIZE) != 0) {
                for (size_t i = 0; i < MEM_SIZE; i++) {
                    if (m1[i] != m2[i]) {
                        printf("  mem[0x%zX] lift=%02X host=%02X\n", i, m1[i], m2[i]);
                        break;
                    }
                }
            }
        }
    }
}

int main(void)
{
    static const uint16_t widths[] = { 0, 1, 8, 0x140, 0x141, 0x280, 0xFFFF };
    static const uint16_t windows[] = { 0, 1, 0xC8, 0xC9, 0xFFFF };
    static const uint16_t heights[] = { 0, 1, 2, 0xC7, 0xC8, 0xC9, 0xFFFF, 0x8000 };
    static const uint16_t flagsets[] = { 0, FLAG_DF, FLAG_AF, (uint16_t)(FLAG_DF | FLAG_AF) };
    static const uint16_t rets[] = { 0xFFFF, 0, 0x1234 };

    m1 = calloc(1, MEM_SIZE);
    m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) {
        printf("fn_09429: out of memory\n");
        return 1;
    }

    for (unsigned w = 0; w < sizeof widths / sizeof widths[0]; w++)
        for (unsigned n = 0; n < sizeof windows / sizeof windows[0]; n++)
            for (unsigned h = 0; h < sizeof heights / sizeof heights[0]; h++)
                for (unsigned f = 0; f < sizeof flagsets / sizeof flagsets[0]; f++)
                    for (unsigned r = 0; r < sizeof rets / sizeof rets[0]; r++)
                        check(widths[w], windows[n], heights[h], flagsets[f], rets[r], 0x091D);

    for (int i = 0; i < 2000; i++) {
        uint16_t ret = rnd16();
        if ((i % 5) == 0) ret = 0xFFFF;
        if ((i % 5) == 1) ret = 0;
        uint16_t fl = rnd16();
        if ((i % 7) == 0) fl = (uint16_t)(fl | FLAG_DF);
        check(rnd16(), rnd16(), rnd16(), fl, ret, rnd16());
    }

    free(m1);
    free(m2);
    if (failed) {
        printf("fn_09429: %ld failure(s) in %ld cases\n", failed, cases);
        return 1;
    }
    printf("fn_09429: ok, %ld cases\n", cases);
    return 0;
}
