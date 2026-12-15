/*
 * run_dialog_test.c - fidelity test for run_dialog (linear 0x129CD).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/run_dialog_test \
 *          src/recomp/dialog.c src/recomp/run_dialog_test.c
 * No window, no game image, no SDL.
 *
 * lifted_run_dialog is the body from 8e6e77b^:src/recomp/gen/recomp_008.c,
 * copied verbatim (only the function name differs).
 *
 * The park wait is fn_13638. The stub writes ds:DG_RESULT and returns.
 * Callers then read AX: fn_0D1FE, fn_130A0, fn_13336, and fn_29A05.
 * Each adds 4 to SP first, so the flags are replaced.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG   0x1000
#define SP_IN    0x0C00
#define DS_SEG   0x3000
#define DLG_SEG  0x2000
#define DLG_OFF  0x0100
#define FONT_SEG 0x4000
#define FONT_OFF 0x0000
#define REC_SEG  0x5000
#define REC_OFF  0x0020
#define TITLE_SEG 0x6000
#define TITLE_OFF 0x0010
#define RET_CS   0x0C6A

#define MAX_CALLS 48
#define MAX_ARGS  8

static uint8_t *m_lift, *m_host;
static long g_cases, g_fail, g_unexpected, g_hibyte, g_es, g_flags;
static uint16_t g_flag_bits;

static uint16_t g_tw, g_rand, g_result, g_mark_ax, g_mark_dx;

struct Call {
    const char *name;
    uint16_t args[MAX_ARGS];
    unsigned seg, off;
};

static struct Call g_log[MAX_CALLS];
static int g_nlog, g_overflow;
static unsigned g_ret_seg, g_ret_off;
static int g_ret_n;

static void note(CPU *cpu, const char *name)
{
    if (g_nlog >= MAX_CALLS) {
        g_overflow++;
        return;
    }
    struct Call *c = &g_log[g_nlog++];
    c->name = name;
    c->seg = 0;
    c->off = 0;
    for (int i = 0; i < MAX_ARGS; i++)
        c->args[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + i * 2));
}

static void retfar(CPU *cpu, uint16_t ax, uint16_t dx)
{
    pop16(cpu);
    pop16(cpu);
    cpu->ax = ax;
    cpu->dx = dx;
}

static void unexpected(const char *name)
{
    g_unexpected++;
    if (g_unexpected <= 8)
        fprintf(stderr, "unexpected call %s\n", name);
}

#define STUB(name) void name(CPU *cpu) { unexpected(#name); retfar(cpu, 0, 0); }

STUB(fn_027A6)
STUB(fn_04FB8)
STUB(fn_10F4A)
STUB(fn_0FA1E)
STUB(fn_1273E)
STUB(fn_2EF2B)
STUB(fn_2F28C)
STUB(fn_2F498)
STUB(fn_2F5A7)

void fn_031FF(CPU *cpu) { note(cpu, "fn_031FF"); retfar(cpu, 0, 0); }
void fn_06939(CPU *cpu) { note(cpu, "fn_06939"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_06A12(CPU *cpu) { note(cpu, "fn_06A12"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0B354(CPU *cpu) { note(cpu, "fn_0B354"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0B6CD(CPU *cpu) { note(cpu, "fn_0B6CD"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0B977(CPU *cpu) { note(cpu, "fn_0B977"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0BB0B(CPU *cpu) { note(cpu, "fn_0BB0B"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0BEEA(CPU *cpu) { note(cpu, "fn_0BEEA"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0C0D9(CPU *cpu) { note(cpu, "fn_0C0D9"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0C15D(CPU *cpu) { note(cpu, "fn_0C15D"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0C1F6(CPU *cpu) { note(cpu, "fn_0C1F6"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0C2EF(CPU *cpu) { note(cpu, "fn_0C2EF"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0DC3F(CPU *cpu) { note(cpu, "fn_0DC3F"); retfar(cpu, 0xDC3F, 0); }
void fn_0DC76(CPU *cpu) { note(cpu, "fn_0DC76"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_10224(CPU *cpu) { note(cpu, "fn_10224"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_10D19(CPU *cpu) { note(cpu, "fn_10D19"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_1101A(CPU *cpu) { note(cpu, "fn_1101A"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_127BB(CPU *cpu) { note(cpu, "fn_127BB"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_13780(CPU *cpu) { note(cpu, "fn_13780"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_13898(CPU *cpu) { note(cpu, "fn_13898"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_08D01(CPU *cpu) { note(cpu, "fn_08D01"); retfar(cpu, 0xBEEF, 0xCAFE); }

void fn_10FD9(CPU *cpu) { note(cpu, "fn_10FD9"); retfar(cpu, g_tw, 0); }
void fn_01B4D(CPU *cpu) { note(cpu, "fn_01B4D"); retfar(cpu, g_rand, 0); }
void fn_08DB7(CPU *cpu) { note(cpu, "fn_08DB7"); retfar(cpu, g_mark_ax, g_mark_dx); }
void fn_12F32(CPU *cpu) { note(cpu, "fn_12F32"); retfar(cpu, 0xAB00, 0x12F3); }

void fn_01D09(CPU *cpu) { note(cpu, "fn_01D09"); retfar(cpu, 0, 0); }

void fn_037A4(CPU *cpu)
{
    note(cpu, "fn_037A4");
    retfar(cpu, REC_OFF, REC_SEG);
}

void fn_13638(CPU *cpu)
{
    note(cpu, "fn_13638");
    mem_write16(cpu, cpu->ds, DG_RESULT, g_result);
    retfar(cpu, 0x1111, 0x2222);
}

void recomp_div0(const char *what)
{
    g_unexpected++;
    fprintf(stderr, "div0 %s\n", what);
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_ret_n++;
    g_ret_seg = seg;
    g_ret_off = off;
    return 1;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    note(cpu, "handler");
    if (g_nlog > 0) {
        g_log[g_nlog - 1].seg = seg;
        g_log[g_nlog - 1].off = off;
    }
    pop16(cpu);
    pop16(cpu);
}

/* BEGIN LIFTED */
static void lifted_run_dialog(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("run_dialog");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x10)); /* sub sp, 0x10 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_129CD_000013;   /* ja 0x0013 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_129CD_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x429E), 0x0); /* cmp word ds:[0x429E], 0x0 */
    if (cc_e(cpu)) goto L_fn_129CD_000022;   /* je 0x0022 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_129CD_000022:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BEEA(cpu);                           /* call 0B29:0C5A */
    mem_write16(cpu, cpu->ds, 0x98, (uint16_t)(0x0)); /* mov word ds:[0x98], 0x0 */
    mem_write16(cpu, cpu->ds, 0x429E, (uint16_t)(0x1)); /* mov word ds:[0x429E], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0xA2D8, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2D8], ax */
    mem_write16(cpu, cpu->ds, 0xA2D6, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2D6], dx */
    mem_write16(cpu, cpu->ds, 0x42C8, (uint16_t)(0xFFFF)); /* mov word ds:[0x42C8], 0xFFFF */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B6CD(cpu);                           /* call 0B29:043D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write8(cpu, cpu->ds, 0x4292, (uint8_t)(cpu->al)); /* mov byte ds:[0x4292], al */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C0D9(cpu);                           /* call 0B29:0E49 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B354(cpu);                           /* call 0B29:00C4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BB0B(cpu);                           /* call 0B29:087B */
    mem_write16(cpu, cpu->ds, 0xA2D4, (uint16_t)(0x0)); /* mov word ds:[0xA2D4], 0x0 */
    mem_write16(cpu, cpu->ds, 0xA2D2, (uint16_t)(0x0)); /* mov word ds:[0xA2D2], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x10AE)); /* mov word ds:[0x97E5], 0x10AE */
    mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0x2ACA)); /* mov word ds:[0x97E3], 0x2ACA */
    mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
    mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
    mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
    mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x10AE)); /* mov word ds:[0x97ED], 0x10AE */
    mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x1D2E)); /* mov word ds:[0x97EB], 0x1D2E */
    mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x10AE)); /* mov word ds:[0x97F1], 0x10AE */
    mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x1D0A)); /* mov word ds:[0x97EF], 0x1D0A */
    mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x0)); /* mov word ds:[0x97F5], 0x0 */
    mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x0)); /* mov word ds:[0x97F3], 0x0 */
    cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10D19(cpu);                           /* call 0xE34C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x4] */
    if (cc_e(cpu)) goto L_fn_129CD_000112;   /* je 0x0112 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xE60C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x6)); /* add ax, 0x6 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
    if (cc_ge(cpu)) goto L_fn_129CD_000112;  /* jge 0x0112 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
L_fn_129CD_000112:;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC)); /* lea ax, word ss:[bp+-0xC] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_037A4(cpu);                           /* call 0000:37A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0xB); /* cmp word es:[bx+0x8], 0xB */
    if (cc_ne(cpu)) goto L_fn_129CD_000148;  /* jne 0x0148 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)), 0x19); /* cmp word es:[bx+0x6], 0x19 */
    if (cc_ne(cpu)) goto L_fn_129CD_000148;  /* jne 0x0148 */
    cpu->di = (uint16_t)(0x4A);              /* mov di, 0x4A */
    goto L_fn_129CD_000158;                  /* jmp 0x0158 */
L_fn_129CD_000148:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0xB);               /* mov bx, 0xB */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0151; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x3F)); /* add dx, 0x3F */
    cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
L_fn_129CD_000158:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFD2)); /* add ax, 0xFFD2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, cpu->di, 0x41);         /* cmp di, 0x41 */
    if (cc_ne(cpu)) goto L_fn_129CD_000179;  /* jne 0x0179 */
    cpu->di = (uint16_t)(0x42);              /* mov di, 0x42 */
L_fn_129CD_000179:;
    flags_cmp16(cpu, cpu->di, 0x43);         /* cmp di, 0x43 */
    if (cc_ne(cpu)) goto L_fn_129CD_0001E4;  /* jne 0x01E4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x41A);             /* mov ax, 0x41A */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF2)); /* add ax, 0xFFF2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFE8)); /* add ax, 0xFFE8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* add ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x42D9);            /* mov ax, 0x42D9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08DB7(cpu);                           /* call 0862:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xA2D4, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2D4], dx */
    mem_write16(cpu, cpu->ds, 0xA2D2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2D2], ax */
L_fn_129CD_0001E4:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_12F32(cpu);                           /* call 0x0565 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x4] */
    if (cc_e(cpu)) goto L_fn_129CD_000256;   /* je 0x0256 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF7)); /* add ax, 0xFFF7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xE60C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov dx, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xE64D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_129CD_000256:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0x42A4, (uint16_t)(0x1)); /* mov word ds:[0x42A4], 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC)))); /* add ax, word es:[bx+0xC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFC)); /* add ax, 0xFFFC */
    mem_write16(cpu, cpu->ds, 0x95F9, (uint16_t)(cpu->ax)); /* mov word ds:[0x95F9], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_129CD_0002EC;                  /* jmp 0x02EC */
L_fn_129CD_0002AE:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xE)); /* add bx, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(0x0)); /* mov word ds:[0x9AB3], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov es, word ss:[bp+-0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x42A8); uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[bx+0x42A8] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_129CD_0002EC:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), cpu->si); /* cmp word es:[bx], si */
    RECOMP_TICK(cpu);
    if (cc_g(cpu)) goto L_fn_129CD_0002AE;   /* jg 0x02AE */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_127BB(cpu);                           /* call 0xFDEE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, 0x42A4, (uint16_t)(0x0)); /* mov word ds:[0x42A4], 0x0 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_13780(cpu);                           /* call 0x0DB3 */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_13638(cpu);                           /* call 0x0C6B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D2)); /* mov ax, word ds:[0xA2D2] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xA2D4); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xA2D4] */
    if (cc_e(cpu)) goto L_fn_129CD_000337;   /* je 0x0337 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D4)); /* push word ds:[0xA2D4] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D2)); /* push word ds:[0xA2D2] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08D01(cpu);                           /* call 0862:06E1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_129CD_000337:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C2EF(cpu);                           /* call 0B29:105F */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_13898(cpu);                           /* call 0x0ECB */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C15D(cpu);                           /* call 0B29:0ECD */
    mem_write16(cpu, cpu->ds, 0x429E, (uint16_t)(0x0)); /* mov word ds:[0x429E], 0x0 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C1F6(cpu);                           /* call 0B29:0F66 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B6CD(cpu);                           /* call 0B29:043D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x42A6)); /* mov ax, word ds:[0x42A6] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* END LIFTED */

static void w16(uint8_t *m, uint16_t seg, uint16_t off, uint16_t v)
{
    uint32_t a = seg_off(seg, off);
    m[a] = (uint8_t)v;
    m[a + 1] = (uint8_t)(v >> 8);
}

static void prime(CPU *c, uint8_t *mem)
{
    memset(c, 0, sizeof *c);
    c->mem = mem;
    c->ss = SS_SEG;
    c->sp = SP_IN;
    c->ds = DS_SEG;
    c->ax = 0xAAAA;
    c->bx = 0xBBBB;
    c->cx = 0xCCCC;
    c->dx = 0xDDDD;
    c->si = 0x1111;
    c->di = 0x2222;
    c->bp = 0x3333;
    c->es = 0x5555;
    c->cs = 0x9999;
    c->flags = 0xF246;
}

struct Spec {
    const char *name;
    int in_dialog;
    int title;
    uint16_t count, x, y, w, h;
    uint16_t types[4];
    uint16_t scroll, font_id, limit, shade, rand, tw, result;
    uint16_t rec6, rec8, mark_ax, mark_dx, ret_ip;
};

static void fill(uint8_t *m, const struct Spec *s)
{
    memset(m, 0xA5, MEM_SIZE);
    w16(m, DS_SEG, DG_STACK_LIM, s->limit);
    w16(m, DS_SEG, DG_IN_DIALOG, s->in_dialog ? 1 : 0);
    w16(m, DS_SEG, DG_RESULT, 0x9999);
    w16(m, DS_SEG, DG_SCROLL, s->scroll);
    w16(m, DS_SEG, DG_FONT_ID, s->font_id);
    w16(m, DS_SEG, DG_FONT, FONT_OFF);
    w16(m, DS_SEG, (uint16_t)(DG_FONT + 2), FONT_SEG);
    m[seg_off(DS_SEG, 0x4292)] = (uint8_t)s->shade;
    for (uint16_t g = 0; g < 0x80; g++)
        w16(m, FONT_SEG, (uint16_t)(FONT_OFF + g * 0x19), (uint16_t)(8 + (g & 7)));

    w16(m, REC_SEG, (uint16_t)(REC_OFF + 6), s->rec6);
    w16(m, REC_SEG, (uint16_t)(REC_OFF + 8), s->rec8);

    w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 0), s->count);
    if (s->title) {
        w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 2), TITLE_OFF);
        w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 4), TITLE_SEG);
        m[seg_off(TITLE_SEG, TITLE_OFF)] = 'T';
    } else {
        w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 2), 0);
        w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 4), 0);
    }
    w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 6), s->x);
    w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 8), s->y);
    w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 0xA), s->w);
    w16(m, DLG_SEG, (uint16_t)(DLG_OFF + 0xC), s->h);
    for (int i = 0; i < 4; i++) {
        uint16_t at = (uint16_t)(DLG_OFF + 0xE + i * 0x16);
        w16(m, DLG_SEG, at, s->types[i]);
        uint16_t slot = (uint16_t)((uint16_t)(s->types[i] << 2) + DG_CTRLS);
        w16(m, DS_SEG, slot, (uint16_t)(0x1000 + (s->types[i] & 0xF)));
        w16(m, DS_SEG, (uint16_t)(slot + 2), 0x4000);
    }

    w16(m, SS_SEG, (uint16_t)(SP_IN + 0), s->ret_ip);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), DLG_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), DLG_SEG);
}

static void reset_log(void)
{
    g_nlog = 0;
    g_overflow = 0;
    g_ret_n = 0;
    memset(g_log, 0, sizeof g_log);
}

static void bad(const char *name, const char *why)
{
    g_fail++;
    if (g_fail <= 12)
        fprintf(stderr, "%s: %s\n", name, why);
}

static int argc_of(const char *name)
{
    if (!strcmp(name, "fn_0B6CD") || !strcmp(name, "fn_0B354") ||
        !strcmp(name, "fn_10D19") || !strcmp(name, "fn_0DC3F"))
        return 1;
    if (!strcmp(name, "fn_10FD9") || !strcmp(name, "fn_01D09") ||
        !strcmp(name, "fn_037A4") || !strcmp(name, "fn_08DB7") ||
        !strcmp(name, "fn_08D01"))
        return 2;
    if (!strcmp(name, "fn_12F32") || !strcmp(name, "fn_127BB"))
        return 4;
    if (!strcmp(name, "fn_10224") || !strcmp(name, "handler"))
        return 5;
    if (!strcmp(name, "fn_1101A"))
        return 6;
    if (!strcmp(name, "fn_0B977"))
        return 7;
    return 0;
}

static int byte_slot(const char *name, int i)
{
    return strcmp(name, "fn_1101A") == 0 && i == 5;
}

static int same_calls(const struct Call *a, int na, const struct Call *b, int nb, int *hi)
{
    if (na != nb)
        return 0;
    for (int i = 0; i < na; i++) {
        if (strcmp(a[i].name, b[i].name) != 0)
            return 0;
        if (a[i].seg != b[i].seg || a[i].off != b[i].off)
            return 0;
        int n = argc_of(a[i].name);
        for (int k = 0; k < n; k++) {
            uint16_t x = a[i].args[k], y = b[i].args[k];
            if (byte_slot(a[i].name, k)) {
                if ((uint8_t)x != (uint8_t)y)
                    return 0;
                if (x != y)
                    *hi = 1;
            } else if (x != y) {
                return 0;
            }
        }
    }
    return 1;
}

static void dump_calls(const struct Call *a, int na, const struct Call *b, int nb)
{
    int n = na > nb ? na : nb;
    if (n > 12)
        n = 12;
    for (int i = 0; i < n; i++) {
        const struct Call *x = i < na ? &a[i] : NULL;
        const struct Call *y = i < nb ? &b[i] : NULL;
        fprintf(stderr, "  L %-10s", x ? x->name : "-");
        if (x) {
            int c = argc_of(x->name);
            for (int k = 0; k < c; k++)
                fprintf(stderr, " %04x", x->args[k]);
            if (x->seg || x->off)
                fprintf(stderr, " @%04x:%04x", x->seg, x->off);
        }
        fprintf(stderr, "\n  H %-10s", y ? y->name : "-");
        if (y) {
            int c = argc_of(y->name);
            for (int k = 0; k < c; k++)
                fprintf(stderr, " %04x", y->args[k]);
            if (y->seg || y->off)
                fprintf(stderr, " @%04x:%04x", y->seg, y->off);
        }
        fprintf(stderr, "\n");
    }
}

static int seg_same(uint16_t seg)
{
    return memcmp(m_lift + seg_off(seg, 0), m_host + seg_off(seg, 0), 65536) == 0;
}

static void check(const struct Spec *s)
{
    g_cases++;
    g_tw = s->tw;
    g_rand = s->rand;
    g_result = s->result;
    g_mark_ax = s->mark_ax;
    g_mark_dx = s->mark_dx;
    fill(m_lift, s);
    memcpy(m_host, m_lift, MEM_SIZE);

    CPU lift, host;
    prime(&lift, m_lift);
    prime(&host, m_host);

    reset_log();
    lifted_run_dialog(&lift);
    struct Call ll[MAX_CALLS];
    int nll = g_nlog, ovl = g_overflow, retl = g_ret_n;
    unsigned retl_seg = g_ret_seg, retl_off = g_ret_off;
    memcpy(ll, g_log, sizeof ll);

    reset_log();
    run_dialog(&host);
    struct Call lh[MAX_CALLS];
    int nlh = g_nlog, ovh = g_overflow, reth = g_ret_n;
    unsigned reth_seg = g_ret_seg, reth_off = g_ret_off;
    memcpy(lh, g_log, sizeof lh);

    if (lift.es != host.es)
        g_es++;
    if (lift.flags != host.flags) {
        g_flags++;
        g_flag_bits |= (uint16_t)(lift.flags ^ host.flags);
    }

    if (lift.ax != host.ax || lift.dx != host.dx || lift.si != host.si ||
        lift.di != host.di || lift.bp != host.bp || lift.sp != host.sp ||
        lift.cs != host.cs || lift.ds != host.ds || lift.ss != host.ss) {
        bad(s->name, "registers differ");
        if (g_fail <= 4)
            fprintf(stderr,
                    "  L ax %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x fl %04x es %04x\n"
                    "  H ax %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x fl %04x es %04x\n",
                    lift.ax, lift.dx, lift.si, lift.di, lift.bp, lift.sp, lift.cs, lift.flags, lift.es,
                    host.ax, host.dx, host.si, host.di, host.bp, host.sp, host.cs, host.flags, host.es);
    }
    uint16_t want_ax = s->in_dialog ? 0 : s->result;
    if (host.ax != want_ax || host.sp != (uint16_t)(SP_IN + 4) ||
        host.si != 0x1111 || host.di != 0x2222 || host.bp != 0x3333 ||
        host.ds != DS_SEG || host.cs != SEG_10AE)
        bad(s->name, "AX, SP, or a preserved register");

    int hi = 0;
    if (ovl || ovh || !same_calls(ll, nll, lh, nlh, &hi)) {
        bad(s->name, "calls");
        if (g_fail <= 4)
            dump_calls(ll, nll, lh, nlh);
    }
    if (hi)
        g_hibyte++;

    int want_ret = s->ret_ip != 0 && s->ret_ip != 0xFFFF;
    if (retl != (want_ret ? 1 : 0) || reth != retl)
        bad(s->name, "return dispatch");
    if (want_ret && (retl_seg != RET_CS || retl_off != s->ret_ip ||
                     reth_seg != retl_seg || reth_off != retl_off))
        bad(s->name, "return target");

    if (!seg_same(DLG_SEG))
        bad(s->name, "dialog");
    if (!seg_same(FONT_SEG))
        bad(s->name, "font");
    if (!seg_same(REC_SEG))
        bad(s->name, "record");
    if (!seg_same(TITLE_SEG))
        bad(s->name, "title");
    if (!seg_same(DS_SEG))
        bad(s->name, "DGROUP");
    if (memcmp(m_lift + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)),
               m_host + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)), 4) != 0)
        bad(s->name, "argument words");
}

static struct Spec spec(const char *name)
{
    struct Spec s;
    memset(&s, 0, sizeof s);
    s.name = name;
    s.count = 0;
    s.x = 20;
    s.y = 40;
    s.w = 80;
    s.h = 50;
    s.font_id = 2;
    s.limit = 0xFFFF;
    s.shade = 0;
    s.rand = 1;
    s.tw = 10;
    s.result = 0x68;
    s.rec6 = 1;
    s.rec8 = 2;
    s.ret_ip = 0xFFFF;
    s.types[0] = 2;
    s.types[1] = 1;
    s.types[2] = 0;
    s.types[3] = 3;
    return s;
}

int main(void)
{
    m_lift = calloc(1, MEM_SIZE);
    m_host = calloc(1, MEM_SIZE);
    if (!m_lift || !m_host) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    struct Spec s;
    s = spec("reentry");
    s.in_dialog = 1;
    check(&s);
    s = spec("reentry stack");
    s.in_dialog = 1;
    s.limit = 0;
    check(&s);
    s = spec("empty");
    check(&s);
    s = spec("title wide");
    s.title = 1;
    s.tw = 100;
    s.w = 40;
    check(&s);
    s = spec("title narrow");
    s.title = 1;
    s.tw = 8;
    s.w = 90;
    check(&s);
    s = spec("special mark");
    s.rec6 = 0x19;
    s.rec8 = 0xB;
    s.title = 1;
    check(&s);
    s = spec("glyph 0x41");
    s.rand = 2; /* 2 % 11 + 0x3F = 0x41, rewritten to 0x42 */
    check(&s);
    s = spec("glyph 0x43");
    s.rand = 4;
    s.mark_ax = 0x30;
    s.mark_dx = 0x6100;
    s.scroll = 0x10;
    check(&s);
    s = spec("negative rand");
    s.rand = 0xFFFB;
    check(&s);
    s = spec("two controls");
    s.count = 2;
    s.title = 1;
    check(&s);
    s = spec("shade on");
    s.shade = 5;
    s.count = 1;
    check(&s);
    s = spec("stack check");
    s.limit = 0;
    s.count = 1;
    s.title = 1;
    check(&s);
    s = spec("dispatch");
    s.ret_ip = 0x1234;
    s.count = 1;
    check(&s);
    s = spec("return ip 0");
    s.ret_ip = 0;
    check(&s);
    s = spec("negative box");
    s.x = 0xFFF0;
    s.y = 10;
    s.w = 0xFF00;
    s.h = 4;
    s.title = 1;
    s.tw = 20;
    check(&s);
    s = spec("high type");
    s.count = 1;
    s.types[0] = 0x4000;
    check(&s);
    s = spec("min rand");
    s.rand = 0x8000;
    check(&s);

    uint32_t rng = 0x129CDu;
    for (int i = 0; i < 40; i++) {
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        s = spec("random");
        s.in_dialog = (rng & 0x8000) ? 1 : 0;
        s.title = (rng & 0x4000) ? 1 : 0;
        s.count = (uint16_t)(rng & 3);
        s.x = (uint16_t)(rng >> 1);
        s.y = (uint16_t)(rng >> 8);
        s.w = (uint16_t)(20 + (rng & 0x3F));
        s.h = (uint16_t)(10 + ((rng >> 4) & 0x1F));
        s.scroll = (rng & 0x100) ? 0x18 : 0;
        s.shade = (rng & 0x200) ? 0 : 3;
        s.limit = (rng & 0x400) ? 0 : 0xFFFF;
        s.rand = (uint16_t)(rng >> 3);
        s.tw = (uint16_t)(rng & 0x7F);
        s.rec6 = (rng & 0x1000) ? 0x19 : 3;
        s.rec8 = (rng & 0x1000) ? 0xB : 4;
        s.types[0] = (uint16_t)(rng & 7);
        s.types[1] = (uint16_t)((rng >> 3) & 7);
        if ((rng & 0x80) && !s.in_dialog) {
            s.rand = 4;
            s.mark_ax = 0x40;
            s.mark_dx = 0x6200;
            s.rec6 = 1;
            s.rec8 = 1;
        }
        check(&s);
    }

    free(m_lift);
    free(m_host);
    if (g_unexpected) {
        fprintf(stderr, "unexpected callee (%ld)\n", g_unexpected);
        return 1;
    }
    if (g_hibyte == 0 || g_es == 0 || g_flags == 0 || g_flag_bits != FLAG_AF) {
        fprintf(stderr, "a documented deviation did not show up (hi %ld es %ld flags %ld bits %04x)\n",
                g_hibyte, g_es, g_flags, g_flag_bits);
        return 1;
    }
    if (g_fail) {
        fprintf(stderr, "run_dialog fidelity: %ld cases, %ld failures\n", g_cases, g_fail);
        return 1;
    }
    printf("run_dialog fidelity: %ld cases, hi-dev %ld, es-diff %ld, af-dev %ld, failures 0\n",
           g_cases, g_hibyte, g_es, g_flags);
    return 0;
}
