/*
 * harness.h - shared fidelity-test harness (playbook section 4).
 *
 * Include it once from a test file, after "gen/recomp_all.h". It gives:
 *
 *  - recording stubs for port_in8/port_in16/port_out8/port_out16,
 *    int_handler, recomp_dispatch and dispatch_far. Each run appends
 *    (kind, port or vector or seg, value or off, SP) to its own log.
 *    Reads are fed from a scripted value derived from the case seed and
 *    the event index, so both runs see the same input stream;
 *  - FID_FAR_STUB / FID_NEAR_STUB recording callee stubs, and optional
 *    stubs for common callees, enabled by defining the macro
 *    before the include: FID_STUB_031FF (stack check, recorded, frame
 *    popped like its retf);
 *  - fid_run(): seeds two CPUs and two memory images identically, runs
 *    the lifted copy on one and the cleaned body on the other, and
 *    compares every CPU field (except the mem pointer), the whole
 *    memory image and both event logs. The first difference is printed
 *    with the case number and the test exits 1.
 *
 * The comparison is the strict full-CPU form. A test that narrows it
 * (playbook section 0) must say why in its header.
 */
#ifndef RECOMP_TEST_HARNESS_H
#define RECOMP_TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*FidFn)(CPU *cpu);

typedef struct {
    char kind;          /* r/R port in 8/16, w/W port out 8/16, I int, D dispatch, F far slot, C callee */
    uint32_t a, b;
    uint16_t sp;
} FidEv;

enum { FID_LOG_MAX = 8192 };

static FidEv fid_log[2][FID_LOG_MAX];
static int fid_nlog[2];
static int fid_side;
static int fid_case;
static uint32_t fid_in_seed;
static uint64_t fid_rng = 0x9E3779B97F4A7C15ull;

static inline uint32_t fid_rand(void)
{
    fid_rng ^= fid_rng << 13;
    fid_rng ^= fid_rng >> 7;
    fid_rng ^= fid_rng << 17;
    return (uint32_t)(fid_rng >> 16);
}

static inline uint16_t fid_rand16(void) { return (uint16_t)fid_rand(); }

static inline void fid_fail(const char *what)
{
    fprintf(stderr, "case %d: %s\n", fid_case, what);
    exit(1);
}

static inline void fid_rec(CPU *cpu, char kind, uint32_t a, uint32_t b)
{
    int n = fid_nlog[fid_side];
    if (n >= FID_LOG_MAX)
        fid_fail("event log overflow");
    fid_log[fid_side][n] = (FidEv){ kind, a, b, cpu->sp };
    fid_nlog[fid_side] = n + 1;
}

/* Scripted input: depends only on the case seed and the event index. */
static inline uint32_t fid_input(void)
{
    uint32_t x = fid_in_seed ^ (uint32_t)(fid_nlog[fid_side] * 0x9E3779B1u);
    x ^= x >> 15; x *= 0x2C1B3C6Du; x ^= x >> 12; x *= 0x297A2D39u; x ^= x >> 15;
    return x;
}

uint8_t port_in8(CPU *cpu, uint16_t port)
{
    uint8_t v = (uint8_t)fid_input();
    fid_rec(cpu, 'r', port, v);
    return v;
}

uint16_t port_in16(CPU *cpu, uint16_t port)
{
    uint16_t v = (uint16_t)fid_input();
    fid_rec(cpu, 'R', port, v);
    return v;
}

void port_out8(CPU *cpu, uint16_t port, uint8_t val) { fid_rec(cpu, 'w', port, val); }
void port_out16(CPU *cpu, uint16_t port, uint16_t val) { fid_rec(cpu, 'W', port, val); }

/* An interrupt is recorded with every register it could read, then AX,
 * BX, CX, DX and CF get scripted results so the code after it is
 * exercised on both paths. */
void int_handler(CPU *cpu, int vec)
{
    uint32_t r;
    fid_rec(cpu, 'I', (uint32_t)vec, cpu->ax);
    fid_rec(cpu, 'i', cpu->bx | ((uint32_t)cpu->cx << 16), cpu->dx | ((uint32_t)cpu->ds << 16));
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bx = (uint16_t)(r >> 16);
    r = fid_input();
    cpu->cx = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~FLAG_CF) | ((r & 0x100) ? FLAG_CF : 0));
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'D', seg, off);
    return 1;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    fid_rec(cpu, 'F', seg, off);
}

/* Recording stubs for callees: FID_FAR_STUB(fn_XXXXX, 0xXXXXX) defines a far
 * callee that records (address, first argument word, SP), pops its far
 * frame and returns a scripted AX. FID_NEAR_STUB is the near form. */
#define FID_FAR_STUB(fn, addr) \
void fn(CPU *cpu) \
{ \
    fid_rec(cpu, 'C', (addr), mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4))); \
    (void)pop16(cpu); \
    (void)pop16(cpu); \
    cpu->ax = (uint16_t)fid_input(); \
}

#define FID_NEAR_STUB(fn, addr) \
void fn(CPU *cpu) \
{ \
    fid_rec(cpu, 'C', (addr), mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 2))); \
    cpu->sp = (uint16_t)(cpu->sp + 2); \
    cpu->ax = (uint16_t)fid_input(); \
}

#ifdef FID_STUB_031FF
/* Stack-overflow check. Recorded with SP; pops the far frame the
 * caller pushed, as its retf would. */
void fn_031FF(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x031FF, mem_read16(cpu, cpu->ss, cpu->sp));
    (void)pop16(cpu);
    (void)pop16(cpu);
}
#endif

static uint8_t *fid_mem[2];

/* Fill both images with the same random bytes. Call once from main. */
static inline void fid_init(uint64_t seed)
{
    fid_rng = seed ? seed : 1;
    for (int s = 0; s < 2; s++) {
        fid_mem[s] = malloc(MEM_SIZE);
        if (!fid_mem[s])
            fid_fail("malloc");
    }
    for (uint32_t i = 0; i < MEM_SIZE; i++)
        fid_mem[0][i] = (uint8_t)fid_rand();
    memcpy(fid_mem[1], fid_mem[0], MEM_SIZE);
}

/* Writes that set up a case go to both images. */
static inline void fid_poke8(uint16_t seg, uint16_t off, uint8_t v)
{
    uint32_t a = SEG_OFF(seg, off);
    fid_mem[0][a] = v;
    fid_mem[1][a] = v;
}

static inline void fid_poke16(uint16_t seg, uint16_t off, uint16_t v)
{
    fid_poke8(seg, off, (uint8_t)v);
    fid_poke8(seg, (uint16_t)(off + 1), (uint8_t)(v >> 8));
}

/* A CPU with random registers and flags (TF and IF clear, DF random). */
static inline CPU fid_random_cpu(void)
{
    CPU c;
    memset(&c, 0, sizeof c);
    c.ax = fid_rand16(); c.bx = fid_rand16(); c.cx = fid_rand16(); c.dx = fid_rand16();
    c.si = fid_rand16(); c.di = fid_rand16(); c.bp = fid_rand16();
    c.ds = fid_rand16(); c.es = fid_rand16(); c.fs = fid_rand16(); c.gs = fid_rand16();
    c.cs = fid_rand16();
    c.ss = (uint16_t)(0x1000 + (fid_rand() % 0x8000));
    c.sp = (uint16_t)(0x0100 + (fid_rand() % 0xFD00));
    c.flags = (uint16_t)(0x0002 | (fid_rand16() & (FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF | FLAG_DF)));
    c.dir = (c.flags & FLAG_DF) ? 1 : 0;
    return c;
}

/* Push words to the stack of c in both images (last argument first, as
 * the caller does), then a far or near return address. */
static inline void fid_push(CPU *c, uint16_t v)
{
    c->sp = (uint16_t)(c->sp - 2);
    fid_poke16(c->ss, c->sp, v);
}

static inline void fid_far_frame(CPU *c, const uint16_t *args, int nargs, uint16_t ret_cs, uint16_t ret_ip)
{
    for (int i = nargs - 1; i >= 0; i--)
        fid_push(c, args[i]);
    fid_push(c, ret_cs);
    fid_push(c, ret_ip);
}

static inline void fid_near_frame(CPU *c, const uint16_t *args, int nargs, uint16_t ret_ip)
{
    for (int i = nargs - 1; i >= 0; i--)
        fid_push(c, args[i]);
    fid_push(c, ret_ip);
}

static inline void fid_report_cpu(const CPU *a, const CPU *b)
{
#define FID_R(f) if (a->f != b->f) fprintf(stderr, "  " #f ": lifted %04x cleaned %04x\n", (unsigned)a->f, (unsigned)b->f)
    FID_R(eax); FID_R(ebx); FID_R(ecx); FID_R(edx); FID_R(si); FID_R(di); FID_R(bp); FID_R(sp);
    FID_R(cs); FID_R(ds); FID_R(es); FID_R(ss); FID_R(fs); FID_R(gs); FID_R(ip); FID_R(flags);
    FID_R(dir); FID_R(halted);
#undef FID_R
}

/* Run one case: start is the entry CPU (its mem pointer is ignored). */
static inline void fid_run(FidFn lifted, FidFn cleaned, const CPU *start)
{
    CPU cpu[2];
    FidFn fn[2] = { lifted, cleaned };

    fid_in_seed = fid_rand();
    for (int s = 0; s < 2; s++) {
        cpu[s] = *start;
        cpu[s].mem = fid_mem[s];
        fid_nlog[s] = 0;
        fid_side = s;
        fn[s](&cpu[s]);
    }

    {
        CPU a = cpu[0], b = cpu[1];
        a.mem = NULL;
        b.mem = NULL;
        if (memcmp(&a, &b, sizeof a) != 0) {
            fprintf(stderr, "case %d: CPU differs\n", fid_case);
            fid_report_cpu(&a, &b);
            exit(1);
        }
    }
    if (fid_nlog[0] != fid_nlog[1]) {
        fprintf(stderr, "case %d: event count lifted %d cleaned %d\n", fid_case, fid_nlog[0], fid_nlog[1]);
        exit(1);
    }
    for (int i = 0; i < fid_nlog[0]; i++) {
        const FidEv *x = &fid_log[0][i], *y = &fid_log[1][i];
        if (x->kind != y->kind || x->a != y->a || x->b != y->b || x->sp != y->sp) {
            fprintf(stderr, "case %d: event %d lifted %c %x %x sp %04x, cleaned %c %x %x sp %04x\n",
                fid_case, i, x->kind, x->a, x->b, x->sp, y->kind, y->a, y->b, y->sp);
            exit(1);
        }
    }
    if (memcmp(fid_mem[0], fid_mem[1], MEM_SIZE) != 0) {
        for (uint32_t i = 0; i < MEM_SIZE; i++)
            if (fid_mem[0][i] != fid_mem[1][i]) {
                fprintf(stderr, "case %d: memory differs first at linear %05x (lifted %02x cleaned %02x)\n",
                    fid_case, i, fid_mem[0][i], fid_mem[1][i]);
                break;
            }
        exit(1);
    }
    fid_case++;
}

/* The last event log of a run (side 0 = lifted), for independent checks. */
static inline int fid_events(int side, const FidEv **out)
{
    *out = fid_log[side];
    return fid_nlog[side];
}

static inline void fid_done(const char *name)
{
    printf("%s: %d cases ok\n", name, fid_case);
}

#endif
