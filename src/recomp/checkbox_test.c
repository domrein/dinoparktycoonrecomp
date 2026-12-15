/*
 * checkbox_test.c - fidelity test for checkbox (linear 0x115FC).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/checkbox_test \
 *          src/recomp/dialog.c src/recomp/checkbox_test.c
 * No window, no game image, no SDL.
 *
 * lifted_checkbox is the body from 84ae21e^:src/recomp/gen/recomp_008.c,
 * copied verbatim (only the function name differs).
 *
 * The handler table at ds:DG_CTRLS is how this runs. set_control and
 * fn_135BA read AX:DX after they add 0xA to SP. run_dialog's paint
 * loop adds 0xA and increments its own SI. None of them reads BX, CX,
 * ES, or the flags: the add replaces the flags, and the next use of ES
 * is a fresh les.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG   0x1000
#define SP_IN    0x0800
#define DS_SEG   0x3000
#define CTRL_SEG 0x2000
#define CTRL_OFF 0x0100
#define FONT_SEG 0x4000
#define FONT_OFF 0x0000
#define LAB_SEG  0x5000
#define LAB_OFF  0x0020
#define RET_CS   0x0C6A
#define GLYPH_AT 0x76C

#define MAX_CALLS 24
#define MAX_ARGS  8

static uint8_t *m_lift, *m_host;
static long g_cases, g_fail, g_unexpected, g_hibyte, g_es, g_flags;
static uint16_t g_flag_bits;

static uint16_t g_lab_w, g_line, g_dc_ax;

struct Call {
    const char *name;
    uint16_t args[MAX_ARGS];
};

static struct Call g_log[MAX_CALLS];
static int g_nlog, g_overflow;

static void note(CPU *cpu, const char *name)
{
    if (g_nlog >= MAX_CALLS) {
        g_overflow++;
        return;
    }
    struct Call *c = &g_log[g_nlog++];
    c->name = name;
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
STUB(fn_037A4)
STUB(fn_04FB8)
STUB(fn_08D01)
STUB(fn_08DB7)
STUB(fn_0B354)
STUB(fn_0B6CD)
STUB(fn_0BB0B)
STUB(fn_0BEEA)
STUB(fn_0C0D9)
STUB(fn_0C15D)
STUB(fn_0C1F6)
STUB(fn_0C2EF)
STUB(fn_10D19)
STUB(fn_12F32)
STUB(fn_1273E)
STUB(fn_13638)
STUB(fn_13780)
STUB(fn_13898)
STUB(fn_01B4D)
STUB(fn_01D09)

void fn_031FF(CPU *cpu) { note(cpu, "fn_031FF"); retfar(cpu, 0, 0); }
void fn_06939(CPU *cpu) { note(cpu, "fn_06939"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_06A12(CPU *cpu) { note(cpu, "fn_06A12"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0B977(CPU *cpu) { note(cpu, "fn_0B977"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0DC76(CPU *cpu) { note(cpu, "fn_0DC76"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_0FA1E(CPU *cpu) { note(cpu, "fn_0FA1E"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_10224(CPU *cpu) { note(cpu, "fn_10224"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_1101A(CPU *cpu) { note(cpu, "fn_1101A"); retfar(cpu, 0xBEEF, 0xCAFE); }
void fn_127BB(CPU *cpu) { note(cpu, "fn_127BB"); retfar(cpu, 0xBEEF, 0xCAFE); }

void fn_10FD9(CPU *cpu)
{
    note(cpu, "fn_10FD9");
    retfar(cpu, g_lab_w, 0);
}

void fn_10F4A(CPU *cpu)
{
    note(cpu, "fn_10F4A");
    retfar(cpu, g_line, 0);
}

void fn_0DC3F(CPU *cpu)
{
    note(cpu, "fn_0DC3F");
    retfar(cpu, g_dc_ax, 0);
}

static unsigned g_ret_seg, g_ret_off;
static int g_ret_n;

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    (void)cpu;
    g_ret_seg = seg;
    g_ret_off = off;
    g_ret_n++;
    return 1;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    if (!recomp_dispatch(cpu, seg, off))
        cpu->sp = (uint16_t)(cpu->sp + 4);
}

/* BEGIN LIFTED */
static void lifted_checkbox(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("checkbox");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_115FC_000010;   /* ja 0x0010 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_115FC_000010:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov si, word es:[bx+0x6] */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov di, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_115FC_000033;   /* je 0x0033 */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_115FC_00004E;   /* je 0x004E */
    flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
    if (cc_ne(cpu)) goto L_fn_115FC_000030;  /* jne 0x0030 */
    goto L_fn_115FC_0001DA;                  /* jmp 0x01DA */
L_fn_115FC_000030:;
    goto L_fn_115FC_000252;                  /* jmp 0x0252 */
L_fn_115FC_000033:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_127BB(cpu);                           /* call 0x11BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_115FC_000252;                  /* jmp 0x0252 */
L_fn_115FC_00004E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xA); /* cmp word es:[bx+0xA], 0xA */
    if (cc_ge(cpu)) goto L_fn_115FC_00005E;  /* jge 0x005E */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(0xA)); /* mov word es:[bx+0xA], 0xA */
L_fn_115FC_00005E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 0xA); /* cmp word es:[bx+0x8], 0xA */
    if (cc_ge(cpu)) goto L_fn_115FC_00006E;  /* jge 0x006E */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0xA)); /* mov word es:[bx+0x8], 0xA */
L_fn_115FC_00006E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
    if (cc_ne(cpu)) goto L_fn_115FC_00007E;  /* jne 0x007E */
    goto L_fn_115FC_0001AB;                  /* jmp 0x01AB */
L_fn_115FC_00007E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
    { uint16_t _r = cpu->ax & 0x3; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_115FC_000094;   /* je 0x0094 */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_115FC_000091;  /* jne 0x0091 */
    goto L_fn_115FC_000142;                  /* jmp 0x0142 */
L_fn_115FC_000091:;
    goto L_fn_115FC_00018E;                  /* jmp 0x018E */
L_fn_115FC_000094:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xF9DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* cmp ax, word es:[bx+0x8] */
    if (cc_le(cpu)) goto L_fn_115FC_0000C0;  /* jle 0x00C0 */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xF9DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_115FC_0000C7;                  /* jmp 0x00C7 */
L_fn_115FC_0000C0:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
L_fn_115FC_0000C7:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10F4A(cpu);                           /* call 0xF94E */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76E))); /* mov dl, byte es:[bx+0x76E] */
    cpu->dh = (uint8_t)(0x0);                /* mov dh, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C))); /* mov bx, word es:[bx+0x76C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->bx)); /* add dx, bx */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* cmp dx, word es:[bx+0x4] */
    if (cc_ae(cpu)) goto L_fn_115FC_00012E;  /* jae 0x012E */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C))); /* mov dx, word es:[bx+0x76C] */
    { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shr dx, 0x1 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    goto L_fn_115FC_000135;                  /* jmp 0x0135 */
L_fn_115FC_00012E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
L_fn_115FC_000135:;
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10F4A(cpu);                           /* call 0xF94E */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, cpu->ax)); /* sub si, ax */
    goto L_fn_115FC_00018E;                  /* jmp 0x018E */
L_fn_115FC_000142:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov si, word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10FD9(cpu);                           /* call 0xF9DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* sub ax, word es:[bx+0x8] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C)))); /* add ax, word es:[bx+0x76C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_10F4A(cpu);                           /* call 0xF94E */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
L_fn_115FC_00018E:;
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->di);                    /* push di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xFA1E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_115FC_0001AB:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B977(cpu);                           /* call 0B29:06E7 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
L_fn_115FC_0001DA:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC3F(cpu);                           /* call 0D88:03BF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76E))); /* mov al, byte es:[bx+0x76E] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C))); /* push word es:[bx+0x76C] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+0xE] */
    if (cc_e(cpu)) goto L_fn_115FC_000231;   /* je 0x0231 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_115FC_000233;                  /* jmp 0x0233 */
L_fn_115FC_000231:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_115FC_000233:;
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4B)); /* add ax, 0x4B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0DC76(cpu);                           /* call 0D88:03F6 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
    if (cc_ne(cpu)) goto L_fn_115FC_000252;  /* jne 0x0252 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
    goto L_fn_115FC_000252;                  /* jmp 0x0252 */
L_fn_115FC_000252:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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
    uint16_t msg, vlo, vhi;
    uint16_t x, y, w, h, flags, id;
    int label;
    uint16_t scroll, painting, font_id, limit;
    uint16_t glyph_w, glyph_h;
    uint16_t lab_w, line, dc_ax;
    uint16_t ret_ip;
};

static void fill(uint8_t *m, const struct Spec *s)
{
    memset(m, 0xA5, MEM_SIZE);
    w16(m, DS_SEG, DG_STACK_LIM, s->limit);
    w16(m, DS_SEG, DG_SCROLL, s->scroll);
    w16(m, DS_SEG, DG_PAINTING, s->painting);
    w16(m, DS_SEG, DG_FONT_ID, s->font_id);
    w16(m, DS_SEG, DG_FONT, FONT_OFF);
    w16(m, DS_SEG, (uint16_t)(DG_FONT + 2), FONT_SEG);
    w16(m, FONT_SEG, (uint16_t)(FONT_OFF + GLYPH_AT), s->glyph_w);
    m[seg_off(FONT_SEG, (uint16_t)(FONT_OFF + GLYPH_AT + 2))] = (uint8_t)s->glyph_h;

    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x0), 2);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x2), s->id);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x4), s->x);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x6), s->y);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x8), s->w);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0xA), s->h);
    w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0xC), s->flags);
    if (s->label) {
        w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x12), LAB_OFF);
        w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x14), LAB_SEG);
        m[seg_off(LAB_SEG, LAB_OFF)] = 'M';
    } else {
        w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x12), 0);
        w16(m, CTRL_SEG, (uint16_t)(CTRL_OFF + 0x14), 0);
    }

    w16(m, SS_SEG, (uint16_t)(SP_IN + 0), s->ret_ip);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), CTRL_OFF);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), CTRL_SEG);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 8), s->msg);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 10), s->vlo);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 12), s->vhi);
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
    if (g_fail <= 16)
        fprintf(stderr, "%s: %s\n", name, why);
}

/* fn_1101A and fn_0FA1E read these words as bytes. The lift's
 * `mov al, imm` leaves AH, which those callees never load. */
static int byte_slot(const char *name, int i)
{
    if (strcmp(name, "fn_1101A") == 0 && i == 5)
        return 1;
    if (strcmp(name, "fn_0FA1E") == 0 && (i == 0 || i == 5))
        return 1;
    return 0;
}

static int same_calls(const struct Call *a, int na, const struct Call *b, int nb, int *hi)
{
    if (na != nb)
        return 0;
    for (int i = 0; i < na; i++) {
        if (strcmp(a[i].name, b[i].name) != 0)
            return 0;
        for (int k = 0; k < MAX_ARGS; k++) {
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
    for (int i = 0; i < n; i++) {
        const struct Call *x = i < na ? &a[i] : NULL;
        const struct Call *y = i < nb ? &b[i] : NULL;
        fprintf(stderr, "  L %-8s", x ? x->name : "-");
        if (x)
            for (int k = 0; k < MAX_ARGS; k++)
                fprintf(stderr, " %04x", x->args[k]);
        fprintf(stderr, "\n  H %-8s", y ? y->name : "-");
        if (y)
            for (int k = 0; k < MAX_ARGS; k++)
                fprintf(stderr, " %04x", y->args[k]);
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
    g_lab_w = s->lab_w;
    g_line = s->line;
    g_dc_ax = s->dc_ax;
    fill(m_lift, s);
    memcpy(m_host, m_lift, MEM_SIZE);

    CPU lift, host;
    prime(&lift, m_lift);
    prime(&host, m_host);

    reset_log();
    lifted_checkbox(&lift);
    struct Call ll[MAX_CALLS];
    int nll = g_nlog, ovl = g_overflow, retl = g_ret_n;
    unsigned retl_seg = g_ret_seg, retl_off = g_ret_off;
    memcpy(ll, g_log, sizeof ll);

    reset_log();
    checkbox(&host);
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
        if (g_fail <= 6)
            fprintf(stderr,
                    "  L ax %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x ds %04x es %04x fl %04x\n"
                    "  H ax %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x ds %04x es %04x fl %04x\n",
                    lift.ax, lift.dx, lift.si, lift.di, lift.bp, lift.sp, lift.cs, lift.ds, lift.es, lift.flags,
                    host.ax, host.dx, host.si, host.di, host.bp, host.sp, host.cs, host.ds, host.es, host.flags);
    }
    if (host.ax != 0 || host.dx != 0 || host.sp != (uint16_t)(SP_IN + 4) ||
        host.si != 0x1111 || host.di != 0x2222 || host.bp != 0x3333 ||
        host.ds != DS_SEG || host.cs != SEG_10AE)
        bad(s->name, "AX:DX, SP, or a preserved register");

    int hi = 0;
    if (ovl || ovh || !same_calls(ll, nll, lh, nlh, &hi)) {
        bad(s->name, "calls");
        if (g_fail <= 6)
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

    if (!seg_same(CTRL_SEG))
        bad(s->name, "control record");
    if (!seg_same(FONT_SEG))
        bad(s->name, "font");
    if (!seg_same(LAB_SEG))
        bad(s->name, "label");
    if (!seg_same(DS_SEG))
        bad(s->name, "DGROUP");
    if (memcmp(m_lift + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)),
               m_host + seg_off(SS_SEG, (uint16_t)(SP_IN + 4)), 10) != 0)
        bad(s->name, "argument words");
}

static struct Spec spec(const char *name, uint16_t msg)
{
    struct Spec s;
    memset(&s, 0, sizeof s);
    s.name = name;
    s.msg = msg;
    s.x = 40;
    s.y = 20;
    s.w = 30;
    s.h = 12;
    s.id = 0x68;
    s.label = 1;
    s.scroll = 0;
    s.painting = 1;
    s.font_id = 3;
    s.limit = 0xFFFF;
    s.glyph_w = 10;
    s.glyph_h = 8;
    s.lab_w = 12;
    s.line = 8;
    s.dc_ax = 0xAB34;
    s.ret_ip = 0xFFFF;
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
    s = spec("other message", 0);
    check(&s);
    s = spec("callback", 3);
    s.vlo = 1;
    s.vhi = 0;
    check(&s);
    s = spec("callback stack", 3);
    s.limit = 0;
    s.vlo = 0x1111;
    s.vhi = 0x2222;
    check(&s);
    s = spec("draw wide label", 0x32);
    s.flags = 0;
    s.lab_w = 40;
    s.w = 10;
    check(&s);
    s = spec("draw narrow label", 0x32);
    s.flags = 0;
    s.lab_w = 4;
    s.w = 30;
    check(&s);
    s = spec("draw left", 0x32);
    s.flags = 1;
    s.lab_w = 20;
    check(&s);
    s = spec("draw place 2", 0x32);
    s.flags = 2;
    check(&s);
    s = spec("draw place 3", 0x32);
    s.flags = 0x103;
    check(&s);
    s = spec("draw no label", 0x32);
    s.label = 0;
    check(&s);
    s = spec("draw tiny box", 0x32);
    s.w = 2;
    s.h = 1;
    s.flags = 1;
    check(&s);
    s = spec("set off", 0x35);
    s.vlo = 0;
    s.vhi = 0;
    check(&s);
    s = spec("set on", 0x35);
    s.vlo = 1;
    s.vhi = 0;
    check(&s);
    s = spec("set high", 0x35);
    s.vlo = 0;
    s.vhi = 0x8000;
    check(&s);
    s = spec("paint cursor", 0x32);
    s.painting = 0;
    s.flags = 1;
    check(&s);
    s = spec("scrolled", 0x32);
    s.scroll = 0x40;
    s.flags = 1;
    check(&s);
    s = spec("negative x", 0x32);
    s.x = 0xFFF0;
    s.flags = 0;
    s.lab_w = 80;
    s.w = 10;
    check(&s);
    s = spec("tall line", 0x32);
    s.flags = 1;
    s.line = 0x0210;
    check(&s);
    s = spec("dispatch", 0x35);
    s.ret_ip = 0x1234;
    s.vlo = 1;
    check(&s);
    s = spec("return ip 0", 0x35);
    s.ret_ip = 0;
    check(&s);
    s = spec("stack check", 0x32);
    s.limit = 0;
    s.flags = 1;
    check(&s);
    s = spec("equal width", 0x32);
    s.flags = 0;
    s.lab_w = 30;
    s.w = 30;
    check(&s);
    s = spec("zero glyph", 0x32);
    s.glyph_w = 0;
    s.glyph_h = 0;
    s.flags = 1;
    check(&s);

    uint32_t rng = 0x115FCu;
    for (int i = 0; i < 60; i++) {
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        s = spec("random", (uint16_t)(rng & 1 ? (rng & 2 ? 0x32 : 0x35) : (rng & 4 ? 3 : (rng & 0x3F))));
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        s.x = (uint16_t)rng;
        s.y = (uint16_t)(rng >> 8);
        s.w = (uint16_t)(rng >> 16);
        s.h = (uint16_t)((rng >> 4) & 0x3F);
        s.flags = (uint16_t)(rng & 0x103);
        s.label = (rng & 0x80) ? 1 : 0;
        s.vlo = (uint16_t)(rng >> 3);
        s.vhi = (rng & 0x100) ? 0 : (uint16_t)(rng >> 9);
        s.scroll = (rng & 0x200) ? 0x20 : 0;
        s.painting = (rng & 0x400) ? 0 : 1;
        s.limit = (rng & 0x800) ? 0 : 0xFFFF;
        s.lab_w = (uint16_t)(1 + (rng & 0x7F));
        s.line = (rng & 0x1000) ? 0x0180 : 9;
        s.glyph_w = (uint16_t)(rng & 0x1F);
        s.glyph_h = (uint16_t)((rng >> 5) & 0x1F);
        s.id = (uint16_t)(0x60 + (rng & 7));
        check(&s);
    }

    free(m_lift);
    free(m_host);
    if (g_unexpected) {
        fprintf(stderr, "unexpected callee (%ld calls)\n", g_unexpected);
        return 1;
    }
    if (g_hibyte == 0 || g_es == 0 || g_flags == 0 || g_flag_bits != FLAG_AF) {
        fprintf(stderr, "a documented deviation did not show up (hi %ld es %ld flags %ld bits %04x)\n",
                g_hibyte, g_es, g_flags, g_flag_bits);
        return 1;
    }
    if (g_fail) {
        fprintf(stderr, "checkbox fidelity: %ld cases, %ld failures\n", g_cases, g_fail);
        return 1;
    }
    printf("checkbox fidelity: %ld cases, hi-dev %ld, es-diff %ld, af-dev %ld, failures 0\n",
           g_cases, g_hibyte, g_es, g_flags);
    return 0;
}
