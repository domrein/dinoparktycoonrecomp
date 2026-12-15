/*
 * fn_02FA6_test.c - fidelity test for the host _setargv in dino_impl.c.
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/fn_02FA6_test \
 *          src/recomp/dino_impl.c src/recomp/fn_02FA6_test.c
 * No window, no game image, no SDL.
 *
 * lifted_fn_02FA6 is the dead tail copied from recomp_002.c lines 3795-3951
 * (the image bytes at linear 0x2FA6, which the lifter left inside fn_02E38).
 * fn_03039 is that tail's near helper, copied from its real split at lines
 * 4004-4034. The host is fn_02FA6. cpu->cs and RECOMP_ENTER are set on entry
 * because this tail inherited them from fn_02E38.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_disp, g_abort;
static unsigned g_disp_seg, g_disp_off;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    if (seg == 0x27 && off == 0xA) { g_abort++; return 1; }
    g_disp++;
    g_disp_seg = seg;
    g_disp_off = off;
    return 1;
}

void int_handler(CPU *cpu, int vec)
{
    (void)cpu;
    fprintf(stderr, "int_handler %d\n", vec);
    exit(1);
}

void fn_03039(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_03039");
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_03039_00000B;   /* je 0x000B */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_03039_00000B;  /* jne 0x000B */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_03039_00000B:;
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->flags |= FLAG_CF;                   /* stc */
    if (cpu->cx == 0) goto L_fn_03039_000027; /* jcxz 0x0027 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x22)); /* sub al, 0x22 */
    if (cc_e(cpu)) goto L_fn_03039_000027;   /* je 0x0027 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x22)); /* add al, 0x22 */
    flags_cmp8(cpu, cpu->al, 0x5C);          /* cmp al, 0x5C */
    if (cc_ne(cpu)) goto L_fn_03039_000025;  /* jne 0x0025 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), 0x22); /* cmp byte ds:[si], 0x22 */
    if (cc_ne(cpu)) goto L_fn_03039_000025;  /* jne 0x0025 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_03039_000025:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
L_fn_03039_000027:;
    cpu->sp += 2; return;                    /* ret */
}

static void lifted_fn_02FA6(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02FA6");
    mem_write16(cpu, cpu->ds, 0x7918, (uint16_t)(pop16(cpu))); /* pop word ds:[0x7918] */
    mem_write16(cpu, cpu->ds, 0x791A, (uint16_t)(pop16(cpu))); /* pop word ds:[0x791A] */
    mem_write16(cpu, cpu->ds, 0x791C, (uint16_t)(pop16(cpu))); /* pop word ds:[0x791C] */
    mem_write16(cpu, SEG_0000, 0x2FA4, (uint16_t)(cpu->ds)); /* mov word cs:[0x2FA4], ds */
    mem_write16(cpu, cpu->ds, 0x791E, (uint16_t)(cpu->si)); /* mov word ds:[0x791E], si */
    mem_write16(cpu, cpu->ds, 0x7920, (uint16_t)(cpu->di)); /* mov word ds:[0x7920], di */
    cpu->flags &= ~FLAG_DF;                  /* cld */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7B)); /* mov es, word ds:[0x7B] */
    cpu->si = (uint16_t)(0x80);              /* mov si, 0x80 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
    cpu->al = mem_read8(cpu, cpu->es, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->bp = (uint16_t)(cpu->es);           /* mov bp, es */
    { uint16_t _t = cpu->si; cpu->si = (uint16_t)(cpu->dx); cpu->dx = (uint16_t)(_t); } /* xchg si, dx */
    { uint16_t _t = cpu->ax; cpu->ax = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg ax, bx */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x75)); /* mov si, word ds:[0x75] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    cpu->cx = (uint16_t)(0x1);               /* mov cx, 0x1 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7D), 0x3); /* cmp byte ds:[0x7D], 0x3 */
    if (cc_b(cpu)) goto L_fn_02E38_0001BA;   /* jb 0x01BA */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ds, 0x77)); /* mov es, word ds:[0x77] */
    cpu->di = (uint16_t)(cpu->si);           /* mov di, si */
    cpu->cl = (uint8_t)(0x7F);               /* mov cl, 0x7F */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    if (cpu->cx == 0) goto L_fn_02E38_000229; /* jcxz 0x0229 */
    { uint8_t _r = cpu->cl ^ 0x7F; flags_logic8(cpu, _r); cpu->cl = (uint8_t)(_r); } /* xor cl, 0x7F */
L_fn_02E38_0001BA:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    { uint16_t _r = cpu->ax & 0xFFFE; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFFE */
    cpu->di = (uint16_t)(cpu->sp);           /* mov di, sp */
    cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
    if (cc_b(cpu)) goto L_fn_02E38_000229;   /* jb 0x0229 */
    cpu->sp = (uint16_t)(cpu->di);           /* mov sp, di */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    push16(cpu, cpu->cx);                    /* push cx */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
        mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
    }
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    cpu->ds = (uint16_t)(cpu->bp);           /* mov ds, bp */
    { uint16_t _t = cpu->dx; cpu->dx = (uint16_t)(cpu->si); cpu->si = (uint16_t)(_t); } /* xchg dx, si */
    { uint16_t _t = cpu->cx; cpu->cx = (uint16_t)(cpu->bx); cpu->bx = (uint16_t)(_t); } /* xchg cx, bx */
    cpu->ax = (uint16_t)(cpu->bx);           /* mov ax, bx */
    cpu->dx = (uint16_t)(cpu->ax);           /* mov dx, ax */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_02E38_0001E1:;
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03039(cpu);                           /* call 0x0201 */
    if (cc_a(cpu)) goto L_fn_02E38_0001F1;   /* ja 0x01F1 */
L_fn_02E38_0001E6:;
    if (cc_b(cpu)) goto L_fn_02E38_00022E;   /* jb 0x022E */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_03039(cpu);                           /* call 0x0201 */
    RECOMP_TICK(cpu);
    if (cc_a(cpu)) goto L_fn_02E38_0001E6;   /* ja 0x01E6 */
L_fn_02E38_0001F1:;
    flags_cmp8(cpu, cpu->al, 0x20);          /* cmp al, 0x20 */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    flags_cmp8(cpu, cpu->al, 0xD);           /* cmp al, 0xD */
    if (cc_e(cpu)) goto L_fn_02E38_0001FD;   /* je 0x01FD */
    flags_cmp8(cpu, cpu->al, 0x9);           /* cmp al, 0x9 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_02E38_0001E1;  /* jne 0x01E1 */
L_fn_02E38_0001FD:;
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    RECOMP_TICK(cpu);
    goto L_fn_02E38_0001E1;                  /* jmp 0x01E1 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_02E38_00020C;   /* je 0x020C */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    if (cc_ne(cpu)) goto L_fn_02E38_00020C;  /* jne 0x020C */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
L_fn_02E38_00020C:;
    { uint8_t _t = cpu->al; cpu->al = (uint8_t)(cpu->ah); cpu->ah = (uint8_t)(_t); } /* xchg al, ah */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    cpu->flags |= FLAG_CF;                   /* stc */
    if (cpu->cx == 0) goto L_fn_02E38_000228; /* jcxz 0x0228 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
    cpu->al = (uint8_t)(flags_sub8(cpu, cpu->al, 0x22)); /* sub al, 0x22 */
    if (cc_e(cpu)) goto L_fn_02E38_000228;   /* je 0x0228 */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x22)); /* add al, 0x22 */
    flags_cmp8(cpu, cpu->al, 0x5C);          /* cmp al, 0x5C */
    if (cc_ne(cpu)) goto L_fn_02E38_000226;  /* jne 0x0226 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, cpu->si), 0x22); /* cmp byte ds:[si], 0x22 */
    if (cc_ne(cpu)) goto L_fn_02E38_000226;  /* jne 0x0226 */
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
L_fn_02E38_000226:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
L_fn_02E38_000228:;
    cpu->sp += 2; return;                    /* ret */
L_fn_02E38_000229:;
    /* nop */                                /* nop */
    /* nop */                                /* nop */
    recomp_dispatch(cpu, 0x27, 0xA); return; /* tail-jmp 0x00027A */ /* jmp 0xD442 */
L_fn_02E38_00022E:;
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->dx)); /* add cx, dx */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    mem_write16(cpu, cpu->ds, 0x7912, (uint16_t)(cpu->bx)); /* mov word ds:[0x7912], bx */
    { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->bx)); /* add bx, bx */
    cpu->si = (uint16_t)(cpu->sp);           /* mov si, sp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, cpu->bx)); /* sub bp, bx */
    RECOMP_TICK(cpu);
    if (cc_b(cpu)) goto L_fn_02E38_000229;   /* jb 0x0229 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    mem_write16(cpu, cpu->ds, 0x7914, (uint16_t)(cpu->bp)); /* mov word ds:[0x7914], bp */
    mem_write16(cpu, cpu->ds, 0x7916, (uint16_t)(cpu->ss)); /* mov word ds:[0x7916], ss */
L_fn_02E38_000251:;
    if (cpu->cx == 0) goto L_fn_02E38_000264; /* jcxz 0x0264 */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->si)); /* mov word ss:[bp], si */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ss)); /* mov word ss:[bp+0x2], ss */
    cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 0x4)); /* add bp, 0x4 */
L_fn_02E38_00025C:;
    cpu->al = mem_read8(cpu, cpu->ss, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_02E38_00025C; /* loopnz 0x025C */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_02E38_000251;   /* je 0x0251 */
L_fn_02E38_000264:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, cpu->bp, (uint16_t)(cpu->ax)); /* mov word ss:[bp], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+0x2], ax */
    cpu->ds = (uint16_t)(mem_read16(cpu, SEG_0000, 0x2FA4)); /* mov ds, word cs:[0x2FA4] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0x791E)); /* mov si, word ds:[0x791E] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7920)); /* mov di, word ds:[0x7920] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791C)); /* push word ds:[0x791C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x791A)); /* push word ds:[0x791A] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7912)); /* mov ax, word ds:[0x7912] */
    mem_write16(cpu, cpu->ds, 0x6B, (uint16_t)(cpu->ax)); /* mov word ds:[0x6B], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7916)); /* mov ax, word ds:[0x7916] */
    mem_write16(cpu, cpu->ds, 0x6F, (uint16_t)(cpu->ax)); /* mov word ds:[0x6F], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7914)); /* mov ax, word ds:[0x7914] */
    mem_write16(cpu, cpu->ds, 0x6D, (uint16_t)(cpu->ax)); /* mov word ds:[0x6D], ax */
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7918)); return; /* jmp word ds:[0x7918] */
}

#define DS_SEG     0x3020
#define SS_SEG     0x5000
#define PSP_SEG    0x2000
#define SP_IN      0x8000
#define RET_IP     0x0210
#define SAVED_ES   0x3020
#define WALKER_RET 0x0142
#define ENTRY_SI   0x1111
#define ENTRY_DI   0x2222
#define ENTRY_ES   0x3333
#define ENTRY_AX   0x5555

enum { MODE_EMPTY, MODE_DF, MODE_ARG, N_MODES };

static long g_cases, g_fail;
static long g_argc, g_argv, g_sp, g_jmp, g_df, g_es, g_slot, g_ax;

static const char *mode_name[] = { "empty", "df", "arg" };

static void setup(CPU *c, uint8_t *mem, int mode)
{
    memset(mem, 0, MEM_SIZE);
    memset(c, 0, sizeof *c);
    c->mem = mem;
    c->ds = DS_SEG;
    c->ss = SS_SEG;
    c->es = ENTRY_ES;
    c->cs = SEG_0000;
    c->si = ENTRY_SI;
    c->di = ENTRY_DI;
    c->sp = SP_IN;
    c->ax = ENTRY_AX;
    c->bx = 0x3333;
    c->cx = 0x6666;
    c->dx = 0x4444;
    c->bp = 0x7777;
    c->flags = (mode == MODE_DF) ? FLAG_DF : 0;
    mem_write16(c, SS_SEG, SP_IN, RET_IP);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 2), SAVED_ES);
    mem_write16(c, SS_SEG, (uint16_t)(SP_IN + 4), WALKER_RET);
    mem_write16(c, DS_SEG, 0x7B, PSP_SEG);
    mem_write8(c, DS_SEG, 0x7D, 2);            /* DOS major < 3: skip the env scan */
    if (mode == MODE_ARG) {
        mem_write8(c, PSP_SEG, 0x80, 3);
        mem_write8(c, PSP_SEG, 0x81, ' ');
        mem_write8(c, PSP_SEG, 0x82, 'h');
        mem_write8(c, PSP_SEG, 0x83, 'i');
        mem_write8(c, PSP_SEG, 0x84, 0x0D);
    } else {
        mem_write8(c, PSP_SEG, 0x80, 0);
        mem_write8(c, PSP_SEG, 0x81, 0x0D);
    }
}

static int str_eq(CPU *c, uint16_t seg, uint16_t off, const char *s)
{
    for (;;) {
        uint8_t b = mem_read8(c, seg, off++);
        if (b != (uint8_t)*s) return 0;
        if (b == 0) return 1;
        s++;
    }
}

static void check_argv(CPU *c, int mode)
{
    uint16_t argc = mem_read16(c, DS_SEG, 0x6B);
    uint16_t off = mem_read16(c, DS_SEG, 0x6D);
    uint16_t seg = mem_read16(c, DS_SEG, 0x6F);
    uint16_t want = (mode == MODE_ARG) ? 2 : 1;
    if (argc != want || seg != SS_SEG) {
        fprintf(stderr, "  image argc/seg %u %04x (want %u %04x)\n", argc, seg, want, SS_SEG);
        g_fail++;
        return;
    }
    uint16_t p0 = mem_read16(c, seg, off);
    uint16_t s0 = mem_read16(c, seg, (uint16_t)(off + 2));
    if (s0 != SS_SEG || !str_eq(c, s0, p0, "")) {
        fprintf(stderr, "  argv0 %04x:%04x\n", s0, p0);
        g_fail++;
    }
    if (mode == MODE_ARG) {
        uint16_t p1 = mem_read16(c, seg, (uint16_t)(off + 4));
        uint16_t s1 = mem_read16(c, seg, (uint16_t)(off + 6));
        if (s1 != SS_SEG || !str_eq(c, s1, p1, "hi")) {
            fprintf(stderr, "  argv1 %04x:%04x\n", s1, p1);
            g_fail++;
        }
        if (mem_read16(c, seg, (uint16_t)(off + 8)) != 0 ||
            mem_read16(c, seg, (uint16_t)(off + 10)) != 0) {
            fprintf(stderr, "  argv2 not null\n");
            g_fail++;
        }
    } else if (mem_read16(c, seg, (uint16_t)(off + 4)) != 0 ||
               mem_read16(c, seg, (uint16_t)(off + 6)) != 0) {
        fprintf(stderr, "  argv1 not null\n");
        g_fail++;
    }
}

static void run(int mode)
{
    uint8_t *mi = calloc(1, MEM_SIZE);
    uint8_t *mh = calloc(1, MEM_SIZE);
    CPU li, ho;
    if (!mi || !mh) { fprintf(stderr, "oom\n"); exit(1); }
    setup(&li, mi, mode);
    setup(&ho, mh, mode);
    g_disp = 0;
    g_abort = 0;
    g_disp_seg = 0;
    g_disp_off = 0;
    lifted_fn_02FA6(&li);
    int img_disp = g_disp, img_abort = g_abort;
    unsigned img_seg = g_disp_seg, img_off = g_disp_off;
    g_disp = 0;
    g_abort = 0;
    fn_02FA6(&ho);

    g_cases++;
    int bad = 0;
    if (img_abort || g_abort) {
        fprintf(stderr, "%s: abort image %d host %d\n", mode_name[mode], img_abort, g_abort);
        bad++;
    }
    if (img_disp != 1 || img_seg != SEG_0000 || img_off != RET_IP) {
        fprintf(stderr, "%s: image jmp %d %04x:%04x\n", mode_name[mode], img_disp, img_seg, img_off);
        bad++;
    }
    if (g_disp != 0) {
        fprintf(stderr, "%s: host dispatched %d\n", mode_name[mode], g_disp);
        bad++;
    }
    if (li.ds != DS_SEG || li.si != ENTRY_SI || li.di != ENTRY_DI) {
        fprintf(stderr, "%s: image ds/si/di %04x %04x %04x\n", mode_name[mode], li.ds, li.si, li.di);
        bad++;
    }
    if (ho.ds != DS_SEG || ho.si != ENTRY_SI || ho.di != ENTRY_DI) {
        fprintf(stderr, "%s: host ds/si/di %04x %04x %04x\n", mode_name[mode], ho.ds, ho.si, ho.di);
        bad++;
    }
    if (mem_read16(&li, li.ss, li.sp) != SAVED_ES ||
        mem_read16(&li, li.ss, (uint16_t)(li.sp + 2)) != WALKER_RET) {
        fprintf(stderr, "%s: image cont %04x %04x sp %04x\n", mode_name[mode],
                mem_read16(&li, li.ss, li.sp),
                mem_read16(&li, li.ss, (uint16_t)(li.sp + 2)), li.sp);
        bad++;
    }
    if (ho.sp != (uint16_t)(SP_IN + 2) ||
        mem_read16(&ho, ho.ss, ho.sp) != SAVED_ES ||
        mem_read16(&ho, ho.ss, (uint16_t)(ho.sp + 2)) != WALKER_RET) {
        fprintf(stderr, "%s: host cont sp %04x\n", mode_name[mode], ho.sp);
        bad++;
    }
    if ((li.flags & FLAG_DF) != 0) {
        fprintf(stderr, "%s: image DF still set\n", mode_name[mode]);
        bad++;
    }
    if (li.es != SS_SEG) {
        fprintf(stderr, "%s: image ES %04x\n", mode_name[mode], li.es);
        bad++;
    }
    if (mem_read16(&li, SEG_0000, 0x2FA4) != DS_SEG) {
        fprintf(stderr, "%s: image cs slot %04x\n", mode_name[mode],
                mem_read16(&li, SEG_0000, 0x2FA4));
        bad++;
    }
    if (li.sp >= ho.sp) {
        fprintf(stderr, "%s: image sp %04x not below host %04x\n", mode_name[mode], li.sp, ho.sp);
        bad++;
    }
    if (mem_read16(&li, DS_SEG, 0x6D) != (uint16_t)(li.sp + 4) ||
        mem_read16(&li, DS_SEG, 0x6F) != SS_SEG) {
        fprintf(stderr, "%s: image argv %04x:%04x sp %04x\n", mode_name[mode],
                mem_read16(&li, DS_SEG, 0x6F), mem_read16(&li, DS_SEG, 0x6D), li.sp);
        bad++;
    }
    check_argv(&li, mode);
    if (mem_read16(&ho, DS_SEG, 0x6B) != 0 ||
        mem_read16(&ho, DS_SEG, 0x6D) != 0 ||
        mem_read16(&ho, DS_SEG, 0x6F) != 0) {
        fprintf(stderr, "%s: host wrote argc/argv\n", mode_name[mode]);
        bad++;
    }

    if (mem_read16(&li, DS_SEG, 0x6B) != mem_read16(&ho, DS_SEG, 0x6B)) g_argc++;
    if (mem_read16(&li, DS_SEG, 0x6D) != mem_read16(&ho, DS_SEG, 0x6D) ||
        mem_read16(&li, DS_SEG, 0x6F) != mem_read16(&ho, DS_SEG, 0x6F)) g_argv++;
    if (li.sp != ho.sp) g_sp++;
    if (img_disp != g_disp) g_jmp++;
    if ((li.flags & FLAG_DF) != (ho.flags & FLAG_DF)) g_df++;
    if (li.es != ho.es) g_es++;
    if (mem_read16(&li, SEG_0000, 0x2FA4) != mem_read16(&ho, SEG_0000, 0x2FA4)) g_slot++;
    if (li.ax != ho.ax) g_ax++;
    g_fail += bad;
    free(mi);
    free(mh);
}

int main(void)
{
    for (int m = 0; m < N_MODES; m++) run(m);
    printf("fn_02FA6_test: %ld cases, argc-dev %ld, argv-dev %ld, sp-dev %ld, jmp-dev %ld, df-dev %ld, es-dev %ld, slot-dev %ld, ax-dev %ld, failures %ld\n",
           g_cases, g_argc, g_argv, g_sp, g_jmp, g_df, g_es, g_slot, g_ax, g_fail);
    if (g_fail) return 1;
    if (g_argc == 0 || g_argv == 0 || g_sp == 0 || g_jmp == 0 || g_df == 0 ||
        g_es == 0 || g_slot == 0 || g_ax == 0) {
        fprintf(stderr, "a deviation the host keeps was not observed\n");
        return 1;
    }
    return 0;
}
