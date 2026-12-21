/*
 * Fidelity test for fn_28063 (animate_auction_scene).
 * The stack is pinned at 8000:F000 so it cannot overlap DGROUP. Callees are
 * recording stubs (test/callee_stub.h). Full CPU (including flags), full
 * memory image and event log are compared against a verbatim lifted copy
 * over 4000 randomized and edge cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/harness.h"
#include "test/callee_stub.h"

void animate_auction_scene(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_0163F, 0x0163F)
FID_FAR_STUB(fn_01736, 0x01736)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_08AB8, 0x08AB8)
FID_FAR_STUB(fn_08C17, 0x08C17)
FID_FAR_STUB(fn_09054, 0x09054)
FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_0C392, 0x0C392)
FID_FAR_STUB(fn_1D11F, 0x1D11F)
FID_FAR_STUB(fn_1E440, 0x1E440)
FID_FAR_STUB(fn_24D83, 0x24D83)
FID_FAR_STUB(fn_24DF9, 0x24DF9)
FID_NEAR_STUB(fn_27C84, 0x27C84)
FID_NEAR_STUB(fn_27D79, 0x27D79)
FID_NEAR_STUB(fn_27E7E, 0x27E7E)
FID_NEAR_STUB(fn_27ECA, 0x27ECA)
FID_NEAR_STUB(fn_28025, 0x28025)
FID_NEAR_STUB(fn_2873B, 0x2873B)

static void fn_28063_lifted(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_28063");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6C)); /* sub sp, 0x6C */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_28063_000013;   /* ja 0x0013 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_28063_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x685E), 0x0); /* cmp word ds:[0x685E], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00002A;   /* je 0x002A */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1D11F(cpu);                           /* call 1D0A:007F */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24D83(cpu);                           /* call 234B:18D3 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_28063_00002A:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_0000A4;   /* je 0x00A4 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_28063_00009F;                  /* jmp 0x009F */
L_fn_28063_000035:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6C2E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E))); /* mov ax, word ds:[bx+0x6C2E] */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_28063_00005D;  /* jne 0x005D */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0050; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x5)); /* add dx, 0x5 */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C2E), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C2E], dx */
L_fn_28063_00005D:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_le(cpu)) goto L_fn_28063_000067;  /* jle 0x0067 */
    cpu->si = (uint16_t)(0x6C);              /* mov si, 0x6C */
    goto L_fn_28063_000078;                  /* jmp 0x0078 */
L_fn_28063_000067:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_e(cpu)) goto L_fn_28063_000070;   /* je 0x0070 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu)) goto L_fn_28063_000075;  /* jne 0x0075 */
L_fn_28063_000070:;
    cpu->si = (uint16_t)(0x6B);              /* mov si, 0x6B */
    goto L_fn_28063_000078;                  /* jmp 0x0078 */
L_fn_28063_000075:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_28063_000078:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_00009E;   /* je 0x009E */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C24))); /* push word ds:[bx+0x6C24] */
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C22))); /* push word ds:[bx+0x6C22] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00009E:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_28063_00009F:;
    flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_28063_000035;   /* jl 0x0035 */
L_fn_28063_0000A4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xFFFF); /* cmp word ds:[0xBF28], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_000103;   /* je 0x0103 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x57);              /* mov ax, 0x57 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF28)); /* mov ax, word ds:[0xBF28] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x46)); /* add ax, 0x46 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF28] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0xF); /* cmp word ds:[0xBF28], 0xF */
    if (cc_ne(cpu)) goto L_fn_28063_0000E3;  /* jne 0x00E3 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0000E3:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF28), 0x23); /* cmp word ds:[0xBF28], 0x23 */
    if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF28], 0xFFFF */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1F4);             /* mov bx, 0x1F4 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x00F9; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF26], dx */
    goto L_fn_28063_00011B;                  /* jmp 0x011B */
    goto L_fn_28063_00011B;                  /* jmp 0x011B */
L_fn_28063_000103:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DFE), 0x0); /* cmp byte ds:[0x3DFE], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00011B;   /* je 0x011B */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF26, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF26] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF26), 0x0); /* cmp word ds:[0xBF26], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_00011B;  /* jne 0x011B */
    mem_write16(cpu, cpu->ds, 0xBF28, (uint16_t)(0x0)); /* mov word ds:[0xBF28], 0x0 */
L_fn_28063_00011B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x1); /* cmp word ds:[0x6BFA], 0x1 */
    if (cc_e(cpu)) goto L_fn_28063_00013C;   /* je 0x013C */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2D);              /* mov ax, 0x2D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3E);              /* mov ax, 0x3E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00013C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x3); /* cmp word ds:[0x6BFA], 0x3 */
    if (cc_e(cpu)) goto L_fn_28063_00015D;   /* je 0x015D */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x80);              /* mov ax, 0x80 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x7A);              /* mov ax, 0x7A */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3F);              /* mov ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_28063_00015D:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1C)); /* push word ds:[0x6C1C] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6C1A)); /* push word ds:[0x6C1A] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2E)); /* mov ax, word ds:[0xBF2E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x40)); /* add ax, 0x40 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF2C)); /* mov ax, word ds:[0xBF2C] */
    mem_write16(cpu, cpu->ds, 0xBF2E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), cpu->ax))); /* add word ds:[0xBF2E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x3); /* cmp word ds:[0xBF2E], 0x3 */
    if (cc_ne(cpu)) goto L_fn_28063_000190;  /* jne 0x0190 */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF2C], 0xFFFF */
    goto L_fn_28063_00019D;                  /* jmp 0x019D */
L_fn_28063_000190:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF2E), 0x1); /* cmp word ds:[0xBF2E], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_00019D;  /* jne 0x019D */
    mem_write16(cpu, cpu->ds, 0xBF2C, (uint16_t)(0x1)); /* mov word ds:[0xBF2C], 0x1 */
L_fn_28063_00019D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_28063_0001A7;  /* jne 0x01A7 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_0001A7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0x7); /* cmp word ds:[0x6BFA], 0x7 */
    if (cc_e(cpu)) goto L_fn_28063_000222;   /* je 0x0222 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C34))); /* mov si, word ds:[bx+0x6C34] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_0001C6;  /* jne 0x01C6 */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x4)); /* add si, 0x4 */
    goto L_fn_28063_0001CA;                  /* jmp 0x01CA */
L_fn_28063_0001C6:;
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xBF32))); /* add si, word ds:[0xBF32] */
L_fn_28063_0001CA:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), cpu->ax))); /* add word ds:[0xBF32], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_l(cpu)) goto L_fn_28063_000206;   /* jl 0x0206 */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0xFFFF)); /* mov word ds:[0xBF30], 0xFFFF */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000206:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x0); /* cmp word ds:[0xBF32], 0x0 */
    if (cc_le(cpu)) goto L_fn_28063_000210;  /* jle 0x0210 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000210:;
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_000222:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* push word ds:[bx+0x6C04] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C02))); /* push word ds:[bx+0x6C02] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x69);              /* mov ax, 0x69 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF30)); /* mov ax, word ds:[0xBF30] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), cpu->ax))); /* add word ds:[bx+0x6C04], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04))); /* cmp dx, word ds:[bx+0x6C04] */
    if (cc_le(cpu)) goto L_fn_28063_00029F;  /* jle 0x029F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA43))); /* mov al, byte es:[bx+0xA43] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0xC8);              /* mov dx, 0xC8 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x6C04], dx */
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0002C1;                  /* jmp 0x02C1 */
L_fn_28063_00029F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04)), 0xC8); /* cmp word ds:[bx+0x6C04], 0xC8 */
    if (cc_l(cpu)) goto L_fn_28063_0002C1;   /* jl 0x02C1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov bx, word ds:[0x6BFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6C04), (uint16_t)(0xC8)); /* mov word ds:[bx+0x6C04], 0xC8 */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
L_fn_28063_0002C1:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBEF4)); /* mov ax, word ds:[0xBEF4] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_28063_0002DB;   /* je 0x02DB */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_0002D0;  /* jne 0x02D0 */
    goto L_fn_28063_00041C;                  /* jmp 0x041C */
L_fn_28063_0002D0:;
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_28063_0002D8;  /* jne 0x02D8 */
    goto L_fn_28063_0005C9;                  /* jmp 0x05C9 */
L_fn_28063_0002D8:;
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0002DB:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_09054(cpu);                           /* call 0862:0A34 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_000308;  /* jne 0x0308 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x02ED; recomp_div0("idiv16"); } } /* idiv bx */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4566))); /* push word ds:[bx+-0x4566] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4568))); /* push word ds:[bx+-0x4568] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_000308:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFE)); /* mov al, byte ds:[0x3DFE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_28063_000323;  /* jne 0x0323 */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x2);               /* mov bx, 0x2 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x031A; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x12)); /* add dx, 0x12 */
    cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
    goto L_fn_28063_000332;                  /* jmp 0x0332 */
L_fn_28063_000323:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov bx, word ds:[0x6BFC] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6CBC))); /* mov al, byte ds:[bx+0x6CBC] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x12)); /* add ax, 0x12 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
L_fn_28063_000332:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27D79(cpu);                           /* call 0xFD16 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x14); /* cmp word ds:[0x6BFC], 0x14 */
    if (cc_ne(cpu)) goto L_fn_28063_000383;  /* jne 0x0383 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
L_fn_28063_000383:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x0); /* cmp word ds:[0xBEF6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003AD;  /* jne 0x03AD */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08C17(cpu);                           /* call 0862:05F7 */
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x1)); /* mov word ds:[0xBEF4], 0x1 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x0)); /* mov word ds:[0xBEF8], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(0x0)); /* mov word ds:[0xBEFA], 0x0 */
    goto L_fn_28063_000408;                  /* jmp 0x0408 */
L_fn_28063_0003AD:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF6), 0x5); /* cmp word ds:[0xBEF6], 0x5 */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003C4;  /* jne 0x03C4 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x0)); /* mov word ds:[0x3C5C], 0x0 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0003C4:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27E7E(cpu);                           /* call 0xFE1B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBE64), 0x0); /* cmp word ds:[0xBE64], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0003E2;  /* jne 0x03E2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6A)); /* mov ax, word ds:[0xBE6A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE68)); /* mov dx, word ds:[0xBE68] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E)); /* cmp ax, word ds:[0xBE6E] */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C)); /* cmp dx, word ds:[0xBE6C] */
    if (cc_ne(cpu)) goto L_fn_28063_000408;  /* jne 0x0408 */
L_fn_28063_0003E2:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x6);               /* mov bx, 0x6 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03EB; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFA)); /* mov ax, word ds:[0x6BFA] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6C42)); /* cmp ax, word ds:[0x6C42] */
    if (cc_ne(cpu)) goto L_fn_28063_000402;  /* jne 0x0402 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x03FC; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFA], dx */
L_fn_28063_000402:;
    mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
L_fn_28063_000408:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_e(cpu)) goto L_fn_28063_000412;   /* je 0x0412 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_000412:;
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00041C:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x3B);              /* mov ax, 0x3B */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFC)); /* mov ax, word ds:[0x6BFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1B)); /* add ax, 0x1B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x26);              /* mov ax, 0x26 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x45);              /* mov ax, 0x45 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x33);              /* mov ax, 0x33 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27D79(cpu);                           /* call 0xFD16 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF32), 0x4); /* cmp word ds:[0xBF32], 0x4 */
    if (cc_ne(cpu)) goto L_fn_28063_000470;  /* jne 0x0470 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27ECA(cpu);                           /* call 0xFE67 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_000470:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
    if (cc_e(cpu)) goto L_fn_28063_00047A;   /* je 0x047A */
    goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
L_fn_28063_00047A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFA), 0xFFFF); /* cmp word ds:[0x6BFA], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_28063_000484;   /* je 0x0484 */
    goto L_fn_28063_0005BF;                  /* jmp 0x05BF */
L_fn_28063_000484:;
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEFA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBEFA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x3); /* cmp word ds:[0xBEFA], 0x3 */
    if (cc_ge(cpu)) goto L_fn_28063_000498;  /* jge 0x0498 */
    goto L_fn_28063_00056F;                  /* jmp 0x056F */
L_fn_28063_000498:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_28063_0004E8;  /* jne 0x04E8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* sub dx, word ds:[0xBE6C] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* sbb ax, word ds:[0xBE6E] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585C)); /* mov ax, word ds:[0x585C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x585A)); /* mov dx, word ds:[0x585A] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBE6C))); /* add dx, word ds:[0xBE6C] */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE6E), 16)); /* adc ax, word ds:[0xBE6E] */
    mem_write16(cpu, cpu->ds, 0x585C, (uint16_t)(cpu->ax)); /* mov word ds:[0x585C], ax */
    mem_write16(cpu, cpu->ds, 0x585A, (uint16_t)(cpu->dx)); /* mov word ds:[0x585A], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0004E8:;
    mem_write16(cpu, cpu->ds, 0xBEF4, (uint16_t)(0x2)); /* mov word ds:[0xBEF4], 0x2 */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_28025(cpu);                           /* call 0xFFC2 */
    mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(0x14)); /* mov word ds:[0xBEF8], 0x14 */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(0x0)); /* mov word ds:[0x6BFC], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov bx, word ds:[0x6BFE] */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0)), 0x0); /* cmp byte ds:[bx+-0x40F0], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_00050C;  /* jne 0x050C */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00050C:;
    /* Auction seller cash settlement: pays out 90% of final bid (amount * 90 / 100,
     * 10% auction fee) into the 32-bit cash long at ds:0xBAD4 (low) / ds:0xBAD6 (high),
     * mirrored to ds:0x5C3A/0x5C3C and the quarter ledger slot. */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x40F0), (uint8_t)(0x0)); /* mov byte ds:[bx+-0x40F0], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6E)); /* mov cx, word ds:[0xBE6E] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE6C)); /* mov bx, word ds:[0xBE6C] */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01736(cpu);                           /* call 0000:1736 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* add word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* adc word ds:[0xBAD6], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD6)); /* mov ax, word ds:[0xBAD6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBAD4)); /* mov dx, word ds:[0xBAD4] */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(cpu->ax)); /* mov word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(cpu->dx)); /* mov word ds:[0x5C3A], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov dx, word ss:[bp+-0x8] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B15)), cpu->dx))); /* add word ds:[bx+-0x3B15], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3B13)), cpu->ax, 16))); /* adc word ds:[bx+-0x3B13], ax */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_00056F:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x5);               /* mov bx, 0x5 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_27B0; cpu->ip = 0x0578; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(cpu->dx)); /* mov word ds:[0x6BFC], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEFA), 0x1); /* cmp word ds:[0xBEFA], 0x1 */
    if (cc_ne(cpu)) goto L_fn_28063_00058C;  /* jne 0x058C */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6EFE);            /* mov ax, 0x6EFE */
    goto L_fn_28063_000591;                  /* jmp 0x0591 */
L_fn_28063_00058C:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6F06);            /* mov ax, 0x6F06 */
L_fn_28063_000591:;
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6E)); /* push word ds:[0xBE6E] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBE6C)); /* push word ds:[0xBE6C] */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x6EF6);            /* mov ax, 0x6EF6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x10)); /* add sp, 0x10 */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6C)); /* lea ax, word ss:[bp+-0x6C] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_27C84(cpu);                           /* call 0xFC21 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0005BF:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0005C9:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x0); /* cmp word ds:[0x6BFC], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0005E0;  /* jne 0x05E0 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAAA)); /* push word ds:[0xBAAA] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA8)); /* push word ds:[0xBAA8] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0005E0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x5); /* cmp word ds:[0x6BFC], 0x5 */
    if (cc_ne(cpu)) goto L_fn_28063_0005F7;  /* jne 0x05F7 */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA6)); /* push word ds:[0xBAA6] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBAA4)); /* push word ds:[0xBAA4] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_08AB8(cpu);                           /* call 0862:0498 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_28063_0005F7:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x7); /* cmp word ds:[0x6BFC], 0x7 */
    if (cc_ge(cpu)) goto L_fn_28063_00060A;  /* jge 0x060A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xF0)); /* mov word ss:[bp+-0x2], 0xF0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x35)); /* mov word ss:[bp+-0x4], 0x35 */
    goto L_fn_28063_000614;                  /* jmp 0x0614 */
L_fn_28063_00060A:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0xE8)); /* mov word ss:[bp+-0x2], 0xE8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x34)); /* mov word ss:[bp+-0x4], 0x34 */
L_fn_28063_000614:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC)); /* push word ds:[0x6BFC] */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xF);               /* mov ax, 0xF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xEA);              /* mov ax, 0xEA */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x6A);              /* mov ax, 0x6A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C392(cpu);                           /* call 0B29:1102 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 0x11); /* cmp word ds:[0x6BFC], 0x11 */
    if (cc_ne(cpu)) goto L_fn_28063_0006C7;  /* jne 0x06C7 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBEF8, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBEF8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBEF8), 0x0); /* cmp word ds:[0xBEF8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_28063_0006CD;  /* jne 0x06CD */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6C42), 0x7); /* cmp word ds:[0x6C42], 0x7 */
    if (cc_ne(cpu)) goto L_fn_28063_0006BE;  /* jne 0x06BE */
    cpu->ax = (uint16_t)(SCROLL_MAX);             /* mov ax, 0x140 */
    mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
    mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x1)); /* mov word ds:[0x685E], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BFE)); /* mov ax, word ds:[0x6BFE] */
    mem_write16(cpu, cpu->ds, 0xBF2A, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF2A], ax */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453C))); /* push word ds:[bx+0x453C] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x453A))); /* push word ds:[bx+0x453A] */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_24DF9(cpu);                           /* call 234B:1949 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006BE:;
    /* nop */                                /* nop */
    push16(cpu, SEG_27B0);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2873B(cpu);                           /* call 0x06D8 */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006C7:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6BFC, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6BFC), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6BFC] */
    goto L_fn_28063_0006CD;                  /* jmp 0x06CD */
L_fn_28063_0006CD:;
    push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1E440(cpu);                           /* call 1D0A:13A0 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t pens[] = { 0xFFFF, 0, 1, 2, 3, 4, 5, 6, 7, 7 };
    static const int16_t small[] = { 0, 1, 2, 3, 4, 5, 7, 0xF, 0x11, 0x14, 0x23, -1 };
    fid_init(0x280630001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        if (i % 6 != 5) {
            fid_poke16(c.ds, 0x685E, (i % 17 == 16) ? 1 : 0);
            fid_poke8(c.ds, 0x3DFE, (uint8_t)(i % 3 != 0));
            fid_poke16(c.ds, 0x6BFA, pens[i % 10]);
            fid_poke16(c.ds, 0x6BFC, (uint16_t)small[(i / 2) % 12]);
            fid_poke16(c.ds, 0x6BFE, (uint16_t)(i % 20));
            fid_poke16(c.ds, 0x6C42, (i % 2) ? 7 : (uint16_t)(i % 6));
            fid_poke16(c.ds, 0x6FB6, (uint16_t)(i % 3 == 0));
            fid_poke16(c.ds, 0xBEF4, (uint16_t)((i / 3) % 4));
            fid_poke16(c.ds, 0xBEF6, (uint16_t)small[(i / 5) % 12]);
            fid_poke16(c.ds, 0xBEF8, (uint16_t)(i % 3 == 0 ? 0 : i % 2));
            fid_poke16(c.ds, 0xBEFA, (uint16_t)(i % 4));
            fid_poke16(c.ds, 0xBF26, (uint16_t)(i % 2));
            fid_poke16(c.ds, 0xBF28, (i % 4 == 0) ? 0xFFFF : (uint16_t)small[(i / 7) % 12]);
            fid_poke16(c.ds, 0xBF2C, (i % 2) ? 1 : 0xFFFF);
            fid_poke16(c.ds, 0xBF2E, (uint16_t)(1 + i % 3));
            fid_poke16(c.ds, 0xBF30, (i % 2) ? 1 : 0xFFFF);
            fid_poke16(c.ds, 0xBF32, (uint16_t)small[(i / 11) % 6]);
            fid_poke16(c.ds, 0xBE64, (uint16_t)(i % 5 == 0));
            fid_poke16(c.ds, 0x97F9, 0x4000);
            fid_poke16(c.ds, 0x97FB, 0x2000);
            for (int k = 0; k < 3; k++) fid_poke16(c.ds, (uint16_t)(0x6C2E + 2 * k), (uint16_t)((i + k) % 7));
            for (int s = 0; s < 20; s++) fid_poke8(c.ds, (uint16_t)(0xBF10 + s), (uint8_t)((i + s) % 3 != 0));
            for (int p = 0; p < 8; p++) {
                fid_poke16(c.ds, (uint16_t)(0x6C02 + 4 * p), (uint16_t)(20 + 30 * p));
                fid_poke16(c.ds, (uint16_t)(0x6C04 + 4 * p), (uint16_t)(0x60 + (i * 7 + p * 13) % 0x70));
            }
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x27B0, ret_ip);
        fid_run(fn_28063_lifted, animate_auction_scene, &c);
    }
    fid_done("fn_28063");
    return 0;
}
