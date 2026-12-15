/*
 * fn_09626_test.c - fidelity test for the Mode X vertical line.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_09626_test \
 *          src/recomp/vline.c src/recomp/fn_09626_test.c
 * No window, no game image, no SDL.
 *
 * lifted_fn_09626 is the body removed from src/recomp/gen/recomp_005.c in
 * af0da27, copied verbatim (only the function name differs). The host body
 * is fn_09626 in vline.c. Compared: the pixels in the window segments, the
 * port-write sequence, cs:[0xA], SP (+4), and SI, DI, BP, DS, ES, SS.
 * fn_0F7E9 is the only caller of the ds:[0xA254] slot. After the call it
 * adds 10 to SP and increments SI. It does not read AX, BX, CX, DX, or the
 * flags, and it does not read the Y slots back.
 *
 * Declared deviations (docs/examples/fn_09626.md) are counted, not failed:
 * a negative top is clipped, a zero-length span draws nothing, the lift
 * writes the ordered Y pair back over the argument slots, and the lift
 * clobbers AX, BX, CX, DX, and the flags.
 */
#include "vline.h"
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG  0x1000
#define SP_IN   0x0800
#define RET_CS  0x0F0B
#define FILL    0x11
#define LOG_MAX 32

static const uint16_t k_win[3] = { 0x2000, 0x4000, 0x6000 };
static const uint16_t k_segs[] = { 0x2000, 0x3000, 0x4000, 0x5000, 0x6000, 0x7000 };

static uint8_t *m_lift, *m_host, *m_expect;
static uint8_t g_port[65536];
static uint16_t g_log_port[LOG_MAX];
static uint8_t g_log_val[LOG_MAX];
static int g_log_n, g_log_in, g_log_overflow;
static int g_disp;
static unsigned g_disp_seg, g_disp_off;

static long g_cases, g_fail, g_clip, g_zero, g_stack, g_scratch;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_disp++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    (void)cpu;
    g_log_in++;
    return g_port[port];
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val)
{
    (void)cpu;
    g_port[port] = val;
    if (g_log_n < LOG_MAX) {
        g_log_port[g_log_n] = port;
        g_log_val[g_log_n] = val;
        g_log_n++;
    } else {
        g_log_overflow = 1;
    }
}

void port_out16(CPU *cpu, uint16_t port, uint16_t val)
{
    port_out8(cpu, port, (uint8_t)val);
    port_out8(cpu, (uint16_t)(port + 1), (uint8_t)(val >> 8));
}

static void reset_ports(void)
{
    memset(g_port, 0, sizeof g_port);
    g_port[0x3CF] = 0xA5;   /* graphics mode, so the AND 0xFC is visible */
    g_log_n = 0;
    g_log_in = 0;
    g_log_overflow = 0;
    g_disp = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
}

static void w16(uint8_t *m, uint16_t seg, uint16_t off, uint16_t v)
{
    uint32_t a = seg_off(seg, off);
    m[a] = (uint8_t)v;
    m[a + 1] = (uint8_t)(v >> 8);
}

static uint16_t r16(const uint8_t *m, uint16_t seg, uint16_t off)
{
    uint32_t a = seg_off(seg, off);
    return (uint16_t)(m[a] | (m[a + 1] << 8));
}

/* The host's address math, so a clipped run can be checked on its own. */
static void paint_expect(uint8_t *m, uint16_t window, uint16_t x,
                         uint16_t y0, uint16_t y1, uint8_t color, uint16_t pitch)
{
    int16_t top = 0;
    int count = vline_span((int16_t)y0, (int16_t)y1, &top);
    uint32_t row = (uint32_t)(uint16_t)top * (uint32_t)pitch;
    w16(m, SEG_091D, 0xA, (uint16_t)row);
    uint16_t seg = r16(m, SEG_091D, (uint16_t)((window << 1) + 0x2E));
    if ((row >> 16) == 1)
        seg = (uint16_t)(seg + 0x1000);
    uint16_t di = (uint16_t)((x >> 2) + (uint16_t)row);
    for (int n = 0; n < count; n++) {
        m[seg_off(seg, di)] = color;
        di = (uint16_t)(di + pitch);
        if (di == 0)
            break;
    }
}

static int segs_equal(const uint8_t *a, const uint8_t *b)
{
    for (unsigned i = 0; i < sizeof k_segs / sizeof k_segs[0]; i++) {
        uint32_t base = seg_off(k_segs[i], 0);
        if (memcmp(a + base, b + base, 65536) != 0)
            return 0;
    }
    return 1;
}

static void prime(CPU *c, uint8_t *mem)
{
    memset(c, 0, sizeof *c);
    c->mem = mem;
    c->ss = SS_SEG;
    c->sp = SP_IN;
    c->ax = 0xAAAA;
    c->bx = 0xBBBB;
    c->cx = 0xCCCC;
    c->dx = 0xDDDD;
    c->si = 0x1111;
    c->di = 0x2222;
    c->bp = 0x3333;
    c->ds = 0x4444;
    c->es = 0x5555;
    c->cs = 0x9999;
    c->flags = 0xF246;
}

static void fill(uint8_t *m, uint16_t window, uint16_t x, uint16_t y0,
                 uint16_t y1, uint8_t color, uint16_t pitch, uint16_t ret_ip)
{
    memset(m, 0, MEM_SIZE);
    for (unsigned i = 0; i < sizeof k_segs / sizeof k_segs[0]; i++)
        memset(m + seg_off(k_segs[i], 0), FILL, 65536);
    w16(m, SEG_091D, 0x2C, pitch);
    w16(m, SEG_091D, 0x2E, k_win[0]);
    w16(m, SEG_091D, 0x30, k_win[1]);
    w16(m, SEG_091D, 0x32, k_win[2]);
    w16(m, SEG_091D, 0x0A, 0xEEEE);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 0), ret_ip);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), window);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), x);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 8), y0);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 10), y1);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 12), (uint16_t)(0xAB00u | color));
}

static uint32_t rng = 0x09626u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return (uint16_t)rng;
}

static void bad(const char *name, const char *why)
{
    g_fail++;
    if (g_fail <= 12)
        fprintf(stderr, "%s: %s\n", name, why);
}

/* ---- lifted body, verbatim from af0da27^:recomp_005.c (name only) ---- */
static void lifted_fn_09626(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09626");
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
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (cc_b(cpu)) goto L_fn_09626_000036;   /* jb 0x0036 */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA), (uint16_t)(cpu->di)); /* mov word ss:[bp+0xA], di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC), (uint16_t)(cpu->bx)); /* mov word ss:[bp+0xC], bx */
L_fn_09626_000036:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_09626_000056;  /* jne 0x0056 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
L_fn_09626_000056:;
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
    cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
    cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
    cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
    cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
    cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov bx, word cs:[0x2C] */
L_fn_09626_00008F:;
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09626_00008F; /* loopnz 0x008F */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void check(const char *name, uint16_t window, uint16_t x,
                  uint16_t y0, uint16_t y1, uint8_t color, uint16_t pitch,
                  uint16_t ret_ip)
{
    g_cases++;
    if (window > 2) {
        bad(name, "window out of the fixture table");
        return;
    }

    fill(m_lift, window, x, y0, y1, color, pitch, ret_ip);
    memcpy(m_host, m_lift, MEM_SIZE);
    memcpy(m_expect, m_lift, MEM_SIZE);
    paint_expect(m_expect, window, x, y0, y1, color, pitch);

    CPU lift, host;
    prime(&lift, m_lift);
    prime(&host, m_host);

    reset_ports();
    lifted_fn_09626(&lift);
    int lift_n = g_log_n, lift_in = g_log_in, lift_ov = g_log_overflow;
    int lift_disp = g_disp;
    unsigned lift_seg = g_disp_seg, lift_off = g_disp_off;
    uint16_t lift_port[LOG_MAX];
    uint8_t lift_val[LOG_MAX];
    memcpy(lift_port, g_log_port, sizeof lift_port);
    memcpy(lift_val, g_log_val, sizeof lift_val);

    reset_ports();
    fn_09626(&host);

    int16_t sy0 = (int16_t)y0, sy1 = (int16_t)y1;
    if (sy0 > sy1) {
        int16_t t = sy0;
        sy0 = sy1;
        sy1 = t;
    }
    int clip = sy0 < 0;
    int zero = y0 == y1;
    int dev = clip || zero;

    if (lift.sp != (uint16_t)(SP_IN + 4) || host.sp != (uint16_t)(SP_IN + 4))
        bad(name, "SP is not entry+4");
    if (lift.si != 0x1111 || host.si != 0x1111 ||
        lift.di != 0x2222 || host.di != 0x2222 ||
        lift.bp != 0x3333 || host.bp != 0x3333 ||
        lift.ds != 0x4444 || host.ds != 0x4444 ||
        lift.es != 0x5555 || host.es != 0x5555 ||
        lift.ss != SS_SEG || host.ss != SS_SEG)
        bad(name, "SI DI BP DS ES or SS changed");
    if (lift.cs != SEG_091D || host.cs != SEG_091D)
        bad(name, "CS is not SEG_091D");
    if (host.ax != 0xAAAA || host.bx != 0xBBBB || host.cx != 0xCCCC ||
        host.dx != 0xDDDD || host.flags != 0xF246)
        bad(name, "host clobbered a scratch register");
    if (lift.ax != 0xAAAA || lift.bx != 0xBBBB || lift.cx != 0xCCCC ||
        lift.dx != 0xDDDD || lift.flags != 0xF246)
        g_scratch++;

    int want_disp = ret_ip != 0 && ret_ip != 0xFFFF;
    if (lift_disp != (want_disp ? 1 : 0) || g_disp != lift_disp)
        bad(name, "dispatch count");
    if (want_disp && (lift_seg != RET_CS || lift_off != ret_ip ||
                      g_disp_seg != RET_CS || g_disp_off != ret_ip))
        bad(name, "dispatch target");

    if (lift_ov || g_log_overflow || lift_n != g_log_n || lift_in != g_log_in ||
        lift_in != 1 || memcmp(lift_port, g_log_port, (size_t)lift_n * sizeof(uint16_t)) ||
        memcmp(lift_val, g_log_val, (size_t)lift_n))
        bad(name, "port sequence");

    if (!segs_equal(m_host, m_expect))
        bad(name, "host pixels are not the clipped span");
    if (r16(m_host, SEG_091D, 0xA) != r16(m_expect, SEG_091D, 0xA))
        bad(name, "host cs:[0xA]");

    int pixels_same = segs_equal(m_lift, m_host);
    if (dev && pixels_same)
        bad(name, "lift and host pixels matched on a deviation");
    if (!dev && !pixels_same)
        bad(name, "pixels differ");
    if (!clip && r16(m_lift, SEG_091D, 0xA) != r16(m_host, SEG_091D, 0xA))
        bad(name, "cs:[0xA] differs");

    uint16_t hy0 = r16(m_host, SS_SEG, (uint16_t)(SP_IN + 8));
    uint16_t hy1 = r16(m_host, SS_SEG, (uint16_t)(SP_IN + 10));
    uint16_t ly0 = r16(m_lift, SS_SEG, (uint16_t)(SP_IN + 8));
    uint16_t ly1 = r16(m_lift, SS_SEG, (uint16_t)(SP_IN + 10));
    if (hy0 != y0 || hy1 != y1)
        bad(name, "host rewrote the Y slots");
    if (y0 > y1) {
        if (ly0 != y1 || ly1 != y0)
            bad(name, "lift did not swap the Y slots");
        else
            g_stack++;
    } else if (ly0 != y0 || ly1 != y1) {
        bad(name, "lift rewrote an already-ordered Y pair");
    }

    if (clip)
        g_clip++;
    if (zero)
        g_zero++;
}

static void check_named(const char *name, uint16_t window, uint16_t x,
                        int y0, int y1, uint8_t color, uint16_t pitch,
                        uint16_t ret_ip)
{
    check(name, window, x, (uint16_t)y0, (uint16_t)y1, color, pitch, ret_ip);
}

int main(void)
{
    m_lift = calloc(1, MEM_SIZE);
    m_host = calloc(1, MEM_SIZE);
    m_expect = calloc(1, MEM_SIZE);
    if (!m_lift || !m_host || !m_expect) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    check_named("on-screen frame", 0, 100, 44, 183, 0x3C, 80, 0xFFFF);
    check_named("reversed", 0, 100, 183, 44, 0x3C, 80, 0xFFFF);
    check_named("escape menu", 0, 160, -6, 183, 0x3C, 80, 0xFFFF);
    check_named("escape reversed", 0, 160, 183, -6, 0x3C, 80, 0xFFFF);
    check_named("one pixel", 0, 0, 10, 11, 0x3C, 80, 0xFFFF);
    check_named("empty", 0, 8, 10, 10, 0x3C, 80, 0xFFFF);
    check_named("entirely above", 0, 12, -20, -5, 0x3C, 80, 0xFFFF);
    check_named("touches row 0", 0, 4, -4, 1, 0x3C, 80, 0xFFFF);
    check_named("plane 0", 0, 0, 20, 24, 0x07, 80, 0xFFFF);
    check_named("plane 1", 0, 1, 20, 24, 0x07, 80, 0xFFFF);
    check_named("plane 2", 0, 2, 20, 24, 0x07, 80, 0xFFFF);
    check_named("plane 3", 0, 3, 20, 24, 0x07, 80, 0xFFFF);
    check_named("high half 1", 0, 40, 820, 823, 0x2A, 80, 0xFFFF);
    check_named("high half 2", 1, 40, 1640, 1642, 0x2A, 80, 0xFFFF);
    check_named("di wraps to 0", 2, 0, 4095, 4100, 0x55, 16, 0xFFFF);
    check_named("double stride", 1, 5, 10, 20, 0x66, 160, 0xFFFF);
    check_named("color 0", 0, 16, 5, 8, 0x00, 80, 0xFFFF);
    check_named("both negative", 0, 24, -8, -8, 0x3C, 80, 0xFFFF);
    check_named("dispatch", 0, 32, 30, 40, 0x3C, 80, 0x1234);
    check_named("return ip 0", 0, 32, 30, 36, 0x3C, 80, 0);

    for (int i = 0; i < 200; i++) {
        int y0 = (int)(rnd16() % 400) - 40;
        int y1 = (int)(rnd16() % 400) - 40;
        uint16_t x = (uint16_t)(rnd16() % 640);
        uint16_t pitch = (rnd16() & 1) ? 160 : 80;
        uint16_t window = (uint16_t)(rnd16() % 3);
        uint8_t color = (uint8_t)(rnd16() | 1);   /* never the 0x11 fill */
        if (color == FILL)
            color = 0x3C;
        check("random", window, x, (uint16_t)y0, (uint16_t)y1, color, pitch, 0xFFFF);
    }

    free(m_lift);
    free(m_host);
    free(m_expect);

    if (g_clip == 0 || g_zero == 0 || g_stack == 0 || g_scratch == 0) {
        fprintf(stderr, "a declared deviation never happened (clip %ld zero %ld stack %ld scratch %ld)\n",
                g_clip, g_zero, g_stack, g_scratch);
        return 1;
    }
    if (g_fail) {
        fprintf(stderr, "fn_09626 fidelity: %ld cases, %ld failures\n", g_cases, g_fail);
        return 1;
    }
    printf("fn_09626 fidelity: %ld cases, clip %ld, zero %ld, stack-swap %ld, scratch %ld, failures 0\n",
           g_cases, g_clip, g_zero, g_stack, g_scratch);
    return 0;
}
