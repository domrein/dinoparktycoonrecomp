/*
 * Fidelity test for fn_248B2 (animate_dinomart_scene).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void animate_dinomart_scene(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_08B64, 0x08B64)
FID_FAR_STUB(fn_08C17, 0x08C17)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_0C33E, 0x0C33E)
FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_10224, 0x10224)
FID_FAR_STUB(fn_1A4A6, 0x1A4A6)
FID_FAR_STUB(fn_1D11F, 0x1D11F)
FID_NEAR_STUB(fn_234B8, 0x234B8)
static int g_24646_sets_busy = 0;
void fn_24646(CPU *cpu)
{
    if (g_24646_sets_busy)
        mem_write16(cpu, cpu->ds, 0x685E, 1); /* open_item_screen sets STORE_BUSY = 1 */
    fid_stub(cpu, 0x24646, 1); /* push cs + near call -> far return (retf) */
}
FID_NEAR_STUB(fn_24781, 0x24781)
FID_NEAR_STUB(fn_247FA, 0x247FA)
FID_NEAR_STUB(fn_24896, 0x24896)
FID_NEAR_STUB(fn_24D83, 0x24D83)

static void fn_248B2_lifted(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_248B2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_248B2_000010;   /* ja 0x0010 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_248B2_000010:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_248B2_000025;   /* je 0x0025 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
    /* nop */                                /* nop */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24D83(cpu);                           /* call 0x04D1 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_248B2_000025:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x68A7)); /* cmp ax, word ds:[0x68A7] */
    if (cc_e(cpu)) goto L_fn_248B2_000067;   /* je 0x0067 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_248B2_00004B;  /* jne 0x004B */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A4A6(cpu);                           /* call 1984:0C66 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_248B2_00005A;                  /* jmp 0x005A */
L_fn_248B2_00004B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A4A6(cpu);                           /* call 1984:0C66 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_248B2_00005A:;
    mem_write8(cpu, cpu->ds, 0xB047, (uint8_t)(0x0)); /* mov byte ds:[0xB047], 0x0 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x68A7, (uint16_t)(cpu->ax)); /* mov word ds:[0x68A7], ax */
L_fn_248B2_000067:;
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24896(cpu);                           /* call 0xFFE4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0xFFFF); /* cmp word ds:[0x68A5], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_248B2_0000D2;   /* je 0x00D2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_248B2_000092;  /* jne 0x0092 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* push word ds:[bx+0x4552] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* push word ds:[bx+0x4550] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_234B8(cpu);                           /* call 0xEC06 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_248B2_000092:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1C)); /* push word ds:[0xBB1C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x19)); /* add ax, 0x19 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xB)); /* add ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2D)); /* add ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_248B2_0000D2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xFFFF); /* cmp word ds:[0xBB1A], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_248B2_0000DC;  /* jne 0x00DC */
    goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
L_fn_248B2_0000DC:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB18)); /* mov ax, word ds:[0xBB18] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB14)); /* cmp ax, word ds:[0xBB14] */
    if (cc_l(cpu)) goto L_fn_248B2_0000E8;   /* jl 0x00E8 */
    goto L_fn_248B2_000249;                  /* jmp 0x0249 */
L_fn_248B2_0000E8:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x11); /* cmp word ds:[0xBB12], 0x11 */
    if (cc_ge(cpu)) goto L_fn_248B2_0000F2;  /* jge 0x00F2 */
    goto L_fn_248B2_000183;                  /* jmp 0x0183 */
L_fn_248B2_0000F2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x17); /* cmp word ds:[0xBB12], 0x17 */
    if (cc_le(cpu)) goto L_fn_248B2_0000FC;  /* jle 0x00FC */
    goto L_fn_248B2_000183;                  /* jmp 0x0183 */
L_fn_248B2_0000FC:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x11); /* cmp word ds:[0xBB12], 0x11 */
    if (cc_ne(cpu)) goto L_fn_248B2_000113;  /* jne 0x0113 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_248B2_000113:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB10), 0x12C); /* cmp word ds:[0xBB10], 0x12C */
    if (cc_ge(cpu)) goto L_fn_248B2_000120;  /* jge 0x0120 */
    mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB10), 0x3))); /* add word ds:[0xBB10], 0x3 */
L_fn_248B2_000120:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB10)); /* mov ax, word ds:[0xBB10] */
    cpu->bx = (uint16_t)(0x8);               /* mov bx, 0x8 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x0127; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), cpu->ax))); /* add word ds:[0xBB18], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18)); /* cmp ax, word ds:[0xBB18] */
    if (cc_ge(cpu)) goto L_fn_248B2_00014D;  /* jge 0x014D */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24646(cpu);                           /* call 0xFD94 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_248B2_00014D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB12), 0x17); /* cmp word ds:[0xBB12], 0x17 */
    if (cc_ne(cpu)) goto L_fn_248B2_000177;  /* jne 0x0177 */
    cpu->di = (uint16_t)(0x16);              /* mov di, 0x16 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_248B2_000161;   /* je 0x0161 */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
L_fn_248B2_000161:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08B64(cpu);                           /* call 0862:0544 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
L_fn_248B2_000177:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB12)); /* mov ax, word ds:[0xBB12] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
L_fn_248B2_000183:;
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB12)); /* mov di, word ds:[0xBB12] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB14)); /* mov ax, word ds:[0xBB14] */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18))); /* sub ax, word ds:[0xBB18] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { uint16_t _r = cpu->ax ^ cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, dx */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_ge(cpu)) goto L_fn_248B2_0001CD;  /* jge 0x01CD */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01A0; recomp_div0("idiv16"); } } /* idiv bx */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_248B2_0001AC;  /* jge 0x01AC */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_248B2_0001AF;                  /* jmp 0x01AF */
L_fn_248B2_0001AC:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_248B2_0001AF:;
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    flags_cmp16(cpu, cpu->dx, cpu->ax);      /* cmp dx, ax */
    if (cc_le(cpu)) goto L_fn_248B2_0001BE;  /* jle 0x01BE */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_234B; cpu->ip = 0x01BA; recomp_div0("idiv16"); } } /* idiv bx */
    goto L_fn_248B2_0001CA;                  /* jmp 0x01CA */
L_fn_248B2_0001BE:;
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ge(cpu)) goto L_fn_248B2_0001C7;  /* jge 0x01C7 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    goto L_fn_248B2_0001CA;                  /* jmp 0x01CA */
L_fn_248B2_0001C7:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
L_fn_248B2_0001CA:;
    mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB10], ax */
L_fn_248B2_0001CD:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB10)); /* mov ax, word ds:[0xBB10] */
    mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), cpu->ax))); /* add word ds:[0xBB18], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, SCREEN_W)); /* add ax, 0x140 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB18)); /* cmp ax, word ds:[0xBB18] */
    if (cc_ge(cpu)) goto L_fn_248B2_000219;  /* jge 0x0219 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_ne(cpu)) goto L_fn_248B2_000205;  /* jne 0x0205 */
    mem_write16(cpu, cpu->ds, 0x68A5, (uint16_t)(0xFFFF)); /* mov word ds:[0x68A5], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_248B2_000219;                  /* jmp 0x0219 */
L_fn_248B2_000205:;
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24646(cpu);                           /* call 0xFD94 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
L_fn_248B2_000219:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_248B2_000223;   /* je 0x0223 */
    goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
L_fn_248B2_000223:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB16)); /* push word ds:[0xBB16] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB18)); /* push word ds:[0xBB18] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB12)); /* push word ds:[0xBB12] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(cpu->di)); /* mov word ds:[0xBB12], di */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_248B2_000249:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB16)); /* push word ds:[0xBB16] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB18)); /* push word ds:[0xBB18] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB12)); /* push word ds:[0xBB12] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x0); /* cmp word ds:[0xBB1A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_248B2_000271;  /* jne 0x0271 */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    goto L_fn_248B2_000288;                  /* jmp 0x0288 */
L_fn_248B2_000271:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x4); /* cmp word ds:[0xBB1A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_248B2_000288;  /* jne 0x0288 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_248B2_000288:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x68A5), 0x13); /* cmp word ds:[0x68A5], 0x13 */
    if (cc_ne(cpu)) goto L_fn_248B2_000292;  /* jne 0x0292 */
    goto L_fn_248B2_00031E;                  /* jmp 0x031E */
L_fn_248B2_000292:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x63); /* cmp word ds:[0xBB1A], 0x63 */
    if (cc_e(cpu)) goto L_fn_248B2_0002BA;   /* je 0x02BA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_248B2_0002BA:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xA); /* cmp word ds:[0xBB1A], 0xA */
    if (cc_ne(cpu)) goto L_fn_248B2_0002D1;  /* jne 0x02D1 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9E)); /* push word ds:[0xBA9E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9C)); /* push word ds:[0xBA9C] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_248B2_0002D1:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
    if (cc_ge(cpu)) goto L_fn_248B2_0002E0;  /* jge 0x02E0 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_248B2_0002E0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
    if (cc_e(cpu)) goto L_fn_248B2_0002EA;   /* je 0x02EA */
    goto L_fn_248B2_0004CD;                  /* jmp 0x04CD */
L_fn_248B2_0002EA:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x68A5)); /* push word ds:[0x68A5] */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_247FA(cpu);                           /* call 0xFF48 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x11)); /* mov word ds:[0xBB12], 0x11 */
    mem_write16(cpu, cpu->ds, 0xBB16, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB16), 0xB))); /* sub word ds:[0xBB16], 0xB */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB18, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB18), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB18] */
    mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0x10)); /* mov word ds:[0xBB10], 0x10 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(0x2B2)); /* mov word ds:[0xBB14], 0x2B2 */
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x0)); /* mov word ds:[0xBB1A], 0x0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_248B2_00031E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xB); /* cmp word ds:[0xBB1A], 0xB */
    if (cc_ge(cpu)) goto L_fn_248B2_000349;  /* jge 0x0349 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_000349:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x12); /* cmp word ds:[0xBB1A], 0x12 */
    if (cc_ge(cpu)) goto L_fn_248B2_000393;  /* jge 0x0393 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3D)); /* add ax, 0x3D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0xE); /* cmp word ds:[0xBB1A], 0xE */
    if (cc_e(cpu)) goto L_fn_248B2_00037D;   /* je 0x037D */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_00037D:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA2)); /* push word ds:[0xBAA2] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA0)); /* push word ds:[0xBAA0] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_000393:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x12); /* cmp word ds:[0xBB1A], 0x12 */
    if (cc_ne(cpu)) goto L_fn_248B2_000405;  /* jne 0x0405 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x4E);              /* mov ax, 0x4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x7A0))); /* mov al, byte es:[bx+0x7A0] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x79E))); /* push word es:[bx+0x79E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1C)); /* mov ax, word ds:[0xBB1C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1E)); /* mov ax, word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_000405:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
    if (cc_ge(cpu)) goto L_fn_248B2_00042C;  /* jge 0x042C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB1A)); /* mov ax, word ds:[0xBB1A] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2E)); /* add ax, 0x2E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_00042C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x19); /* cmp word ds:[0xBB1A], 0x19 */
    if (cc_e(cpu)) goto L_fn_248B2_000436;   /* je 0x0436 */
    goto L_fn_248B2_0004C2;                  /* jmp 0x04C2 */
L_fn_248B2_000436:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7B);              /* mov ax, 0x7B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x47);              /* mov ax, 0x47 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_10224(cpu);                           /* call 0F0B:1174 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6F1))); /* mov al, byte es:[bx+0x6F1] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF))); /* push word es:[bx+0x6EF] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1C)); /* push word ds:[0xBB1C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBB1E)); /* push word ds:[0xBB1E] */
    push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C33E(cpu);                           /* call 0B29:10AE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    push16(cpu, SEG_234B);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_24781(cpu);                           /* call 0xFECF */
    mem_write16(cpu, cpu->ds, 0xBB12, (uint16_t)(0x0)); /* mov word ds:[0xBB12], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBB14, (uint16_t)(0x2B2)); /* mov word ds:[0xBB14], 0x2B2 */
    mem_write16(cpu, cpu->ds, 0xBB10, (uint16_t)(0xA)); /* mov word ds:[0xBB10], 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x68A5)); /* mov ax, word ds:[0x68A5] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov ax, word ds:[bx+0x4552] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov dx, word ds:[bx+0x4550] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0x63)); /* mov word ds:[0xBB1A], 0x63 */
L_fn_248B2_0004C2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 0x63); /* cmp word ds:[0xBB1A], 0x63 */
    if (cc_e(cpu)) goto L_fn_248B2_0004CD;   /* je 0x04CD */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB1A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB1A] */
L_fn_248B2_0004CD:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t steps[] = { 0xFFFF, 0, 1, 4, 0xA, 0xB, 0xD, 0xE, 0xF, 0x11, 0x12, 0x13, 0x18, 0x19, 0x1A, 0x63 };
    static const uint16_t frames[] = { 0, 0x10, 0x11, 0x12, 0x16, 0x17, 0x18, 0xFFFF };
    static const uint16_t species[] = { 0xFFFF, 0, 1, 0x12, 0x13, 0x14 };
    fid_init(0x248B20001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 4 != 3) {
            fid_poke16(c.ds, 0x685E, (i % 11 == 10) ? 1 : (i % 23 == 22) ? fid_rand16() : 0);
            uint8_t buttons = (uint8_t)(i % 3);
            fid_poke8(c.ds, 0x3DFE, buttons);
            fid_poke16(c.ds, 0x68A7, (i % 5 == 4) ? buttons : (uint16_t)((i / 3) % 3));
            fid_poke16(c.ds, 0x68A5, (i % 13 == 12) ? fid_rand16() : species[(i / 2) % 6]);
            fid_poke16(c.ds, 0xBB1A, (i % 17 == 16) ? fid_rand16() : steps[(i / 3) % 16]);
            fid_poke16(c.ds, 0xBB12, (i % 19 == 18) ? fid_rand16() : frames[(i / 5) % 8]);
            uint16_t scroll = (i % 2) ? 0 : 0x140;
            fid_poke16(c.ds, 0x3DEE, scroll);
            fid_poke16(c.ds, 0xBB14, (uint16_t)(0x2B2 + (i % 7) * 3));
            /* position before, at, or past the target and the right edge */
            switch ((i / 7) % 5) {
            case 0: fid_poke16(c.ds, 0xBB18, (uint16_t)(0x2B2 - 1 - (i % 60))); break;
            case 1: fid_poke16(c.ds, 0xBB18, (uint16_t)(0x2B2 - 50)); break;
            case 2: fid_poke16(c.ds, 0xBB18, (uint16_t)(0x2B2 + (i % 20))); break;
            case 3: fid_poke16(c.ds, 0xBB18, (uint16_t)(scroll + 0x140 + (i % 3) - 1)); break;
            default: fid_poke16(c.ds, 0xBB18, fid_rand16()); break;
            }
            static const uint16_t speeds[] = { 0, 1, 0xA, 0x10, 0x12B, 0x12C, 0x130, 0xFFF0 };
            fid_poke16(c.ds, 0xBB10, speeds[(i / 11) % 8]);
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x234B, ret_ip);
        fid_run(fn_248B2_lifted, animate_dinomart_scene, &c);
    }
    /* Regression: when open_item_screen (fn_24646) sets STORE_BUSY (ds:[0x685E])
     * to 1 mid-call as the sprite moves past the right edge, animate_dinomart_scene
     * must jump to the single final epilogue rather than running a duplicate epilogue
     * and falling through to pop 10 extra bytes off the caller's stack frame. */
    g_24646_sets_busy = 1;
    for (int f = 0; f < 2; f++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, 0xFFFF);
        fid_poke16(c.ds, 0x685E, 0);        /* STORE_BUSY = 0 on entry */
        fid_poke8(c.ds, 0x3DFE, 0);         /* MOUSE_BUTTONS */
        fid_poke16(c.ds, 0x68A7, 0);        /* PREV_BUTTONS */
        fid_poke16(c.ds, 0x68A5, 2);        /* SELECTED_SPECIES = Coelophysis (not 0x13) */
        fid_poke16(c.ds, 0xBB1A, 0);        /* ANIM_STEP != 0xFFFF */
        fid_poke16(c.ds, 0xBB12, f == 0 ? 0x15 : 0x11); /* SPRITE_FRAME: both moving branches */
        fid_poke16(c.ds, 0x3DEE, 0);        /* DG_SCROLL = 0 */
        fid_poke16(c.ds, 0xBB14, 0x2B2);    /* TARGET_POS = 0x2B2 */
        fid_poke16(c.ds, 0xBB18, 0x140);    /* SPRITE_POS = right edge, step pushes it past */
        fid_poke16(c.ds, 0xBB10, 0x10);     /* MOVE_SPEED */
        fid_far_frame(&c, NULL, 0, 0x234B, 0xFFFF);
        fid_run(fn_248B2_lifted, animate_dinomart_scene, &c);
    }
    g_24646_sets_busy = 0;
    fid_done("fn_248B2");
    return 0;
}
