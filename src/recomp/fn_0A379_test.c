/*
 * Fidelity test for fn_0A379. The lifted body is renamed fn_0A379_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the unsigned endpoint order,
 * the real multiply by 0x140 on the screen path, the single ES += 0x1000
 * when a bitmap multiply's high word is not 0, the paragraph normalize,
 * the leading odd byte, and DF on stosb/stosw. 0x140 was not replaced.
 * The screen path does not hardcode 0xA000.
 *
 * fn_0F7A8 and fn_0F905 are the two callers. Each drops the six argument
 * words with add sp, 0xC and does not read a register. The pixels are
 * what they keep. The test still compares the full exit state.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0A379_lifted(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0A379");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_0A379_00001E;   /* jb 0x001E */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
L_fn_0A379_00001E:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_0A379_000086;   /* je 0x0086 */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->bx)); /* mov word cs:[0x1C], bx */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0A379_000043;  /* jne 0x0043 */
    goto L_fn_0A379_00004B;                  /* jmp 0x004B */
    /* nop */                                /* nop */
L_fn_0A379_000043:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_0A379_00004B:;
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
    cpu->ah = (uint8_t)(cpu->al);            /* mov ah, al */
    flags_logic16(cpu, cpu->cx & 0x1);       /* test cx, 0x1 */
    if (cc_e(cpu)) goto L_fn_0A379_00007C;   /* je 0x007C */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
L_fn_0A379_00007C:;
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0A379_000086:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
        mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    }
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
    int bitmap;
    uint16_t x0, x1, y, pattern;
    uint16_t far_off, far_seg, stride, window;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t ax, bx, cx, dx, si, di, bp, es, ds;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000 };
enum { SRC_LO = 0x70000u, SRC_HI = 0x90000u };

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
    cpu->ip = 0x11A9; /* 091D:11A9 */
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    for (addr = SRC_LO; addr < SRC_HI; addr++)
        mem[addr] = (uint8_t)addr;
    if (c->bitmap)
        mem_write16(cpu, c->far_seg, c->far_off, c->stride);
    mem_write16(cpu, SEG_091D, 0x2E, c->window);
    mem_write16(cpu, SEG_091D, 0x1C, 0xABCD);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->far_off);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->far_seg);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->x0);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 10), c->x1);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 12), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 14), c->pattern);
}

static void locate(const Case *c, uint16_t *es, uint16_t *di, uint16_t *ax,
                   uint16_t *bx, uint16_t *dx, uint16_t *span,
                   uint16_t *af_a, uint16_t *af_b, uint16_t *product,
                   uint16_t *pushed_bx)
{
    uint16_t lower = c->x0 < c->x1 ? c->x0 : c->x1;
    uint16_t higher = c->x0 < c->x1 ? c->x1 : c->x0;
    uint8_t color = (uint8_t)c->pattern;

    *span = (uint16_t)(higher - lower + 1);
    if (!c->bitmap) {
        uint32_t row = (uint32_t)c->y * 0x140;
        *es = c->window;
        *di = (uint16_t)(lower + (uint16_t)row);
        *ax = color;
        *bx = *span;
        *dx = (uint16_t)(row >> 16);
        *af_a = lower;
        *af_b = (uint16_t)row;
        *product = 0;
        *pushed_bx = 0;
        return;
    }
    {
        uint16_t off4 = (uint16_t)(c->far_off + 4);
        uint32_t prod = (uint32_t)c->y * c->stride;
        uint16_t low = (uint16_t)prod;
        uint16_t seg = c->far_seg;
        uint16_t nibble;
        uint16_t sum;
        if ((uint16_t)(prod >> 16) != 0) {
            seg = (uint16_t)(seg + 0x1000);
            *dx = seg;
        } else {
            *dx = 0;
        }
        seg = (uint16_t)(seg + (uint16_t)((low & 0xFFF0) >> 4));
        nibble = (uint16_t)(low & 0xF);
        sum = (uint16_t)(lower + off4);
        *es = seg;
        *di = (uint16_t)(nibble + sum);
        *ax = (uint16_t)(color | ((uint16_t)color << 8));
        *bx = sum;
        *af_a = nibble;
        *af_b = sum;
        *product = low;
        *pushed_bx = sum;
    }
}

static uint16_t expect_flags(const Case *c, uint16_t span, uint16_t af_a,
                             uint16_t af_b)
{
    uint16_t flags = c->entry_flags;
    uint16_t sum = (uint16_t)(af_a + af_b);
    int af = ((af_a ^ af_b ^ sum) & 0x10) != 0;

    flags = (uint16_t)(flags & ~(FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF));
    if (af)
        flags = (uint16_t)(flags | FLAG_AF);
    if (!c->bitmap) {
        flags = (uint16_t)(flags | FLAG_ZF | FLAG_PF);
        return flags;
    }
    if (span & 1)
        flags = (uint16_t)(flags | FLAG_CF);
    if (span & 0x8000)
        flags = (uint16_t)(flags | FLAG_OF);
    if ((span >> 1) == 0)
        flags = (uint16_t)(flags | FLAG_ZF);
    if (parity8((uint8_t)(span >> 1)))
        flags = (uint16_t)(flags | FLAG_PF);
    return flags;
}

static void paint(const Case *c, CPU *cpu, uint16_t es, uint16_t di, uint16_t span)
{
    uint8_t color = (uint8_t)c->pattern;
    int back = (c->entry_flags & FLAG_DF) != 0;
    uint16_t words, n;
    uint32_t addr;

    if (!c->bitmap) {
        for (n = 0; n < span; n++) {
            addr = seg_off(es, di);
            if (cpu->mem[addr] != color)
                die("paint");
            di = (uint16_t)(di + (back ? -1 : 1));
        }
        return;
    }
    if (span & 1) {
        addr = seg_off(es, di);
        if (cpu->mem[addr] != color)
            die("leading byte");
        di = (uint16_t)(di + (back ? -1 : 1));
    }
    words = (uint16_t)(span >> 1);
    for (n = 0; n < words; n++) {
        addr = seg_off(es, di);
        if (cpu->mem[addr] != color || cpu->mem[addr + 1] != color)
            die("paint word");
        di = (uint16_t)(di + (back ? -2 : 2));
    }
}

static void check(const Case *c, CPU *cpu)
{
    uint16_t es, di, ax, bx, dx, span, af_a, af_b, product, pushed_bx;
    uint16_t scratch, flags;

    locate(c, &es, &di, &ax, &bx, &dx, &span, &af_a, &af_b, &product, &pushed_bx);
    if (cpu->cs != SEG_091D)
        die("cs");
    if (cpu->ax != ax || cpu->bx != bx || cpu->cx != 0 || cpu->dx != dx)
        die("ax/bx/cx/dx");
    if (cpu->si != c->si || cpu->di != c->di || cpu->bp != c->bp)
        die("restored");
    if (cpu->ds != c->ds || cpu->es != c->es || cpu->ss != ENTRY_SS)
        die("segments");
    if (cpu->sp != (uint16_t)(ENTRY_SP + 4) || cpu->ip != 0x11A9)
        die("sp/ip");

    scratch = mem_read16(cpu, SEG_091D, 0x1C);
    if (c->bitmap) {
        if (scratch != span)
            die("span scratch");
        if (mem_read16(cpu, ENTRY_SS, 0x3FF4) != product)
            die("pushed product");
        if (mem_read16(cpu, ENTRY_SS, 0x3FF2) != pushed_bx)
            die("pushed bx");
    } else if (scratch != 0xABCD) {
        die("scratch preserved");
    }

    paint(c, cpu, es, di, span);
    flags = expect_flags(c, span, af_a, af_b);
    if (cpu->flags != flags) {
        fprintf(stderr, "case %d: flags got %04x exp %04x span %u bitmap %d\n",
            g_case, cpu->flags, flags, span, c->bitmap);
        exit(1);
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

enum { MAX_CASES = 400 };
static Case g_cases[MAX_CASES];
static int g_ncases;

static Case base(void)
{
    Case c;
    memset(&c, 0, sizeof c);
    c.bitmap = 0;
    c.x0 = 0;
    c.x1 = 1;
    c.y = 0;
    c.pattern = 0xA5;
    c.far_off = 0;
    c.far_seg = 0;
    c.stride = 4;
    c.window = 0xB800;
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
    static const int modes[] = {0, 1};
    static const uint16_t x0s[] = {0, 0, 0, 0, 0, 4};
    static const uint16_t x1s[] = {0, 1, 2, 3, 4, 1};
    static const uint16_t ys[] = {0, 1, 2};
    static const uint16_t pats[] = {0, 1, 0x00FF, 0x00A5};
    static const uint16_t flagw[] = {0x0000, FLAG_DF};
    uint8_t *mem_a = calloc(1, MEM_SIZE);
    uint8_t *mem_b = calloc(1, MEM_SIZE);
    CPU cpu_a, cpu_b;
    int mi, xi, yi, pi, fi, n;
    Case extra;

    if (!mem_a || !mem_b)
        die("alloc");

    for (mi = 0; mi < 2; mi++)
    for (xi = 0; xi < 6; xi++)
    for (yi = 0; yi < 3; yi++)
    for (pi = 0; pi < 4; pi++)
    for (fi = 0; fi < 2; fi++) {
        Case c = base();
        c.bitmap = modes[mi];
        if (c.bitmap)
            c.far_seg = 0x7000;
        c.x0 = x0s[xi];
        c.x1 = x1s[xi];
        c.y = ys[yi];
        c.pattern = pats[pi];
        c.entry_flags = flagw[fi];
        add(c);
    }

    extra = base();
    extra.x0 = 0;
    extra.x1 = 0xFFFF;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.x0 = 0;
    extra.x1 = 0xFFFF;
    extra.stride = 4;
    add(extra);

    extra = base();
    extra.y = 0xFFFF;
    extra.x0 = 0;
    extra.x1 = 1;
    extra.pattern = 1;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.stride = 0x8000;
    extra.y = 2;
    extra.x0 = 0;
    extra.x1 = 1;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.stride = 0x8000;
    extra.y = 4;
    extra.x0 = 0;
    extra.x1 = 1;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.stride = 0x10;
    extra.y = 1;
    extra.x0 = 0;
    extra.x1 = 3;
    extra.pattern = 0x00FF;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.far_off = 0xFFF0;
    extra.x0 = 0x20;
    extra.x1 = 0x21;
    extra.y = 0;
    extra.stride = 4;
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
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.entry_flags = 0x0CD5;
    extra.x0 = 0;
    extra.x1 = 2;
    add(extra);

    extra = base();
    extra.window = 0xC000;
    extra.y = 1;
    extra.x0 = 0;
    extra.x1 = 3;
    extra.pattern = 0x11;
    add(extra);

    extra = base();
    extra.pattern = 0x12AB;
    extra.x0 = 0;
    extra.x1 = 2;
    add(extra);

    extra = base();
    extra.bitmap = 1;
    extra.far_seg = 0x7000;
    extra.pattern = 0x12AB;
    extra.x0 = 0;
    extra.x1 = 2;
    add(extra);

    extra = base();
    extra.x0 = 0;
    extra.x1 = 0x8000;
    extra.y = 0;
    extra.pattern = 1;
    add(extra);

    for (n = 0; n < g_ncases; n++) {
        const Case *c = &g_cases[n];
        int first_d;
        uint16_t first_cs, first_ip;
        size_t i;

        g_case = n;
        plant(&cpu_a, mem_a, c);
        observe_reset();
        fn_0A379_lifted(&cpu_a);
        check(c, &cpu_a);
        first_d = g_dispatches;
        first_cs = g_disp_cs;
        first_ip = g_disp_ip;

        plant(&cpu_b, mem_b, c);
        observe_reset();
        fn_0A379(&cpu_b);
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
