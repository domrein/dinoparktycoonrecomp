/*
 * longmath_fidelity_test.c - host re-check of the five Borland long-math
 * entries in src/recomp/longmath.c.
 *
 *   fn_0163F  far 32-bit multiply, linear 0x0163F
 *   fn_01AE8  near 32-bit multiply, linear 0x01AE8
 *   fn_0172F  signed quotient, linear 0x0172F, cx selector 0
 *   fn_01736  unsigned quotient, linear 0x01736, cx selector 1
 *   fn_0173E  signed remainder, linear 0x0173E, cx selector 2
 *
 * The multiply oracles are the lifted bodies removed in e370d81, copied
 * verbatim (only the function name differs). The divide oracle is the
 * common body still in src/recomp/gen/recomp_001.c at L_fn_0171B_00002E
 * (linear 0x1749), which every entry jumps to. fn_01736's own lifted
 * function was `mov cx, 1; recomp_dispatch; return` and did not divide;
 * the oracle is the jump target, not that stub.
 *
 * Callers consume DX:AX and SP. They recompute flags from DX:AX and they
 * reload BX and CX. SI, DI, and BP are the caller's own registers and both
 * sides preserve them. Flags, BX on the divide, CX, and CS are not compared.
 * Two declared deviations are counted, not failed: a zero divisor, and the
 * signed quotient of 0x80000000 / -1. See docs/examples/longmath.md.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/longmath_fidelity_test \
 *          src/recomp/longmath.c src/recomp/longmath_fidelity_test.c
 */
#include "longmath.h"
#include "cpu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEG_0000 0x0000

static int g_div0;
void catz_div0(const char *kind) { (void)kind; g_div0++; }
#define recomp_div0 catz_div0

static int g_failed;
static long g_cases;
static long g_div0_dev;
static long g_min_dev;
static long g_cx_clobber;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    fprintf(stderr, "FAIL unexpected dispatch %04x:%04x\n", seg, off);
    (void)cpu;
    g_failed++;
    return 1;
}

static uint32_t rng = 0xC0FFEEU;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG 0x1000
#define SP_IN  0x0800

static void fill_regs(CPU *c)
{
    memset(c, 0, sizeof *c);
    c->ss = SS_SEG;
    c->sp = SP_IN;
    c->ax = rnd16(); c->bx = rnd16(); c->cx = rnd16(); c->dx = rnd16();
    c->si = rnd16(); c->di = rnd16(); c->bp = rnd16();
    c->cs = rnd16(); c->ds = rnd16(); c->es = rnd16();
    c->flags = rnd16();
    c->ip = rnd16();
}

static uint8_t *mem_a;
static uint8_t *mem_b;

static void copy_stack(void)
{
    unsigned lin = (SS_SEG << 4) + (SP_IN - 32);
    memcpy(mem_b + lin, mem_a + lin, 64);
}

/* ---- lifted multiply, verbatim from e370d81^ (name only) ---- */
static void lifted_fn_0163F(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_0163F");
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    flags_logic16(cpu, cpu->ax & cpu->ax);   /* test ax, ax */
    if (cc_e(cpu)) goto L_fn_0163F_000009;   /* je 0x0009 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
L_fn_0163F_000009:;
    if (cpu->cx == 0) goto L_fn_0163F_000010; /* jcxz 0x0010 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->si; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
L_fn_0163F_000010:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void lifted_fn_01AE8(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_01AE8");
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
    flags_logic16(cpu, cpu->ax & cpu->ax);   /* test ax, ax */
    if (cc_e(cpu)) goto L_fn_01AE8_000009;   /* je 0x0009 */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
L_fn_01AE8_000009:;
    if (cpu->cx == 0) goto L_fn_01AE8_000010; /* jcxz 0x0010 */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->cx); cpu->cx = (uint16_t)(_t); } /* xchg ax, cx */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->si; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->cx)); /* add ax, cx */
L_fn_01AE8_000010:;
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg ax, si */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp += 2; return;                    /* ret */
}
/* ---- end lifted multiply ---- */

/* ---- lifted divide body, verbatim from recomp_001.c L_fn_0171B_00002E ---- */
static void lifted_ldiv(CPU *cpu)
{

/* entry: common divide body at linear 0x1749 */
    push16(cpu, cpu->bp);                    /* push bp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->di = (uint16_t)(cpu->cx);           /* mov di, cx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov cx, word ss:[bp+0x10] */
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ne(cpu)) goto L_fn_0171B_00004D;  /* jne 0x004D */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_0171B_0000B2;   /* je 0x00B2 */
    { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
    if (cc_e(cpu)) goto L_fn_0171B_0000B2;   /* je 0x00B2 */
L_fn_0171B_00004D:;
    flags_logic16(cpu, cpu->di & 0x1);       /* test di, 0x1 */
    if (cc_ne(cpu)) goto L_fn_0171B_00006F;  /* jne 0x006F */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ns(cpu)) goto L_fn_0171B_000061;  /* jns 0x0061 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, 0, cpu->dx)); /* neg dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
    { uint16_t _r = cpu->di | 0xC; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, 0xC */
L_fn_0171B_000061:;
    { uint16_t _r = cpu->cx | cpu->cx; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* or cx, cx */
    if (cc_ns(cpu)) goto L_fn_0171B_00006F;  /* jns 0x006F */
    cpu->cx = (uint16_t)(flags_sub16(cpu, 0, cpu->cx)); /* neg cx */
    cpu->bx = (uint16_t)(flags_sub16(cpu, 0, cpu->bx)); /* neg bx */
    cpu->cx = (uint16_t)(flags_sbb(cpu, cpu->cx, 0x0, 16)); /* sbb cx, 0x0 */
    { uint16_t _r = cpu->di ^ 0x4; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, 0x4 */
L_fn_0171B_00006F:;
    cpu->bp = (uint16_t)(cpu->cx);           /* mov bp, cx */
    cpu->cx = (uint16_t)(0x20);              /* mov cx, 0x20 */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
L_fn_0171B_000079:;
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    { uint16_t _v = (uint16_t)cpu->dx; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->dx = (uint16_t)((uint16_t)_r); } } /* rcl dx, 0x1 */
    { uint16_t _v = (uint16_t)cpu->si; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->si = (uint16_t)((uint16_t)_r); } } /* rcl si, 0x1 */
    { uint16_t _v = (uint16_t)cpu->di; uint8_t _n = (0x1) & 0x1F; if (_n) { uint8_t _c = _n % 17; uint64_t _val = (uint64_t)_v | (cf(cpu) ? 0x10000ull : 0ull); uint64_t _r = (((_val << _c) | (_val >> (17 - _c)))) & 0x1FFFFull; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (((_r >> 16) & 1) ? FLAG_CF : 0) | ((((_r >> (16 - 1)) ^ (_r >> 16)) & 1) ? FLAG_OF : 0); cpu->di = (uint16_t)((uint16_t)_r); } } /* rcl di, 0x1 */
    flags_cmp16(cpu, cpu->di, cpu->bp);      /* cmp di, bp */
    if (cc_b(cpu)) goto L_fn_0171B_000090;   /* jb 0x0090 */
    if (cc_a(cpu)) goto L_fn_0171B_00008B;   /* ja 0x008B */
    flags_cmp16(cpu, cpu->si, cpu->bx);      /* cmp si, bx */
    if (cc_b(cpu)) goto L_fn_0171B_000090;   /* jb 0x0090 */
L_fn_0171B_00008B:;
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->bx)); /* sub si, bx */
    cpu->di = (uint16_t)(flags_sbb(cpu, cpu->di, cpu->bp, 16)); /* sbb di, bp */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
L_fn_0171B_000090:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0171B_000079; /* loop 0x0079 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    flags_logic16(cpu, cpu->bx & 0x2);       /* test bx, 0x2 */
    if (cc_e(cpu)) goto L_fn_0171B_00009F;   /* je 0x009F */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
L_fn_0171B_00009F:;
    flags_logic16(cpu, cpu->bx & 0x4);       /* test bx, 0x4 */
    if (cc_e(cpu)) goto L_fn_0171B_0000AC;   /* je 0x00AC */
    cpu->dx = (uint16_t)(flags_sub16(cpu, 0, cpu->dx)); /* neg dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->dx = (uint16_t)(flags_sbb(cpu, cpu->dx, 0x0, 16)); /* sbb dx, 0x0 */
L_fn_0171B_0000AC:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); cpu->sp += 0x8; if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf 0x8 */
L_fn_0171B_0000B2:;
    { uint32_t _n = ((uint32_t)cpu->dx << 16) | cpu->ax; uint16_t _d = cpu->bx; if (_d && _n / _d <= 0xFFFFu) { cpu->ax = (uint16_t)(_n / _d); cpu->dx = (uint16_t)(_n % _d); } else { cpu->cs = SEG_0000; cpu->ip = 0x00B2; recomp_div0("div16"); } } /* div bx */
    flags_logic16(cpu, cpu->di & 0x2);       /* test di, 0x2 */
    if (cc_e(cpu)) goto L_fn_0171B_0000BB;   /* je 0x00BB */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg ax, dx */
L_fn_0171B_0000BB:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    RECOMP_TICK(cpu);
    goto L_fn_0171B_0000AC;                  /* jmp 0x00AC */

}
/* ---- end lifted divide body ---- */

static void fail(const char *msg)
{
    fprintf(stderr, "FAIL %s\n", msg);
    g_failed++;
}

static void check_mul(void (*host)(CPU *), void (*lift)(CPU *),
                      uint32_t a, uint32_t b, uint16_t si, int ret_bytes,
                      const char *name)
{
    CPU h, l;
    fill_regs(&h);
    h.mem = mem_a;
    h.ax = (uint16_t)a; h.dx = (uint16_t)(a >> 16);
    h.bx = (uint16_t)b; h.cx = (uint16_t)(b >> 16);
    h.si = si;
    h.sp = SP_IN;
    mem_write16(&h, h.ss, h.sp, 0xFFFF);
    if (ret_bytes == 4)
        mem_write16(&h, h.ss, (uint16_t)(h.sp + 2), 0x1234);
    l = h;
    l.mem = mem_b;
    copy_stack();
    uint16_t cx_in = h.cx;
    host(&h);
    lift(&l);
    g_cases++;
    uint32_t rh = ((uint32_t)h.dx << 16) | h.ax;
    uint32_t rl = ((uint32_t)l.dx << 16) | l.ax;
    if (rh != rl || h.sp != l.sp || h.bx != l.bx || h.si != l.si ||
        h.di != l.di || h.bp != l.bp) {
        fprintf(stderr, "FAIL %s %08x * %08x: host %08x sp %04x bx %04x si %04x"
                " lift %08x sp %04x bx %04x si %04x\n",
                name, a, b, rh, h.sp, h.bx, h.si, rl, l.sp, l.bx, l.si);
        g_failed++;
        return;
    }
    if ((uint16_t)(h.sp - SP_IN) != (uint16_t)ret_bytes) {
        fprintf(stderr, "FAIL %s sp delta %u want %d\n", name,
                (unsigned)(uint16_t)(h.sp - SP_IN), ret_bytes);
        g_failed++;
    }
    if (cx_in == 0) {
        if (h.cx != l.cx) {
            fprintf(stderr, "FAIL %s cx changed on a zero high word\n", name);
            g_failed++;
        }
    } else if (h.cx != l.cx) {
        g_cx_clobber++;
        if (h.cx != cx_in) {
            fprintf(stderr, "FAIL %s host clobbered cx\n", name);
            g_failed++;
        }
    }
}

static void check_div(void (*host)(CPU *), int selector, int is_signed,
                      int want_rem, uint32_t a, uint32_t b, const char *name)
{
    CPU h, l;
    fill_regs(&h);
    h.mem = mem_a;
    h.sp = SP_IN;
    h.cx = (uint16_t)selector;
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 0), 0xFFFF);
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 2), 0x0000);
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 4), (uint16_t)a);
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 6), (uint16_t)(a >> 16));
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 8), (uint16_t)b);
    mem_write16(&h, h.ss, (uint16_t)(h.sp + 10), (uint16_t)(b >> 16));
    l = h;
    l.mem = mem_b;
    copy_stack();
    g_div0 = 0;
    host(&h);
    g_div0 = 0;
    lifted_ldiv(&l);
    int lifted_div0 = g_div0;
    g_cases++;
    uint32_t rh = ((uint32_t)h.dx << 16) | h.ax;
    uint32_t rl = ((uint32_t)l.dx << 16) | l.ax;
    if (h.sp != l.sp || (uint16_t)(h.sp - SP_IN) != 12) {
        fprintf(stderr, "FAIL %s %08x / %08x sp host %04x lift %04x\n",
                name, a, b, h.sp, l.sp);
        g_failed++;
        return;
    }
    if (h.si != l.si || h.di != l.di || h.bp != l.bp) {
        fprintf(stderr, "FAIL %s preserved regs\n", name);
        g_failed++;
        return;
    }
    if (b == 0) {
        if (!lifted_div0 || rh != 0) {
            fprintf(stderr, "FAIL %s zero divisor host %08x div0 %d\n",
                    name, rh, lifted_div0);
            g_failed++;
        } else {
            g_div0_dev++;
        }
        return;
    }
    if (is_signed && !want_rem && a == 0x80000000u && b == 0xFFFFFFFFu) {
        if (rh != 0 || rl != 0x80000000u) {
            fprintf(stderr, "FAIL %s INT32_MIN/-1 host %08x lift %08x\n",
                    name, rh, rl);
            g_failed++;
        } else {
            g_min_dev++;
        }
        return;
    }
    if (rh != rl) {
        fprintf(stderr, "FAIL %s %08x / %08x host %08x lift %08x div0 %d\n",
                name, a, b, rh, rl, lifted_div0);
        g_failed++;
    }
}

int main(void)
{
    mem_a = calloc(1, MEM_SIZE);
    mem_b = calloc(1, MEM_SIZE);
    if (!mem_a || !mem_b) { perror("calloc"); return 1; }

    static const uint32_t edges[] = {
        0, 1, 2, 50, 60, 90, 100, 105, 0x7FFF, 0x8000, 0xFFFF,
        0x10000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu, 10000, 11112,
        1000080, 5000, 5250
    };
    const int nedge = (int)(sizeof edges / sizeof edges[0]);

    for (int i = 0; i < nedge; i++) {
        for (int j = 0; j < nedge; j++) {
            check_mul(fn_0163F, lifted_fn_0163F, edges[i], edges[j], 0xBEEF, 4, "far");
            check_mul(fn_01AE8, lifted_fn_01AE8, edges[i], edges[j], 0xBEEF, 2, "near");
        }
    }
    for (int n = 0; n < 20000; n++) {
        check_mul(fn_0163F, lifted_fn_0163F, rnd32(), rnd32(), rnd16(), 4, "far");
        check_mul(fn_01AE8, lifted_fn_01AE8, rnd32(), rnd32(), rnd16(), 2, "near");
    }

    void (*hosts[])(CPU *) = { fn_0172F, fn_01736, fn_0173E };
    int sels[] = { 0, 1, 2 };
    int signed_[] = { 1, 0, 1 };
    int rems[] = { 0, 0, 1 };
    const char *names[] = { "sdiv", "udiv", "smod" };
    for (int k = 0; k < 3; k++) {
        for (int i = 0; i < nedge; i++) {
            for (int j = 0; j < nedge; j++) {
                check_div(hosts[k], sels[k], signed_[k], rems[k],
                          edges[i], edges[j], names[k]);
            }
        }
        for (int n = 0; n < 8000; n++) {
            check_div(hosts[k], sels[k], signed_[k], rems[k],
                      rnd32(), rnd32(), names[k]);
        }
    }

    if (g_cx_clobber == 0) fail("expected the lift to clobber CX on a wide multiply");
    if (g_div0_dev == 0) fail("expected zero-divisor cases");
    if (g_min_dev == 0) fail("expected INT32_MIN/-1 quotient cases");

    printf("longmath fidelity: %ld cases, cx-clobber %ld, div0-dev %ld, min-dev %ld, failures %d\n",
           g_cases, g_cx_clobber, g_div0_dev, g_min_dev, g_failed);
    free(mem_a);
    free(mem_b);
    return g_failed ? 1 : 0;
}
