/*
 * Fidelity test for fn_0C434. The lifted body is renamed fn_0C434_lifted.
 * Full CPU (except the mem pointer), full memory, and the retf dispatch
 * are compared. An independent check covers the 0x280/0xC8 reject, the
 * 40-by-13 caps, the two maps selected by ds:[0x4292], and the writeback
 * of a clamped edge.
 */
#include "gen/recomp_all.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fn_0C434_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C434");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C434_000013;   /* ja 0x0013 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C434_000013:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF)); /* add ax, 0xF */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp word ss:[bp+0x6], 0x0 */
    if (cc_le(cpu)) goto L_fn_0C434_00002E;  /* jle 0x002E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    goto L_fn_0C434_000030;                  /* jmp 0x0030 */
L_fn_0C434_00002E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0C434_000030:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* add ax, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xF)); /* add ax, 0xF */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_le(cpu)) goto L_fn_0C434_00004E;  /* jle 0x004E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    goto L_fn_0C434_000050;                  /* jmp 0x0050 */
L_fn_0C434_00004E:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0C434_000050:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x8], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x280); /* cmp word ss:[bp+0x6], 0x280 */
    if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0xC8); /* cmp word ss:[bp+0x8], 0xC8 */
    if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    goto L_fn_0C434_0000AA;                  /* jmp 0x00AA */
L_fn_0C434_000079:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_0C434_00009F;                  /* jmp 0x009F */
L_fn_0C434_000084:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x208);             /* mov dx, 0x208 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x28);              /* mov dx, 0x28 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6E25), (uint8_t)(0x1)); /* mov byte ds:[bx+-0x6E25], 0x1 */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_0C434_00009F:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp si, word ss:[bp+-0x2] */
    if (cc_ge(cpu)) goto L_fn_0C434_0000A9;  /* jge 0x00A9 */
    flags_cmp16(cpu, cpu->si, 0x28);         /* cmp si, 0x28 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0C434_000084;   /* jl 0x0084 */
L_fn_0C434_0000A9:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_0C434_0000AA:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp di, word ss:[bp+-0x4] */
    if (cc_ge(cpu)) goto L_fn_0C434_0000B4;  /* jge 0x00B4 */
    flags_cmp16(cpu, cpu->di, 0xD);          /* cmp di, 0xD */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_0C434_000079;   /* jl 0x0079 */
L_fn_0C434_0000B4:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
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
    uint16_t x, y, w, h;
    uint8_t select;
    uint16_t limit;
    uint16_t entry_flags;
    uint16_t ret_ip, ret_cs;
    uint16_t si, di, bp, es, bx, dx, cx;
} Case;

enum { ENTRY_SP = 0x4000, ENTRY_SS = 0x5000, ENTRY_DS = 0x3020 };

static void plant(CPU *cpu, uint8_t *mem, const Case *c)
{
    memset(mem, 0x3C, MEM_SIZE);
    memset(cpu, 0, sizeof *cpu);
    cpu->mem = mem;
    cpu->ax = 0x1111;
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
    cpu->ip = 0x0C434;
    cpu->flags = c->entry_flags;
    cpu->fs = 0x3333;
    cpu->gs = 0x4444;
    cpu->dir = 3;
    mem_write16(cpu, ENTRY_DS, DG_STACK_LIM, c->limit);
    mem_write8(cpu, ENTRY_DS, 0x4292, c->select);
    memset(mem + ((uint32_t)ENTRY_DS << 4) + 0x91DB, 0xA5, 0x410);
    mem_write16(cpu, ENTRY_SS, ENTRY_SP, c->ret_ip);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 2), c->ret_cs);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4), c->x);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6), c->y);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 8), c->w);
    mem_write16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 0xA), c->h);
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
    if (a->ds != b->ds) fprintf(stderr, "  ds %04x %04x\n", a->ds, b->ds);
    if (a->es != b->es) fprintf(stderr, "  es %04x %04x\n", a->es, b->es);
    if (a->flags != b->flags) fprintf(stderr, "  flags %04x %04x\n", a->flags, b->flags);
}

static int16_t sar4(uint16_t v)
{
    return (int16_t)((int16_t)v >> 4);
}

static void expect_independent(CPU *cpu, const Case *c)
{
    int16_t cx = (int16_t)c->x > 0 ? (int16_t)c->x : 0;
    int16_t cy = (int16_t)c->y > 0 ? (int16_t)c->y : 0;
    uint16_t sum_x = (uint16_t)((uint16_t)c->x + (uint16_t)c->w);
    uint16_t sum_y = (uint16_t)((uint16_t)c->y + (uint16_t)c->h);
    int16_t col_end = sar4((uint16_t)(sum_x + 15));
    int16_t row_end = sar4((uint16_t)(sum_y + 15));
    int reject = cx >= 0x280 || cy >= 0xC8;
    int16_t row, col;
    uint16_t base;
    int stack = c->limit <= (uint16_t)(ENTRY_SP - 12);

    if (mem_read16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 4)) != (uint16_t)cx)
        die("x writeback");
    if (mem_read16(cpu, ENTRY_SS, (uint16_t)(ENTRY_SP + 6)) != (uint16_t)cy)
        die("y writeback");
    if ((cpu->cx & 0xFF) != 4 || (cpu->cx & 0xFF00) != (c->cx & 0xFF00))
        die("CL/CH");
    if (cpu->cs != SEG_0B29 || cpu->sp != (uint16_t)(ENTRY_SP + 4))
        die("CS/SP");
    if (cpu->bp != c->bp || cpu->ds != ENTRY_DS || cpu->es != c->es)
        die("BP/DS/ES");
    if (cpu->ss != ENTRY_SS)
        die("SS");
    if (stack) {
        if (cpu->di != 0xFFFF || cpu->si != SEG_0B29)
            die("stack sentinel");
        if (g_stack_calls != 1)
            die("stack call");
    } else {
        if (cpu->si != c->si || cpu->di != c->di)
            die("SI/DI");
        if (g_stack_calls != 0)
            die("unexpected stack call");
    }
    if (reject) {
        if (cpu->ax != (uint16_t)cy || cpu->bx != c->bx || cpu->dx != c->dx)
            die("reject regs");
    }

    base = (uint16_t)(0x91DB + (c->select == 0 ? 0x208 : 0));
    for (row = 0; row < 13; row++) {
        for (col = 0; col < 40; col++) {
            int16_t di = sar4((uint16_t)cy);
            int mark = 0;
            uint16_t off;
            uint8_t got;
            if (!reject) {
                for (; di < row_end && di < 13; di++) {
                    int16_t si = sar4((uint16_t)cx);
                    for (; si < col_end && si < 40; si++) {
                        if (di == row && si == col)
                            mark = 1;
                    }
                }
            }
            off = (uint16_t)(base + (uint16_t)(row * 40 + col));
            got = mem_read8(cpu, ENTRY_DS, off);
            if (got != (mark ? 1 : 0xA5))
                die("tile");
            off = (uint16_t)(0x91DB + (c->select == 0 ? 0 : 0x208) + (uint16_t)(row * 40 + col));
            if (mem_read8(cpu, ENTRY_DS, off) != 0xA5)
                die("other map");
        }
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
    int disp_l, disp_c, stack_l, stack_c;
    uint16_t cs_l, ip_l;
    size_t i;

    if (!mem_l || !mem_c)
        die("oom");
    g_case++;

    plant(&lifted, mem_l, c);
    g_dispatches = 0;
    g_stack_calls = 0;
    fn_0C434_lifted(&lifted);
    disp_l = g_dispatches;
    stack_l = g_stack_calls;
    cs_l = g_disp_cs;
    ip_l = g_disp_ip;

    plant(&cleaned, mem_c, c);
    g_dispatches = 0;
    g_stack_calls = 0;
    fn_0C434(&cleaned);
    disp_c = g_dispatches;
    stack_c = g_stack_calls;

    if (!cpu_same(&lifted, &cleaned)) {
        fprintf(stderr, "case %d x=%04x y=%04x w=%04x h=%04x sel=%02x lim=%04x fl=%04x\n",
            g_case, c->x, c->y, c->w, c->h, c->select, c->limit, c->entry_flags);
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
    c.si = 0x1111;
    c.di = 0x2222;
    c.bp = 0x3333;
    c.es = 0x4444;
    c.bx = 0xBEEF;
    c.dx = 0xD00D;
    c.cx = 0xAB00;
    return c;
}

int main(void)
{
    static const int16_t xs[] = { -2, 0, 8, 16, 0x27F, 0x280 };
    static const int16_t ys[] = { -2, 0, 8, 0xC7, 0xC8 };
    static const int16_t ws[] = { 0, 15, 16, 48 };
    static const int16_t hs[] = { 0, 15, 16, 48 };
    static const uint8_t sels[] = { 0, 1, 2 };
    Case c;
    unsigned xi, yi, wi, hi, si;
    uint32_t rng = 0x0C434u;
    int n;

    for (xi = 0; xi < sizeof xs / sizeof xs[0]; xi++) {
        for (yi = 0; yi < sizeof ys / sizeof ys[0]; yi++) {
            for (wi = 0; wi < sizeof ws / sizeof ws[0]; wi++) {
                for (hi = 0; hi < sizeof hs / sizeof hs[0]; hi++) {
                    for (si = 0; si < sizeof sels / sizeof sels[0]; si++) {
                        c = base_case();
                        c.x = (uint16_t)xs[xi];
                        c.y = (uint16_t)ys[yi];
                        c.w = (uint16_t)ws[wi];
                        c.h = (uint16_t)hs[hi];
                        c.select = sels[si];
                        check(&c);
                    }
                }
            }
        }
    }

    c = base_case();
    c.x = 0;
    c.y = 0;
    c.w = 32;
    c.h = 32;
    c.select = 0;
    c.limit = 0;
    check(&c);

    c = base_case();
    c.x = 0;
    c.y = 0;
    c.w = 800;
    c.h = 16;
    c.select = 1;
    check(&c);

    c = base_case();
    c.x = 0;
    c.y = 0;
    c.w = 16;
    c.h = 400;
    c.select = 0;
    check(&c);

    c = base_case();
    c.x = 0;
    c.y = 0;
    c.w = 2000;
    c.h = 2000;
    c.select = 2;
    check(&c);

    c = base_case();
    c.x = 0xFFF0;
    c.y = 0xFFF8;
    c.w = 0x40;
    c.h = 0x20;
    c.select = 0;
    check(&c);

    c = base_case();
    c.x = 0x8000;
    c.y = 0x8000;
    c.w = 1;
    c.h = 1;
    c.select = 1;
    check(&c);

    c = base_case();
    c.x = 8;
    c.y = 8;
    c.w = 16;
    c.h = 16;
    c.select = 0;
    c.ret_ip = 0;
    c.ret_cs = SEG_0B29;
    check(&c);

    c.ret_ip = 0x1234;
    c.ret_cs = SEG_0B29;
    check(&c);

    c.entry_flags = 0;
    c.ret_ip = 0xFFFF;
    check(&c);

    c.entry_flags = (uint16_t)(FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF |
        FLAG_TF | FLAG_IF | FLAG_DF | FLAG_OF);
    check(&c);

    for (n = 0; n < 48; n++) {
        rng = rng * 1664525u + 1013904223u;
        c = base_case();
        c.x = (uint16_t)rng;
        rng = rng * 1664525u + 1013904223u;
        c.y = (uint16_t)rng;
        rng = rng * 1664525u + 1013904223u;
        c.w = (uint16_t)(rng & 0x7F);
        rng = rng * 1664525u + 1013904223u;
        c.h = (uint16_t)(rng & 0x7F);
        c.select = (uint8_t)(n % 3);
        c.entry_flags = (uint16_t)(n * 0x111);
        c.bx = (uint16_t)(0x1000 + n);
        c.dx = (uint16_t)(0x2000 + n);
        c.cx = (uint16_t)(0x5A00 + n);
        check(&c);
    }

    printf("fn_0C434_test: %d cases\n", g_case);
    return 0;
}
