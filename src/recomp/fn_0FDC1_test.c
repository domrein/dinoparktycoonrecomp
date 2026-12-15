/*
 * fn_0FDC1_test.c - fidelity test for fn_0FDC1 (linear 0x0FDC1).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_0FDC1_test \
 *          src/recomp/clip_screen_rect.c src/recomp/fn_0FDC1_test.c
 *
 * The lifted copy is verbatim. fn_031FF and dispatch_far are stubs shared
 * by both bodies. dispatch_far records the slot and the words under the
 * far return, then drops that return the way a callee retf would.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void fn_0FDC1_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_0FDC1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0FDC1_000019;   /* ja 0x0019 */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0FDC1_000019:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0xC7); /* cmp word ss:[bp+0xA], 0xC7 */
    if (cc_le(cpu)) goto L_fn_0FDC1_000023;  /* jle 0x0023 */
    goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
L_fn_0FDC1_000023:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    if (cc_ge(cpu)) goto L_fn_0FDC1_00002E;  /* jge 0x002E */
    goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
L_fn_0FDC1_00002E:;
    flags_cmp16(cpu, cpu->si, 0x13F);        /* cmp si, 0x13F */
    if (cc_le(cpu)) goto L_fn_0FDC1_000037;  /* jle 0x0037 */
    goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
L_fn_0FDC1_000037:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    if (cc_ge(cpu)) goto L_fn_0FDC1_000040;  /* jge 0x0040 */
    goto L_fn_0FDC1_00012C;                  /* jmp 0x012C */
L_fn_0FDC1_000040:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
    flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
    if (cc_le(cpu)) goto L_fn_0FDC1_000054;  /* jle 0x0054 */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* sub ax, word ss:[bp+0xA] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0xE], ax */
L_fn_0FDC1_000054:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
    flags_cmp16(cpu, cpu->ax, 0x140);        /* cmp ax, 0x140 */
    if (cc_le(cpu)) goto L_fn_0FDC1_000064;  /* jle 0x0064 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
L_fn_0FDC1_000064:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
    if (cc_e(cpu)) goto L_fn_0FDC1_0000DF;   /* je 0x00DF */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0FDC1_000079;  /* jne 0x0079 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
    goto L_fn_0FDC1_000086;                  /* jmp 0x0086 */
L_fn_0FDC1_000079:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1), (uint8_t)(cpu->al)); /* mov byte ss:[bp+-0x1], al */
L_fn_0FDC1_000086:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
    if (cc_ne(cpu)) goto L_fn_0FDC1_000097;  /* jne 0x0097 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x0093; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
L_fn_0FDC1_000097:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_0FDC1_0000A8;  /* jne 0x00A8 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x00A4; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
L_fn_0FDC1_0000A8:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_0FDC1_0000B9;  /* jne 0x00B9 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_0F0B; cpu->ip = 0x00B5; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
L_fn_0FDC1_0000B9:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1))); /* mov al, byte ss:[bp+-0x1] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA29E; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA29E] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0FDC1_0000DF:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x0); /* cmp byte ss:[bp+0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0FDC1_000109;  /* jne 0x0109 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    { uint16_t _o=0xA2A2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2A2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x12)); /* add sp, 0x12 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0FDC1_000109:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C5)); /* push word ds:[0xA0C5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C3)); /* push word ds:[0xA0C3] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0C1)); /* push word ds:[0xA0C1] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA0BF)); /* push word ds:[0xA0BF] */
    { uint16_t _o=0xA2B2; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B2] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
L_fn_0FDC1_00012C:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static uint32_t rng = 0x0FDC1u;
static uint16_t rnd16(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return (uint16_t)rng;
}
static uint32_t rnd32(void) { return ((uint32_t)rnd16() << 16) | rnd16(); }

#define SS_SEG  0x5000
#define SP_IN   0x2000
#define DS_SEG  0x3020

static uint8_t *m1, *m2;
static long cases, failed;
static int g_dispatched, g_stk, g_calls, g_div0;
static unsigned g_disp_seg, g_disp_off;
static unsigned g_slot_seg, g_slot_off;
static uint16_t g_words[10];

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_dispatched++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

void fn_031FF(CPU *cpu)
{
    g_stk++;
    cpu->bx = (uint16_t)(cpu->bx ^ 0xA5A5);
    cpu->flags = (uint16_t)(cpu->flags ^ FLAG_AF);
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    g_calls++;
    g_slot_seg = seg;
    g_slot_off = off;
    for (int i = 0; i < 10; i++)
        g_words[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + (uint16_t)(i * 2)));
    cpu->sp = (uint16_t)(cpu->sp + 4);
    cpu->ax = 0xBEEF;
    cpu->es = 0x1111;
}

void catz_div0(const char *kind)
{
    (void)kind;
    g_div0++;
}

static int same_cpu(const CPU *a, const CPU *b)
{
    return a->eax == b->eax && a->ebx == b->ebx && a->ecx == b->ecx && a->edx == b->edx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           a->fs == b->fs && a->gs == b->gs && a->ip == b->ip && a->flags == b->flags &&
           a->dir == b->dir && a->halted == b->halted;
}

static int run(void (*fn)(CPU *), CPU *cpu, unsigned *seg, unsigned *off,
               int *stk, int *calls, int *div0)
{
    g_dispatched = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
    g_stk = 0;
    g_calls = 0;
    g_div0 = 0;
    g_slot_seg = 0;
    g_slot_off = 0;
    memset(g_words, 0, sizeof g_words);
    fn(cpu);
    *seg = g_disp_seg;
    *off = g_disp_off;
    *stk = g_stk;
    *calls = g_calls;
    *div0 = g_div0;
    return g_dispatched;
}

static void plant(CPU *cpu, uint16_t mode, uint8_t c4a, uint8_t b4292, uint16_t limit)
{
    mem_write16(cpu, DS_SEG, 0xA27E, mode);
    mem_write16(cpu, DS_SEG, 0x3DE4, limit);
    mem_write8(cpu, DS_SEG, 0x3C4A, c4a);
    mem_write8(cpu, DS_SEG, 0x4292, b4292);
    mem_write16(cpu, DS_SEG, 0xA0C3, 0xC3C3);
    mem_write16(cpu, DS_SEG, 0xA0C5, 0xC5C5);
    mem_write16(cpu, DS_SEG, 0xA0BF, 0xBFBF);
    mem_write16(cpu, DS_SEG, 0xA0C1, 0xC1C1);
    mem_write16(cpu, DS_SEG, 0xA29E, 0x1111);
    mem_write16(cpu, DS_SEG, 0xA2A0, 0x2222);
    mem_write16(cpu, DS_SEG, 0xA2A2, 0x3333);
    mem_write16(cpu, DS_SEG, 0xA2A4, 0x4444);
    mem_write16(cpu, DS_SEG, 0xA2B2, 0x5555);
    mem_write16(cpu, DS_SEG, 0xA2B4, 0x6666);
}

static void check(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t arg,
                  uint16_t mode, uint8_t c4a, uint8_t b4292, uint16_t limit,
                  uint16_t flags, uint16_t ret_ip, uint16_t ret_cs)
{
    CPU a, b;
    cases++;
    memset(m1, 0x5A, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.eax = rnd32(); a.ebx = rnd32(); a.ecx = rnd32(); a.edx = rnd32();
    a.si = rnd16(); a.di = rnd16(); a.bp = rnd16();
    a.ds = DS_SEG; a.es = rnd16(); a.fs = rnd16(); a.gs = rnd16();
    a.cs = rnd16(); a.ip = rnd16(); a.dir = rnd16() & 1;
    a.flags = flags;
    plant(&a, mode, c4a, b4292, limit);

    /* height, width, y, x, then the byte argument in the low byte of a word. */
    push16(&a, h);
    push16(&a, w);
    push16(&a, y);
    push16(&a, x);
    push16(&a, arg);
    push16(&a, ret_cs);
    push16(&a, ret_ip);

    uint16_t sp_entry = a.sp;
    uint16_t sp_at_cmp = (uint16_t)(sp_entry - 2 - 2 - 2 - 2); /* push bp, sub 2, push si, push di */
    uint16_t si = a.si, di = a.di, bp = a.bp;
    int skip = (uint16_t)limit > sp_at_cmp;

    memcpy(m2, m1, MEM_SIZE);
    b = a;
    b.mem = m2;

    unsigned seg_l = 0, off_l = 0, seg_c = 0, off_c = 0;
    int stk_l = 0, stk_c = 0, calls_l = 0, calls_c = 0, div_l = 0, div_c = 0;
    uint16_t words_l[10], words_c[10];
    unsigned slot_seg_l, slot_off_l, slot_seg_c, slot_off_c;

    int disp_l = run(fn_0FDC1_lifted, &a, &seg_l, &off_l, &stk_l, &calls_l, &div_l);
    memcpy(words_l, g_words, sizeof words_l);
    slot_seg_l = g_slot_seg;
    slot_off_l = g_slot_off;
    int disp_c = run(fn_0FDC1, &b, &seg_c, &off_c, &stk_c, &calls_c, &div_c);
    memcpy(words_c, g_words, sizeof words_c);
    slot_seg_c = g_slot_seg;
    slot_off_c = g_slot_off;

    int bad = 0;
    if (!same_cpu(&a, &b) || memcmp(m1, m2, MEM_SIZE) != 0 ||
        disp_l != disp_c || seg_l != seg_c || off_l != off_c ||
        stk_l != stk_c || calls_l != calls_c || div_l != div_c ||
        slot_seg_l != slot_seg_c || slot_off_l != slot_off_c ||
        memcmp(words_l, words_c, sizeof words_l) != 0)
        bad = 1;
    if (b.cs != SEG_0F0B || b.ds != DS_SEG)
        bad = 1;
    if (div_c != 0)
        bad = 1;
    if (skip) {
        if (stk_c != 0 || b.sp != (uint16_t)(sp_entry + 4) || b.bp != bp ||
            b.si != si || b.di != di)
            bad = 1;
        int want = (ret_ip != 0 && ret_ip != 0xFFFF) ? 1 : 0;
        if (disp_c != want || (want && (seg_c != ret_cs || off_c != ret_ip)))
            bad = 1;
    } else if (stk_c != 1) {
        bad = 1;
    }
    if (bad && failed < 6) {
        printf("fail x=%04x y=%04x w=%04x h=%04x arg=%02x mode=%u c4a=%u b=%02x lim=%04x fl=%04x\n",
               x, y, w, h, arg, mode, c4a, b4292, limit, flags);
        printf("  lift ax=%04x bx=%04x si=%04x di=%04x bp=%04x sp=%04x fl=%04x es=%04x stk=%d calls=%d slot=%04x:%04x\n",
               a.ax, a.bx, a.si, a.di, a.bp, a.sp, a.flags, a.es, stk_l, calls_l, slot_seg_l, slot_off_l);
        printf("  clean ax=%04x bx=%04x si=%04x di=%04x bp=%04x sp=%04x fl=%04x es=%04x stk=%d calls=%d slot=%04x:%04x\n",
               b.ax, b.bx, b.si, b.di, b.bp, b.sp, b.flags, b.es, stk_c, calls_c, slot_seg_c, slot_off_c);
        printf("  words");
        for (int i = 0; i < 10; i++) printf(" %04x/%04x", words_l[i], words_c[i]);
        printf("\n");
    }
    if (bad)
        failed++;
}

/* Hand-checked blit arguments. words[0] is the last push. */
static void expect_call(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t arg,
                        uint16_t mode, uint8_t c4a, uint8_t b4292,
                        unsigned seg, unsigned off, const uint16_t *words, int nwords)
{
    long before = failed;
    uint16_t limit = (uint16_t)(SP_IN + 1);
    check(x, y, w, h, arg, mode, c4a, b4292, limit, 0, 0xFFFF, 0x0ABC);
    if (failed != before)
        return;
    /* Re-run once onto m1 to read the stub result. The previous check already
     * compared both sides; this confirms the words against the contract. */
    CPU a;
    memset(m1, 0x5A, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.ds = DS_SEG;
    a.bx = 0x1111;
    plant(&a, mode, c4a, b4292, limit);
    push16(&a, h);
    push16(&a, w);
    push16(&a, y);
    push16(&a, x);
    push16(&a, arg);
    push16(&a, 0x0ABC);
    push16(&a, 0xFFFF);
    unsigned seg_c, off_c;
    int stk, calls, div0;
    run(fn_0FDC1, &a, &seg_c, &off_c, &stk, &calls, &div0);
    int bad = calls != 1 || g_slot_seg != seg || g_slot_off != off;
    for (int i = 0; i < nwords; i++)
        if (g_words[i] != words[i])
            bad = 1;
    if (bad) {
        printf("contract x=%04x y=%04x w=%04x h=%04x mode=%u arg=%u calls=%d slot=%04x:%04x\n",
               x, y, w, h, mode, arg, calls, g_slot_seg, g_slot_off);
        printf("  got ");
        for (int i = 0; i < nwords; i++) printf("%04x ", g_words[i]);
        printf("\n  exp ");
        for (int i = 0; i < nwords; i++) printf("%04x ", words[i]);
        printf("\n");
        failed++;
    }
}

static void expect_reject(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
    long before = failed;
    uint16_t limit = (uint16_t)(SP_IN + 1);
    check(x, y, w, h, 0, 0, 0, 0, limit, 0, 0xFFFF, 0x0ABC);
    if (failed != before)
        return;
    CPU a;
    memset(m1, 0x5A, MEM_SIZE);
    memset(&a, 0, sizeof a);
    a.mem = m1;
    a.ss = SS_SEG;
    a.sp = SP_IN;
    a.ds = DS_SEG;
    plant(&a, 0, 0, 0, limit);
    push16(&a, h);
    push16(&a, w);
    push16(&a, y);
    push16(&a, x);
    push16(&a, 0);
    push16(&a, 0x0ABC);
    push16(&a, 0xFFFF);
    unsigned seg_c, off_c;
    int stk, calls, div0;
    run(fn_0FDC1, &a, &seg_c, &off_c, &stk, &calls, &div0);
    if (calls != 0) {
        printf("expected reject x=%04x y=%04x w=%04x h=%04x calls=%d\n", x, y, w, h, calls);
        failed++;
    }
}

int main(void)
{
    m1 = calloc(1, MEM_SIZE);
    m2 = calloc(1, MEM_SIZE);
    if (!m1 || !m2) {
        printf("fn_0FDC1: out of memory\n");
        return 1;
    }
    static const uint16_t xs[] = {0, 319, 320, 0xFFFF, 10, 0x7FFF};
    static const uint16_t ys[] = {0, 199, 200, 0xFFFF, 10};
    static const uint16_t ws[] = {1, 0x140, 0x150, 0xFFFF};
    static const uint16_t hs[] = {1, 0xC8, 0xD0, 0xFFFF};
    static const uint16_t modes[] = {0, 1};
    static const uint8_t args[] = {0, 1};
    static const uint8_t c4as[] = {0, 1, 2, 4};
    uint16_t limit = (uint16_t)(SP_IN + 1);
    for (unsigned ix = 0; ix < 6; ix++)
    for (unsigned iy = 0; iy < 5; iy++)
    for (unsigned iw = 0; iw < 4; iw++)
    for (unsigned ih = 0; ih < 4; ih++)
    for (unsigned im = 0; im < 2; im++)
    for (unsigned ia = 0; ia < 2; ia++)
    for (unsigned ic = 0; ic < 4; ic++)
        check(xs[ix], ys[iy], ws[iw], hs[ih], args[ia], modes[im], c4as[ic],
              0x5A, limit, 0, 0xFFFF, 0x0ABC);

    for (int n = 0; n < 400; n++)
        check(rnd16(), rnd16(), rnd16(), rnd16(), (uint8_t)rnd16(), rnd16() & 1,
              (uint8_t)(rnd16() & 7), (uint8_t)rnd16(), rnd16(), rnd16(),
              rnd16(), rnd16());

    /* Taken stack check, a few rectangles. */
    uint16_t sp_at_cmp = (uint16_t)(SP_IN - 14 - 8); /* 7 words pushed, then bp, local, si, di */
    check(10, 10, 20, 30, 0, 0, 0, 0, sp_at_cmp, 0, 0xFFFF, 0x0ABC);
    check(10, 10, 20, 30, 1, 1, 1, 0, (uint16_t)(sp_at_cmp - 1), FLAG_DF, 0x2222, 0x3333);

    /* Mode 0, byte 0, no clip: slot A2A2. Last push is the buffer offset. */
    {
        const uint16_t wds[] = {0xC3C3, 0xC5C5, 10, 10, 10, 10, 20, 30, 0};
        expect_call(10, 10, 20, 30, 0, 0, 0, 0, 0x4444, 0x3333, wds, 9);
    }
    /* Width trimmed to 320-10. */
    {
        const uint16_t wds[] = {0xC3C3, 0xC5C5, 10, 10, 10, 10, 0x136, 30, 0};
        expect_call(10, 10, 0x150, 30, 0, 0, 0, 0, 0x4444, 0x3333, wds, 9);
    }
    /* Height trimmed to 200-180. */
    {
        const uint16_t wds[] = {0xC3C3, 0xC5C5, 10, 180, 10, 180, 20, 20, 0};
        expect_call(10, 180, 20, 40, 0, 0, 0, 0, 0x4444, 0x3333, wds, 9);
    }
    /* 320x200 is inside the trim (compares are signed <=). Mode 0, byte nonzero: A2B2. */
    {
        const uint16_t wds[] = {0xBFBF, 0xC1C1, 0, 0, 0xC3C3, 0xC5C5, 0, 0, 0x140, 0xC8};
        expect_call(0, 0, 0x140, 0xC8, 1, 0, 0, 0, 0x6666, 0x5555, wds, 10);
    }
    /* Mode nonzero, x remainder 10%8 added to the width, byte argument copied. */
    {
        const uint16_t wds[] = {2, 10, 10, 0x5A, 10, 10, 22, 10, 0};
        expect_call(10, 10, 20, 10, 0, 1, 1, 0x5A, 0x2222, 0x1111, wds, 9);
    }
    /* Nonzero argument and a zero ds:[0x4292] passes 1. */
    {
        const uint16_t wds[] = {2, 10, 10, 1, 10, 10, 20, 10, 0};
        expect_call(10, 10, 20, 10, 1, 1, 0, 0, 0x2222, 0x1111, wds, 9);
    }
    /* Nonzero argument and a nonzero ds:[0x4292] passes 0. Divisor 4: 10%4=2, width 22. */
    {
        const uint16_t wds[] = {2, 10, 10, 0, 10, 10, 22, 10, 0};
        expect_call(10, 10, 20, 10, 1, 1, 4, 3, 0x2222, 0x1111, wds, 9);
    }
    /* x = -1 stays; width is not trimmed because -1+5 <= 320. */
    {
        const uint16_t wds[] = {0xC3C3, 0xC5C5, 0xFFFF, 10, 0xFFFF, 10, 5, 5, 0};
        expect_call(0xFFFF, 10, 5, 5, 0, 0, 0, 0, 0x4444, 0x3333, wds, 9);
    }

    expect_reject(320, 10, 1, 1);
    expect_reject(10, 200, 1, 1);
    expect_reject(0xFFF6, 10, 5, 5); /* x=-10, x+w=-5 */
    expect_reject(10, 0xFFFB, 5, 3); /* y=-5, y+h=-2 */

    free(m1);
    free(m2);
    if (failed) {
        printf("fn_0FDC1: %ld failure(s) in %ld cases\n", failed, cases);
        return 1;
    }
    printf("fn_0FDC1: ok, %ld cases\n", cases);
    return 0;
}
