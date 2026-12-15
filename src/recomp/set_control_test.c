/*
 * set_control_test.c - fidelity test for set_control (linear 0x13712).
 *
 * Build: clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp -o bin/set_control_test \
 *          src/recomp/dialog.c src/recomp/set_control_test.c
 * No window, no game image, no SDL.
 *
 * lifted_set_control is the body from b14e380^:src/recomp/gen/recomp_009.c,
 * copied verbatim (only the function name differs), including the bytes
 * the lifter left after the retf. Those bytes are the next routines; the
 * retf returns, so a stub fails the test if they ever run.
 *
 * fn_0CFCC and fn_2954F are the callers (13 sites). Each one adds 6 to SP
 * and does not read AX:DX or the flags. SI, DI, BP, and DS are the
 * caller's. The handler's AX:DX is still compared, because the dispatch
 * table can reach this function and that pair is what a handler returns.
 */
#include "gen/recomp_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SS_SEG 0x1000
#define SP_IN  0x0800
#define DS_SEG 0x3000
#define DLG_SEG 0x2000
#define DLG_OFF 0x0100
#define RET_CS 0x0C6A

static uint8_t *m_lift, *m_host;
static long g_cases, g_fail, g_unexpected, g_af;

static int g_stack_n, g_lookup_n;
static uint16_t g_lookup_id;
static int g_handler_n, g_ret_n;
static unsigned g_handler_seg, g_handler_off, g_ret_seg, g_ret_off;
static uint16_t g_handler_flags, g_handler_args[5];

static uint16_t g_want_index;

static void unexpected(const char *name)
{
    g_unexpected++;
    if (g_unexpected <= 8)
        fprintf(stderr, "unexpected call %s\n", name);
}

#define STUB(name) void name(CPU *cpu) { (void)cpu; unexpected(#name); }

STUB(fn_027A6)
STUB(fn_037A4)
STUB(fn_04FB8)
STUB(fn_06939)
STUB(fn_06A12)
STUB(fn_08D01)
STUB(fn_08DB7)
STUB(fn_0B354)
STUB(fn_0B6CD)
STUB(fn_0BB0B)
STUB(fn_0BEEA)
STUB(fn_0B977)
STUB(fn_0C0D9)
STUB(fn_0C15D)
STUB(fn_0C1F6)
STUB(fn_0C2EF)
STUB(fn_0DC3F)
STUB(fn_0DC76)
STUB(fn_0FA1E)
STUB(fn_10224)
STUB(fn_10D19)
STUB(fn_10F4A)
STUB(fn_10FD9)
STUB(fn_1101A)
STUB(fn_127BB)
STUB(fn_12F32)
STUB(fn_13638)
STUB(fn_13780)
STUB(fn_13898)
STUB(fn_01B4D)
STUB(fn_01D09)
STUB(fn_2EF2B)
STUB(fn_2F28C)
STUB(fn_2F498)
STUB(fn_2F5A7)

void fn_031FF(CPU *cpu)
{
    g_stack_n++;
    pop16(cpu);
    pop16(cpu);
}

void fn_1273E(CPU *cpu)
{
    g_lookup_id = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    g_lookup_n++;
    pop16(cpu);
    pop16(cpu);
    cpu->ax = g_want_index;
    cpu->dx = 0x2222;
}

int recomp_dispatch(CPU *cpu, unsigned seg, unsigned off)
{
    /* Handler pointers live at segment 0x4000. Anything else is the
     * retf back to the caller, which has already popped its frame. */
    if (seg == 0x4000) {
        g_handler_n++;
        g_handler_seg = seg;
        g_handler_off = off;
        g_handler_flags = cpu->flags;
        for (int i = 0; i < 5; i++)
            g_handler_args[i] = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4 + i * 2));
        cpu->ax = 0x1234;
        cpu->dx = 0x5678;
        cpu->bx = 0xBEEF;
        cpu->flags = 0xC046;
        pop16(cpu);
        pop16(cpu);
        return 1;
    }
    g_ret_n++;
    g_ret_seg = seg;
    g_ret_off = off;
    return 1;
}

void dispatch_far(CPU *cpu, unsigned seg, unsigned off)
{
    if (!recomp_dispatch(cpu, seg, off))
        cpu->sp = (uint16_t)(cpu->sp + 4);
}

/* BEGIN LIFTED */
static void lifted_set_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("set_control");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8)); /* sub sp, 0x8 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13712_000012;   /* ja 0x0012 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13712_000012:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1273E(cpu);                           /* call 0xF02C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_13712_00002C;  /* jne 0x002C */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_13712_00002C:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D8)); /* mov dx, word ds:[0xA2D8] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D6)); /* mov bx, word ds:[0xA2D6] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0xE)); /* add bx, 0xE */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(0x35);              /* mov ax, 0x35 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov es, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov bx, word es:[bx] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    { uint16_t _o=(uint16_t)(cpu->bx + 0x42A8); uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[bx+0x42A8] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13712_00007A;   /* ja 0x007A */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13712_00007A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x300);             /* mov dx, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2EF2B(cpu);                           /* call 2EE1:011B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xA2D0, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2D0], dx */
    mem_write16(cpu, cpu->ds, 0xA2CE, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2CE], ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F498(cpu);                           /* call 2EE1:0688 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xA2CC, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2CC], dx */
    mem_write16(cpu, cpu->ds, 0xA2CA, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2CA], ax */
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CA)); /* push word ds:[0xA2CA] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
    goto L_fn_13712_00015E;                  /* jmp 0x015E */
L_fn_13712_0000C7:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6541))); /* mov al, byte ds:[bx+-0x6541] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00D7; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6541), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x6541], al */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6541))); /* mov al, byte ds:[bx+-0x6541] */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6541), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x6541], al */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6540))); /* mov al, byte ds:[bx+-0x6540] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0109; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6540), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x6540], al */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6540))); /* mov al, byte ds:[bx+-0x6540] */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6540), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x6540], al */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x653F))); /* mov al, byte ds:[bx+-0x653F] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x013B; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x653F), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x653F], al */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x653F))); /* mov al, byte ds:[bx+-0x653F] */
    { uint8_t _v = cpu->al; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->al = (uint8_t)(_r); } } /* shl al, 0x1 */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x653F), (uint8_t)(cpu->al)); /* mov byte ds:[bx+-0x653F], al */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_13712_00015E:;
    flags_cmp16(cpu, cpu->si, 0xF0);         /* cmp si, 0xF0 */
    if (cc_ge(cpu)) goto L_fn_13712_000167;  /* jge 0x0167 */
    RECOMP_TICK(cpu);
    goto L_fn_13712_0000C7;                  /* jmp 0x00C7 */
L_fn_13712_000167:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DF2)); /* mov al, byte ds:[0x3DF2] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_13712_000184;  /* jne 0x0184 */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_13712_000184:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13712_000191;   /* ja 0x0191 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13712_000191:;
    cpu->ax = (uint16_t)(0x300);             /* mov ax, 0x300 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CC)); /* push word ds:[0xA2CC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CA)); /* push word ds:[0xA2CA] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9ABF);            /* mov ax, 0x9ABF */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0xA2AA; uint16_t _s=cpu->ds; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2AA] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F5A7(cpu);                           /* call 2EE1:0797 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2D0)); /* push word ds:[0xA2D0] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA2CE)); /* push word ds:[0xA2CE] */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_2F28C(cpu);                           /* call 2EE1:047C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_13712_0001EB;   /* ja 0x01EB */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_13712_0001EB:;
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_027A6(cpu);                           /* call 0000:27A6 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_13712_000200;  /* jne 0x0200 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_027A6(cpu);                           /* call 0000:27A6 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF)); /* add ax, 0xFF */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_13712_000200:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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

static void fill(uint8_t *m, uint16_t id, uint16_t vlo, uint16_t vhi,
                 uint16_t index, uint16_t type, uint16_t limit, uint16_t ret_ip)
{
    memset(m, 0, MEM_SIZE);
    w16(m, DS_SEG, DG_STACK_LIM, limit);
    w16(m, DS_SEG, DG_DIALOG, DLG_OFF);
    w16(m, DS_SEG, (uint16_t)(DG_DIALOG + 2), DLG_SEG);
    for (uint16_t t = 0; t < 16; t++) {
        w16(m, DS_SEG, (uint16_t)(DG_CTRLS + t * 4), (uint16_t)(0x1000 + t));
        w16(m, DS_SEG, (uint16_t)(DG_CTRLS + t * 4 + 2), 0x4000);
    }
    /* Type 0x4000 shifts to slot 0; give that slot its own pointer too.
     * The low 16 of the scaled index selects the record. */
    uint16_t rec = (uint16_t)(DLG_OFF + (uint16_t)(index * 0x16) + 0x0E);
    if (index != 0xFFFF)
        w16(m, DLG_SEG, rec, type);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 0), ret_ip);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 2), RET_CS);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 4), id);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 6), vlo);
    w16(m, SS_SEG, (uint16_t)(SP_IN + 8), vhi);
}

static void reset_log(void)
{
    g_stack_n = 0;
    g_lookup_n = 0;
    g_lookup_id = 0;
    g_handler_n = 0;
    g_ret_n = 0;
    g_handler_seg = 0;
    g_handler_off = 0;
    g_ret_seg = 0;
    g_ret_off = 0;
    g_handler_flags = 0;
    memset(g_handler_args, 0, sizeof g_handler_args);
}

struct Log {
    int stack_n, lookup_n, handler_n, ret_n;
    uint16_t lookup_id, handler_flags, handler_args[5];
    unsigned handler_seg, handler_off, ret_seg, ret_off;
};

static struct Log snap(void)
{
    struct Log L;
    L.stack_n = g_stack_n;
    L.lookup_n = g_lookup_n;
    L.handler_n = g_handler_n;
    L.ret_n = g_ret_n;
    L.lookup_id = g_lookup_id;
    L.handler_flags = g_handler_flags;
    memcpy(L.handler_args, g_handler_args, sizeof L.handler_args);
    L.handler_seg = g_handler_seg;
    L.handler_off = g_handler_off;
    L.ret_seg = g_ret_seg;
    L.ret_off = g_ret_off;
    return L;
}

static void bad(const char *name, const char *why)
{
    g_fail++;
    if (g_fail <= 12)
        fprintf(stderr, "%s: %s\n", name, why);
}

static int same_regs(const CPU *a, const CPU *b)
{
    return a->ax == b->ax && a->bx == b->bx && a->cx == b->cx && a->dx == b->dx &&
           a->si == b->si && a->di == b->di && a->bp == b->bp && a->sp == b->sp &&
           a->cs == b->cs && a->ds == b->ds && a->es == b->es && a->ss == b->ss &&
           (a->flags & ~FLAG_AF) == (b->flags & ~FLAG_AF);
}

static void check(const char *name, uint16_t id, uint16_t vlo, uint16_t vhi,
                  uint16_t index, uint16_t type, uint16_t limit, uint16_t ret_ip)
{
    g_cases++;
    g_want_index = index;
    fill(m_lift, id, vlo, vhi, index, type, limit, ret_ip);
    memcpy(m_host, m_lift, MEM_SIZE);

    CPU lift, host;
    prime(&lift, m_lift);
    prime(&host, m_host);

    reset_log();
    lifted_set_control(&lift);
    struct Log ll = snap();

    reset_log();
    set_control(&host);
    struct Log lh = snap();

    int af = ((lift.flags ^ host.flags) & FLAG_AF) != 0;
    if (!same_regs(&lift, &host)) {
        bad(name, "registers differ");
        if (g_fail <= 4)
            fprintf(stderr, "  L ax %04x bx %04x cx %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x ds %04x es %04x fl %04x\n"
                            "  H ax %04x bx %04x cx %04x dx %04x si %04x di %04x bp %04x sp %04x cs %04x ds %04x es %04x fl %04x\n",
                    lift.ax, lift.bx, lift.cx, lift.dx, lift.si, lift.di, lift.bp, lift.sp, lift.cs, lift.ds, lift.es, lift.flags,
                    host.ax, host.bx, host.cx, host.dx, host.si, host.di, host.bp, host.sp, host.cs, host.ds, host.es, host.flags);
    }
    if (lift.sp != (uint16_t)(SP_IN + 4) || host.si != 0x1111 || host.di != 0x2222 ||
        host.bp != 0x3333 || host.ds != DS_SEG)
        bad(name, "SP or a preserved register");
    if (index == 0xFFFF) {
        if (host.ax != 0 || host.dx != 0)
            bad(name, "missing id should return AX:DX = 0");
    } else if (host.ax != 0x1234 || host.dx != 0x5678) {
        bad(name, "handler AX:DX was not returned");
    }
    if (ll.stack_n != lh.stack_n || ll.lookup_n != lh.lookup_n || ll.lookup_id != lh.lookup_id)
        bad(name, "stack check or id lookup");
    if (ll.handler_n && ((ll.handler_flags ^ lh.handler_flags) & FLAG_AF))
        af = 1;
    if (ll.handler_n != lh.handler_n || ll.handler_seg != lh.handler_seg ||
        ll.handler_off != lh.handler_off ||
        (ll.handler_flags & ~FLAG_AF) != (lh.handler_flags & ~FLAG_AF) ||
        memcmp(ll.handler_args, lh.handler_args, sizeof ll.handler_args) != 0) {
        bad(name, "handler call");
        if (g_fail <= 4)
            fprintf(stderr, "  L n %d %04x:%04x fl %04x args %04x %04x %04x %04x %04x\n"
                            "  H n %d %04x:%04x fl %04x args %04x %04x %04x %04x %04x\n",
                    ll.handler_n, ll.handler_seg, ll.handler_off, ll.handler_flags,
                    ll.handler_args[0], ll.handler_args[1], ll.handler_args[2], ll.handler_args[3], ll.handler_args[4],
                    lh.handler_n, lh.handler_seg, lh.handler_off, lh.handler_flags,
                    lh.handler_args[0], lh.handler_args[1], lh.handler_args[2], lh.handler_args[3], lh.handler_args[4]);
    }
    int want_ret = ret_ip != 0 && ret_ip != 0xFFFF;
    if (ll.ret_n != (want_ret ? 1 : 0) || lh.ret_n != ll.ret_n)
        bad(name, "return dispatch");
    if (want_ret && (lh.ret_seg != RET_CS || lh.ret_off != ret_ip))
        bad(name, "return target");
    if (memcmp(m_lift + seg_off(DLG_SEG, 0), m_host + seg_off(DLG_SEG, 0), 65536) != 0)
        bad(name, "dialog memory");
    if (memcmp(m_lift + seg_off(DS_SEG, 0), m_host + seg_off(DS_SEG, 0), 65536) != 0)
        bad(name, "DGROUP memory");
    if (memcmp(m_lift + seg_off(SS_SEG, (uint16_t)(SP_IN - 0x40)),
               m_host + seg_off(SS_SEG, (uint16_t)(SP_IN - 0x40)), 0x60) != 0)
        bad(name, "stack window");
    if (af)
        g_af++;
}

int main(void)
{
    m_lift = calloc(1, MEM_SIZE);
    m_host = calloc(1, MEM_SIZE);
    if (!m_lift || !m_host) {
        fprintf(stderr, "out of memory\n");
        return 1;
    }

    check("missing", 0x68, 0, 0, 0xFFFF, 0, 0xFFFF, 0xFFFF);
    check("missing and stack check", 0x68, 1, 0, 0xFFFF, 0, 0, 0xFFFF);
    check("checkbox off", 0x68, 0, 0, 0, 2, 0xFFFF, 0xFFFF);
    check("checkbox on", 0x69, 1, 0, 1, 2, 0xFFFF, 0xFFFF);
    check("wide value", 0x6A, 0xABCD, 0x1234, 3, 0, 0xFFFF, 0xFFFF);
    check("shift carry", 0x67, 0, 1, 2, 0x4000, 0xFFFF, 0xFFFF);
    check("high index", 0x67, 5, 0, 0x8000, 1, 0xFFFF, 0xFFFF);
    check("dispatch", 0x68, 0, 0, 0, 2, 0xFFFF, 0x1234);
    check("return ip 0", 0x68, 0, 0, 1, 2, 0xFFFF, 0);
    check("stack check hit", 0x68, 9, 0, 4, 5, 0, 0xFFFF);

    uint32_t rng = 0x13712u;
    for (int i = 0; i < 80; i++) {
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        uint16_t id = (uint16_t)(0x60 + (rng & 0xF));
        uint16_t vlo = (uint16_t)(rng >> 8);
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        uint16_t vhi = (uint16_t)rng;
        uint16_t index = (uint16_t)(rng % 20);
        if (rng & 0x100)
            index = 0xFFFF;
        uint16_t type = (uint16_t)((rng >> 4) & 0xF);
        uint16_t limit = (rng & 0x200) ? 0 : 0xFFFF;
        check("random", id, vlo, vhi, index, type, limit, 0xFFFF);
    }

    free(m_lift);
    free(m_host);
    if (g_unexpected) {
        fprintf(stderr, "dead tail ran (%ld calls)\n", g_unexpected);
        return 1;
    }
    if (g_af == 0) {
        fprintf(stderr, "the auxiliary-carry deviation never happened\n");
        return 1;
    }
    if (g_fail) {
        fprintf(stderr, "set_control fidelity: %ld cases, %ld failures\n", g_cases, g_fail);
        return 1;
    }
    printf("set_control fidelity: %ld cases, af-dev %ld, failures 0\n", g_cases, g_af);
    return 0;
}
