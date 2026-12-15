/*
 * Fidelity test for fn_0A207. The lifted body is renamed fn_0A207_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the bitmap stride at cs:[0x1C],
 * the 4-byte header skip, the high word times 0x1000, the paragraph
 * normalize, the shift-plus-byteswap destination, the signed 0xC8 clip,
 * the leading odd byte, and the 0x140 row step. 0xA000, 0xC8, and 0x140
 * were not replaced.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0A207_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A207");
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
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
L_fn_0A207_000028:;
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0A207_00002F;  /* jne 0x002F */
    goto L_fn_0A207_000039;                  /* jmp 0x0039 */
    /* nop */                                /* nop */
L_fn_0A207_00002F:;
    cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    RECOMP_TICK(cpu);
    goto L_fn_0A207_000028;                  /* jmp 0x0028 */
L_fn_0A207_000039:;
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
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov bx, word ss:[bp+0x14] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov cx, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->bx)); /* add cx, bx */
    flags_cmp16(cpu, cpu->cx, 0xC8);         /* cmp cx, 0xC8 */
    if (cc_l(cpu)) goto L_fn_0A207_000085;   /* jl 0x0085 */
    cpu->bx = (uint16_t)(0xC8);              /* mov bx, 0xC8 */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* sub bx, word ss:[bp+0xC] */
L_fn_0A207_000085:;
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_ne(cpu)) goto L_fn_0A207_00008C;  /* jne 0x008C */
    goto L_fn_0A207_0000C5;                  /* jmp 0x00C5 */
    /* nop */                                /* nop */
L_fn_0A207_00008C:;
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov cx, word ss:[bp+0x12] */
    flags_logic16(cpu, cpu->cx & 0x1);       /* test cx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_0A207_00009A;  /* jne 0x009A */
    goto L_fn_0A207_00009B;                  /* jmp 0x009B */
    /* nop */                                /* nop */
L_fn_0A207_00009A:;
    mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
L_fn_0A207_00009B:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C))); /* add si, word cs:[0x1C] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x140)); /* add di, 0x140 */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
    push16(cpu, cpu->bx);                    /* push bx */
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
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    RECOMP_TICK(cpu);
    goto L_fn_0A207_000085;                  /* jmp 0x0085 */
L_fn_0A207_0000C5:;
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

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, ENTRY_IP = 0x1037 };
enum { SRC_LO = 0x20000u, SRC_HI = 0x50000u };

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
    cpu->ip = ENTRY_IP;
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

static uint8_t orig_byte(const uint8_t *orig, uint16_t seg, uint16_t off)
{
    return orig[seg_off(seg, off)];
}

static uint16_t orig_word(const uint8_t *orig, uint16_t seg, uint16_t off)
{
    uint32_t addr = seg_off(seg, off);
    return (uint16_t)(orig[addr] | (orig[addr + 1] << 8));
}

static void check(const Case *c, CPU *cpu, const uint8_t *orig)
{
    uint16_t ds = c->src_seg;
    uint16_t si = c->src_off;
    uint16_t stride = orig_word(orig, c->src_seg, c->src_off);
    uint32_t prod = (uint32_t)c->src_y * c->stride;
    uint16_t high = (uint16_t)(prod >> 16);
    uint16_t sum, rows, di, final_ds, para, new_ds;
    int clipped, last_af, af_bit, step_b, step_w;
    uint16_t preserved = (uint16_t)~(FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF |
        FLAG_SF | FLAG_OF);
    static uint8_t exp[0x10002];
    uint32_t i;

    if (stride != c->stride)
        die("stride word");
    if (mem_read16(cpu, SEG_091D, 0x1C) != c->stride)
        die("cs:[0x1C]");

    si = (uint16_t)(si + 4);
    si = (uint16_t)(si + (uint16_t)prod);
    si = (uint16_t)(si + c->src_x);
    while (high != 0) {
        ds = (uint16_t)(ds + 0x1000);
        high--;
    }
    para = (uint16_t)((si & 0xFFF0) >> 4);
    ds = (uint16_t)(ds + para);
    si = (uint16_t)(si & 0xF);

    di = (uint16_t)((uint16_t)(c->y << 6) +
        (uint16_t)((c->y << 8) | (c->y >> 8)));
    di = (uint16_t)(di + c->x);
    sum = (uint16_t)(c->src_y + c->rows);
    clipped = (int16_t)sum >= (int16_t)0xC8;
    rows = clipped ? (uint16_t)(0xC8 - c->src_y) : c->rows;
    memcpy(exp, orig + 0xA0000u, sizeof exp);
    step_b = (c->entry_flags & FLAG_DF) ? -1 : 1;
    step_w = (c->entry_flags & FLAG_DF) ? -2 : 2;
    last_af = 0;
    final_ds = ds;

    if (rows != 0) {
        uint16_t left = rows;
        do {
            uint16_t csi = si;
            uint16_t cdi = di;
            uint16_t cx = c->width;
            if (cx & 1) {
                uint32_t addr = seg_off(0xA000, cdi);
                exp[addr - 0xA0000u] = orig_byte(orig, ds, csi);
                csi = (uint16_t)(csi + step_b);
                cdi = (uint16_t)(cdi + step_b);
            }
            cx = (uint16_t)(cx >> 1);
            while (cx != 0) {
                uint32_t addr = seg_off(0xA000, cdi);
                uint16_t word = orig_word(orig, ds, csi);
                exp[addr - 0xA0000u] = (uint8_t)word;
                exp[addr - 0xA0000u + 1] = (uint8_t)(word >> 8);
                csi = (uint16_t)(csi + step_w);
                cdi = (uint16_t)(cdi + step_w);
                cx--;
            }
            si = (uint16_t)(si + stride);
            di = (uint16_t)(di + 0x140);
            para = (uint16_t)((si & 0xFFF0) >> 4);
            new_ds = (uint16_t)(ds + para);
            last_af = (para ^ ds ^ new_ds) & 0x10;
            ds = new_ds;
            si = (uint16_t)(si & 0xF);
            final_ds = ds;
            left--;
        } while (left != 0);
    }

    for (i = 0; i < sizeof exp; i++) {
        if (cpu->mem[0xA0000u + i] != exp[i]) {
            fprintf(stderr, "case %d: vga +0x%x got %02x exp %02x\n",
                g_case, (unsigned)i, cpu->mem[0xA0000u + i], exp[i]);
            exit(1);
        }
    }

    if (cpu->cs != SEG_091D)
        die("cs");
    if (cpu->bx != 0 || cpu->dx != 0)
        die("bx/dx");
    if (rows == 0) {
        if (cpu->ax != c->x || cpu->cx != sum)
            die("ax/cx idle");
        if (clipped) {
            uint16_t result = (uint16_t)(0xC8 - c->src_y);
            af_bit = (0xC8 ^ c->src_y ^ result) & 0x10;
        } else {
            uint16_t result = (uint16_t)(sum - 0xC8);
            af_bit = (sum ^ 0xC8 ^ result) & 0x10;
        }
    } else {
        if (cpu->ax != final_ds || cpu->cx != 0)
            die("ax/cx rows");
        af_bit = last_af;
    }
    if (((cpu->flags & FLAG_AF) != 0) != (af_bit != 0))
        die("af");
    if (!(cpu->flags & FLAG_ZF) || !(cpu->flags & FLAG_PF))
        die("zf/pf");
    if (cpu->flags & (FLAG_CF | FLAG_OF | FLAG_SF))
        die("cf/of/sf");
    if ((cpu->flags & preserved) != (c->entry_flags & preserved))
        die("preserved flags");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || cpu->ip != ENTRY_IP)
        die("sp/ip");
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
    c.src_seg = 0x2000;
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
    static const uint16_t widths[] = {0, 1, 2, 3, 4};
    static const uint16_t heights[] = {0, 1, 2};
    static const uint16_t xs[] = {0, 1};
    static const uint16_t ys[] = {0, 1};
    static const uint16_t src_xs[] = {0, 3};
    static const uint16_t src_ys[] = {0, 1};
    static const uint16_t strides[] = {4, 0x10};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    uint8_t *orig = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b;
    int wi, hi, xi, yi, sxi, syi, sti, fi, n;
    Case extra;

    if (!mem_a || !mem_b || !orig)
        die("alloc");

    for (wi = 0; wi < 5; wi++)
    for (hi = 0; hi < 3; hi++)
    for (xi = 0; xi < 2; xi++)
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
    extra.src_y = 150;
    extra.rows = 100;
    extra.width = 2;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.src_y = 192;
    extra.rows = 8;
    extra.width = 2;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.src_y = 0xC8;
    extra.rows = 5;
    extra.width = 2;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.src_y = 0x7FFF;
    extra.rows = 1;
    extra.width = 2;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.src_y = 0x8000;
    extra.rows = 1;
    extra.width = 2;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.src_y = 4;
    extra.stride = 0x8000;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_y = 2;
    extra.stride = 0x8000;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_y = 0;
    extra.stride = 0x8000;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_off = 0x8000;
    extra.src_y = 1;
    extra.stride = 0x8000;
    extra.src_x = 0;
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
    extra.src_off = 0xFFF0;
    extra.src_y = 2;
    extra.stride = 0x8000;
    extra.src_x = 0;
    extra.width = 2;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.width = 5;
    extra.rows = 2;
    extra.stride = 8;
    extra.entry_flags = FLAG_DF;
    add(extra);

    extra = base();
    extra.stride = 0;
    extra.width = 2;
    extra.rows = 2;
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
    extra.entry_flags = (uint16_t)(FLAG_DF | FLAG_IF | FLAG_AF | 0x0002 | 0x0008);
    extra.width = 3;
    extra.rows = 1;
    add(extra);

    extra = base();
    extra.src_y = 0xC9;
    extra.rows = 1;
    extra.width = 1;
    extra.stride = 0;
    add(extra);

    extra = base();
    extra.width = 6;
    extra.stride = 8;
    extra.rows = 2;
    add(extra);

    extra = base();
    extra.stride = 0x18;
    extra.width = 2;
    extra.rows = 2;
    add(extra);

    extra = base();
    extra.src_y = 0xFFFF;
    extra.stride = 2;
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
        memcpy(orig, mem_a, MEM_SIZE);
        observe_reset();
        fn_0A207_lifted(&cpu_a);
        check(c, &cpu_a, orig);
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_0A207(&cpu_b);
        check(c, &cpu_b, orig);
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
    free(orig);
    return 0;
}
