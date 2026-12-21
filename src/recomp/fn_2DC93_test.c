/*
 * Fidelity test for fn_2DC93 (daily_simulation_step).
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

void daily_simulation_step(CPU *cpu);
void catz_div0(const char *kind) { (void)kind; fid_fail("divide error"); }
FID_FAR_STUB(fn_0C5D0, 0x0C5D0)
FID_FAR_STUB(fn_01B4D, 0x01B4D)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_05BE8, 0x05BE8)
FID_FAR_STUB(fn_13336, 0x13336)
FID_NEAR_STUB(fn_2B10F, 0x2B10F)
FID_FAR_STUB(fn_27B6F, 0x27B6F)
FID_NEAR_STUB(fn_2BB56, 0x2BB56)
FID_NEAR_STUB(fn_2C1BE, 0x2C1BE)
FID_NEAR_STUB(fn_2E3ED, 0x2E3ED)
FID_FAR_STUB(fn_0172F, 0x0172F)
FID_NEAR_STUB(fn_2E598, 0x2E598)
FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_0B342, 0x0B342)
FID_NEAR_STUB(fn_2B864, 0x2B864)
FID_NEAR_STUB(fn_2C335, 0x2C335)
FID_NEAR_STUB(fn_2CA76, 0x2CA76)
FID_NEAR_STUB(fn_2CD45, 0x2CD45)
FID_NEAR_STUB(fn_2D380, 0x2D380)
FID_NEAR_STUB(fn_2DB46, 0x2DB46)
FID_FAR_STUB(fn_17257, 0x17257)
FID_FAR_STUB(fn_25852, 0x25852)
FID_FAR_STUB(fn_0173E, 0x0173E)
FID_FAR_STUB(fn_0163F, 0x0163F)
FID_FAR_STUB(fn_1834F, 0x1834F)

static void fn_2DC93_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2DC93");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x80)); /* sub sp, 0x80 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_000014;   /* ja 0x0014 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_000014:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FC9), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FC9] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C5D0(cpu);                           /* call 0B29:1340 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_2DC93_000024;   /* je 0x0024 */
    goto L_fn_2DC93_000746;                  /* jmp 0x0746 */
L_fn_2DC93_000024:;
    mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x0)); /* mov byte ds:[0x6FC8], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0038; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
    mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->dx)); /* mov word ds:[0xBF63], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15A))); /* mov ax, word es:[bx+0x15A] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x158))); /* mov dx, word es:[bx+0x158] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBAD6)); /* cmp ax, word ds:[0xBAD6] */
    if (cc_g(cpu)) goto L_fn_2DC93_000068;   /* jg 0x0068 */
    if (cc_l(cpu)) goto L_fn_2DC93_00005D;   /* jl 0x005D */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBAD4)); /* cmp dx, word ds:[0xBAD4] */
    if (cc_ae(cpu)) goto L_fn_2DC93_000068;  /* jae 0x0068 */
L_fn_2DC93_00005D:;
    cpu->dx = (uint16_t)(0x2);               /* mov dx, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF63)); /* mov ax, word ds:[0xBF63] */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    mem_write16(cpu, cpu->ds, 0xBF63, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF63], ax */
L_fn_2DC93_000068:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_00009C;   /* je 0x009C */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF97] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF97), 0x0); /* cmp word ds:[0xBF97], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_00007D;   /* je 0x007D */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
L_fn_2DC93_00007D:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+0x6F88] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF99)); /* mov bx, word ds:[0xBF99] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[bx+-0x460A] */
    mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
L_fn_2DC93_00009C:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x8); /* cmp word ds:[0xBF63], 0x8 */
    if (cc_ge(cpu)) goto L_fn_2DC93_0000A6;  /* jge 0x00A6 */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
L_fn_2DC93_0000A6:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x1E);              /* mov bx, 0x1E */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00AF; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_e(cpu)) goto L_fn_2DC93_0000B8;   /* je 0x00B8 */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
L_fn_2DC93_0000B8:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ds, 0x5E63); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x00BE; recomp_div0("idiv16"); } } /* idiv word ds:[0x5E63] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2DC93_000166;                  /* jmp 0x0166 */
L_fn_2DC93_0000CA:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp ax, word ds:[0x5E63] */
    if (cc_ne(cpu)) goto L_fn_2DC93_0000D8;  /* jne 0x00D8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
L_fn_2DC93_0000D8:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_000162;   /* je 0x0162 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    mem_write16(cpu, cpu->ds, 0xBF99, (uint16_t)(cpu->ax)); /* mov word ds:[0xBF99], ax */
    mem_write16(cpu, cpu->ds, 0xBF97, (uint16_t)(0x7)); /* mov word ds:[0xBF97], 0x7 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+0x6F88] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 0x0); /* cmp word ds:[bx+-0x460A], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_00010E;   /* je 0x010E */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov bx, word ss:[bp+-0x6] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x460A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[bx+-0x460A] */
L_fn_2DC93_00010E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4D))); /* push word ds:[bx+0x5D4D] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D4B))); /* push word ds:[bx+0x5D4B] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0129; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xD2)); /* add dx, 0xD2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x80)); /* lea ax, word ss:[bp+-0x80] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05BE8(cpu);                           /* call 0000:5BE8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x80)); /* lea ax, word ss:[bp+-0x80] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
    goto L_fn_2DC93_00016F;                  /* jmp 0x016F */
L_fn_2DC93_000162:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_2DC93_000166:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
    if (cc_ge(cpu)) goto L_fn_2DC93_00016F;  /* jge 0x016F */
    RECOMP_TICK(cpu);
    goto L_fn_2DC93_0000CA;                  /* jmp 0x00CA */
L_fn_2DC93_00016F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 0x0); /* cmp word ds:[0xBF9D], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_00017A;   /* je 0x017A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF9D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBF9D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBF9D] */
L_fn_2DC93_00017A:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x6FCB), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x6FCB] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2B10F(cpu);                           /* call 0xD47C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_000199;   /* je 0x0199 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x6FB6, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x6FB6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FB6), 0x0); /* cmp word ds:[0x6FB6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_000199;  /* jne 0x0199 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27B6F(cpu);                           /* call 27B0:006F */
L_fn_2DC93_000199:;
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2BB56(cpu);                           /* call 0xDEC3 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA6)); /* mov ax, word ds:[0x6FA6] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x35ED), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x35ED], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAA)); /* mov ax, word ds:[0x6FAA] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3665), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x3665], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FCF))); /* mov al, byte ds:[bx+0x6FCF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FCB)); /* cmp ax, word ds:[0x6FCB] */
    if (cc_e(cpu)) goto L_fn_2DC93_0001CA;   /* je 0x01CA */
    goto L_fn_2DC93_000557;                  /* jmp 0x0557 */
L_fn_2DC93_0001CA:;
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB4)); /* mov ax, word ds:[0x6FB4] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FB2)); /* mov dx, word ds:[0x6FB2] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340B), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x340B], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x340D), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x340D], dx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF58)); /* mov ax, word ds:[0xBF58] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF56)); /* mov dx, word ds:[0xBF56] */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x34FB], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FD), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x34FD], dx */
    mem_write16(cpu, cpu->ds, 0x6FB4, (uint16_t)(0x0)); /* mov word ds:[0x6FB4], 0x0 */
    mem_write16(cpu, cpu->ds, 0x6FB2, (uint16_t)(0x0)); /* mov word ds:[0x6FB2], 0x0 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033))); /* mov ax, word ds:[bx+-0x4033] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035))); /* mov dx, word ds:[bx+-0x4035] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FB), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x34FB], ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x34FD), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x34FD], dx */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C1BE(cpu);                           /* call 0xE52B */
    mem_write16(cpu, cpu->ds, 0x6FCB, (uint16_t)(0x0)); /* mov word ds:[0x6FCB], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6FB8))); /* sub dx, word ds:[0x6FB8] */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FBA), 16)); /* sbb ax, word ds:[0x6FBA] */
    mem_write16(cpu, cpu->ds, 0x6FBE, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBE], ax */
    mem_write16(cpu, cpu->ds, 0x6FBC, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FBC], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0x6FBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x6FBA], ax */
    mem_write16(cpu, cpu->ds, 0x6FB8, (uint16_t)(cpu->dx)); /* mov word ds:[0x6FB8], dx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0xBFBD); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0xBFBD] */
    if (cc_ne(cpu)) goto L_fn_2DC93_000254;  /* jne 0x0254 */
    goto L_fn_2DC93_00052B;                  /* jmp 0x052B */
L_fn_2DC93_000254:;
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2E3ED(cpu);                           /* call 0x075A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE5)), cpu->dx))); /* add word ds:[bx+-0x3DE5], dx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x3DE3)), cpu->ax, 16))); /* adc word ds:[bx+-0x3DE3], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp ax, word ds:[0xBFBD] */
    if (cc_g(cpu)) goto L_fn_2DC93_0002AD;   /* jg 0x02AD */
    if (cc_l(cpu)) goto L_fn_2DC93_000293;   /* jl 0x0293 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp dx, word ds:[0xBFBB] */
    if (cc_ae(cpu)) goto L_fn_2DC93_0002AD;  /* jae 0x02AD */
L_fn_2DC93_000293:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* sub word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* sbb word ss:[bp+-0x2], dx */
L_fn_2DC93_0002AD:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), cpu->dx))); /* sub word ds:[0xBFBB], dx */
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), cpu->ax, 16))); /* sbb word ds:[0xBFBD], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x0); /* cmp word ds:[0x5C3C], 0x0 */
    if (cc_le(cpu)) goto L_fn_2DC93_0002C5;  /* jle 0x02C5 */
    goto L_fn_2DC93_0004F2;                  /* jmp 0x04F2 */
L_fn_2DC93_0002C5:;
    if (cc_l(cpu)) goto L_fn_2DC93_0002D1;   /* jl 0x02D1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0x0); /* cmp word ds:[0x5C3A], 0x0 */
    if (cc_b(cpu)) goto L_fn_2DC93_0002D1;   /* jb 0x02D1 */
    goto L_fn_2DC93_0004F2;                  /* jmp 0x04F2 */
L_fn_2DC93_0002D1:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x98);              /* mov ax, 0x98 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5852), 0xFFFF); /* cmp word ds:[0x5852], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_2DC93_0002F8;  /* jne 0x02F8 */
    goto L_fn_2DC93_00040A;                  /* jmp 0x040A */
L_fn_2DC93_0002F8:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xFFFF)); /* mov word ds:[0x6873], 0xFFFF */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5852)); /* mov bx, word ds:[0x5852] */
    flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
    if (cc_be(cpu)) goto L_fn_2DC93_00030A;  /* jbe 0x030A */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_00030A:;
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _t = mem_read16(cpu, SEG_28FF, (uint16_t)(cpu->bx + 0x53EF)); /* jmp word cs:[bx+0x53EF] */
      switch (_t) {
        case 0x4FB4: goto L_fn_2DC93_000311;
        case 0x5086: goto L_fn_2DC93_0003E3;
        case 0x518A: goto L_fn_2DC93_0004E7;
        case 0x508F: goto L_fn_2DC93_0003EC;
        case 0x5098: goto L_fn_2DC93_0003F5;
        case 0x50A1: goto L_fn_2DC93_0003FE;
        default: recomp_dispatch(cpu, SEG_28FF, _t); return;
      } }
L_fn_2DC93_000311:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1A], 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1C], 0x0 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2DC93_000386;                  /* jmp 0x0386 */
L_fn_2DC93_000327:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_000385;   /* je 0x0385 */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x454C))); /* mov bx, word ds:[bx+0x454C] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14)); /* lea ax, word ss:[bp+-0x14] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x4392))); /* mov ax, word ds:[si+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0x454A))); /* mov ax, word ds:[si+0x454A] */
    mem_write16(cpu, cpu->ss, cpu->bx, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, cpu->bx), cpu->ax))); /* add word ss:[bx], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), cpu->ax))); /* add word ss:[bp+-0x1C], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), cpu->dx, 16))); /* adc word ss:[bp+-0x1A], dx */
L_fn_2DC93_000385:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2DC93_000386:;
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_000327;   /* jl 0x0327 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F94)); /* mov dx, word ds:[0x6F94] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F96))); /* add dx, word ds:[0x6F96] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F98))); /* add dx, word ds:[0x6F98] */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_l(cpu)) goto L_fn_2DC93_0003B7;   /* jl 0x03B7 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6F9A)); /* mov dx, word ds:[0x6F9A] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F9C))); /* add dx, word ds:[0x6F9C] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x6F9E))); /* add dx, word ds:[0x6F9E] */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    if (cc_ge(cpu)) goto L_fn_2DC93_0003C0;  /* jge 0x03C0 */
L_fn_2DC93_0003B7:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEF)); /* mov word ds:[0x6873], 0xEF */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003C0:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x0); /* cmp word ss:[bp+-0x1A], 0x0 */
    if (cc_l(cpu)) goto L_fn_2DC93_0003D7;   /* jl 0x03D7 */
    if (cc_g(cpu)) goto L_fn_2DC93_0003CE;   /* jg 0x03CE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C)), 0x2); /* cmp word ss:[bp+-0x1C], 0x2 */
    if (cc_be(cpu)) goto L_fn_2DC93_0003D7;  /* jbe 0x03D7 */
L_fn_2DC93_0003CE:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xF0)); /* mov word ds:[0x6873], 0xF0 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003D7:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003E3:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE8)); /* mov word ds:[0x6873], 0xE8 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003EC:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE9)); /* mov word ds:[0x6873], 0xE9 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003F5:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE9)); /* mov word ds:[0x6873], 0xE9 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0003FE:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEA)); /* mov word ds:[0x6873], 0xEA */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_00040A:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFE1), 0x0); /* cmp word ds:[0xBFE1], 0x0 */
    if (cc_be(cpu)) goto L_fn_2DC93_000414;  /* jbe 0x0414 */
    goto L_fn_2DC93_0004BD;                  /* jmp 0x04BD */
L_fn_2DC93_000414:;
    if (cc_b(cpu)) goto L_fn_2DC93_000420;   /* jb 0x0420 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFDF), 0xA); /* cmp word ds:[0xBFDF], 0xA */
    if (cc_b(cpu)) goto L_fn_2DC93_000420;   /* jb 0x0420 */
    goto L_fn_2DC93_0004BD;                  /* jmp 0x04BD */
L_fn_2DC93_000420:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2DC93_000460;                  /* jmp 0x0460 */
L_fn_2DC93_00042C:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_00045F;   /* je 0x045F */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), cpu->ax))); /* add word ss:[bp+-0x14], ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF); /* cmp word ds:[bx+0x438E], 0xFFFF */
    if (cc_g(cpu)) goto L_fn_2DC93_00045F;   /* jg 0x045F */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x12] */
L_fn_2DC93_00045F:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2DC93_000460:;
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_00042C;   /* jl 0x042C */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 0x0); /* cmp word ss:[bp+-0x14], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_000473;  /* jne 0x0473 */
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEB)); /* mov word ds:[0x6873], 0xEB */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_000473:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 0x0); /* cmp word ss:[bp+-0x12], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_000481;   /* je 0x0481 */
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEC)); /* mov word ds:[0x6873], 0xEC */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_000481:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC0)); /* mov ax, word ds:[0x6FC0] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x6FC2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x6FC2] */
    if (cc_e(cpu)) goto L_fn_2DC93_000492;   /* je 0x0492 */
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xED)); /* mov word ds:[0x6873], 0xED */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_000492:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFA)); /* mov bx, word ds:[0xCCFA] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4033)), 0x0); /* cmp word ds:[bx+-0x4033], 0x0 */
    if (cc_b(cpu)) goto L_fn_2DC93_0004B3;   /* jb 0x04B3 */
    if (cc_a(cpu)) goto L_fn_2DC93_0004AB;   /* ja 0x04AB */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4035)), 0x1F4); /* cmp word ds:[bx+-0x4035], 0x1F4 */
    if (cc_be(cpu)) goto L_fn_2DC93_0004B3;  /* jbe 0x04B3 */
L_fn_2DC93_0004AB:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xEE)); /* mov word ds:[0x6873], 0xEE */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0004B3:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0004BD:;
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2DC93_0004CD;                  /* jmp 0x04CD */
L_fn_2DC93_0004C1:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88)), 0x0); /* cmp word ds:[bx+0x6F88], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_0004D3;  /* jne 0x04D3 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2DC93_0004CD:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_0004C1;   /* jl 0x04C1 */
L_fn_2DC93_0004D3:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
    if (cc_ne(cpu)) goto L_fn_2DC93_0004E1;  /* jne 0x04E1 */
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE6)); /* mov word ds:[0x6873], 0xE6 */
    goto L_fn_2DC93_0004E7;                  /* jmp 0x04E7 */
L_fn_2DC93_0004E1:;
    mem_write16(cpu, cpu->ds, 0x6873, (uint16_t)(0xE7)); /* mov word ds:[0x6873], 0xE7 */
L_fn_2DC93_0004E7:;
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2E598(cpu);                           /* call 0x0905 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2DC93_0004F2:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD), 0x0); /* cmp word ds:[0xBFBD], 0x0 */
    if (cc_g(cpu)) goto L_fn_2DC93_00052B;   /* jg 0x052B */
    if (cc_ne(cpu)) goto L_fn_2DC93_000502;  /* jne 0x0502 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB), 0x0); /* cmp word ds:[0xBFBB], 0x0 */
    if (cc_a(cpu)) goto L_fn_2DC93_00052B;   /* ja 0x052B */
L_fn_2DC93_000502:;
    mem_write16(cpu, cpu->ds, 0xBFBD, (uint16_t)(0x0)); /* mov word ds:[0xBFBD], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBFBB, (uint16_t)(0x0)); /* mov word ds:[0xBFBB], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2DC93_00052B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFA1), 0x18); /* cmp word ds:[0xBFA1], 0x18 */
    if (cc_ge(cpu)) goto L_fn_2DC93_000536;  /* jge 0x0536 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBFA1, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBFA1), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBFA1] */
L_fn_2DC93_000536:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xCCFE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xCCFE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
    cpu->bx = (uint16_t)(0x3);               /* mov bx, 0x3 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0541; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_2DC93_000552;  /* jne 0x0552 */
    mem_write16(cpu, cpu->ds, 0xBFDD, (uint16_t)(0x1)); /* mov word ds:[0xBFDD], 0x1 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
L_fn_2DC93_000552:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B342(cpu);                           /* call 0B29:00B2 */
L_fn_2DC93_000557:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC9)); /* mov ax, word ds:[0x6FC9] */
    cpu->bx = (uint16_t)(0x7);               /* mov bx, 0x7 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x055E; recomp_div0("idiv16"); } } /* idiv bx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_2DC93_0005D8;  /* jne 0x05D8 */
    mem_write16(cpu, cpu->ds, 0x6FC9, (uint16_t)(0x0)); /* mov word ds:[0x6FC9], 0x0 */
    mem_write8(cpu, cpu->ds, 0x6FC8, (uint8_t)(0x1)); /* mov byte ds:[0x6FC8], 0x1 */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2B864(cpu);                           /* call 0xDBD1 */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2C335(cpu);                           /* call 0xE6A2 */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2CA76(cpu);                           /* call 0xEDE3 */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2CD45(cpu);                           /* call 0xF0B2 */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2D380(cpu);                           /* call 0xF6ED */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FC2), 0x0); /* cmp word ds:[0x6FC2], 0x0 */
    if (cc_b(cpu)) goto L_fn_2DC93_00059E;   /* jb 0x059E */
    if (cc_a(cpu)) goto L_fn_2DC93_000593;   /* ja 0x0593 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FC0), 0x1C); /* cmp word ds:[0x6FC0], 0x1C */
    if (cc_be(cpu)) goto L_fn_2DC93_00059E;  /* jbe 0x059E */
L_fn_2DC93_000593:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x6); /* cmp word ds:[0xBF63], 0x6 */
    if (cc_l(cpu)) goto L_fn_2DC93_00059E;   /* jl 0x059E */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2DB46(cpu);                           /* call 0xFEB3 */
L_fn_2DC93_00059E:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF61, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF61), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF61] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F88), 0x0); /* cmp word ds:[0x6F88], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_0005D2;  /* jne 0x05D2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
    if (cc_g(cpu)) goto L_fn_2DC93_0005D2;   /* jg 0x05D2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x4); /* cmp word ds:[0xBF63], 0x4 */
    if (cc_l(cpu)) goto L_fn_2DC93_0005D8;   /* jl 0x05D8 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF9F] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
    if (cc_le(cpu)) goto L_fn_2DC93_0005D8;  /* jle 0x05D8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5A), 0x0); /* cmp word ds:[0x3C5A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_0005D8;  /* jne 0x05D8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_17257(cpu);                           /* call 13C5:3607 */
    goto L_fn_2DC93_0005D8;                  /* jmp 0x05D8 */
    goto L_fn_2DC93_0005D8;                  /* jmp 0x05D8 */
L_fn_2DC93_0005D2:;
    mem_write16(cpu, cpu->ds, 0xBF9F, (uint16_t)(0x0)); /* mov word ds:[0xBF9F], 0x0 */
L_fn_2DC93_0005D8:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov bx, word ds:[0xCCFE] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FCF))); /* mov al, byte ds:[bx+0x6FCF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x6FCB)); /* cmp ax, word ds:[0x6FCB] */
    if (cc_e(cpu)) goto L_fn_2DC93_0005F0;   /* je 0x05F0 */
    goto L_fn_2DC93_0006F4;                  /* jmp 0x06F4 */
L_fn_2DC93_0005F0:;
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2E3ED(cpu);                           /* call 0x075A */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0xBFBD)); /* cmp dx, word ds:[0xBFBD] */
    if (cc_g(cpu)) goto L_fn_2DC93_00060A;   /* jg 0x060A */
    if (cc_l(cpu)) goto L_fn_2DC93_000603;   /* jl 0x0603 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBFBB)); /* cmp ax, word ds:[0xBFBB] */
    if (cc_ae(cpu)) goto L_fn_2DC93_00060A;  /* jae 0x060A */
L_fn_2DC93_000603:;
    /* nop */                                /* nop */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_2E3ED(cpu);                           /* call 0x075A */
    goto L_fn_2DC93_000611;                  /* jmp 0x0611 */
L_fn_2DC93_00060A:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov dx, word ds:[0xBFBD] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov ax, word ds:[0xBFBB] */
L_fn_2DC93_000611:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    goto L_fn_2DC93_00063F;                  /* jmp 0x063F */
L_fn_2DC93_00061B:;
    cpu->bx = (uint16_t)(cpu->di);           /* mov bx, di */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0x36);              /* mov dx, 0x36 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5D49)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[bx+0x5D49] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2DC93_00063F:;
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp di, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_00061B;   /* jl 0x061B */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x5C3C)); /* cmp ax, word ds:[0x5C3C] */
    if (cc_l(cpu)) goto L_fn_2DC93_00067F;   /* jl 0x067F */
    if (cc_g(cpu)) goto L_fn_2DC93_000659;   /* jg 0x0659 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x5C3A)); /* cmp dx, word ds:[0x5C3A] */
    if (cc_be(cpu)) goto L_fn_2DC93_00067F;  /* jbe 0x067F */
L_fn_2DC93_000659:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_25852(cpu);                           /* call 234B:23A2 */
    { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
    if (cc_e(cpu)) goto L_fn_2DC93_00067F;   /* je 0x067F */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x81);              /* mov ax, 0x81 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2DC93_00067F:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x4384)); /* mov word ss:[bp+-0xC], 0x4384 */
    goto L_fn_2DC93_0006A2;                  /* jmp 0x06A2 */
L_fn_2DC93_000690:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xE)), 0xFFFF); /* cmp word es:[bx+0xE], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_0006A1;   /* je 0x06A1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
L_fn_2DC93_0006A1:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
L_fn_2DC93_0006A2:;
    flags_cmp16(cpu, cpu->di, 0xA);          /* cmp di, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_000690;   /* jl 0x0690 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x1); /* cmp word ds:[0xCCFE], 0x1 */
    if (cc_e(cpu)) goto L_fn_2DC93_0006B5;   /* je 0x06B5 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xCCFE), 0x7); /* cmp word ds:[0xCCFE], 0x7 */
    if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
L_fn_2DC93_0006B5:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6F8A), 0x0); /* cmp word ds:[0x6F8A], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_2DC93_0006F4;   /* je 0x06F4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF63), 0x4); /* cmp word ds:[0xBF63], 0x4 */
    if (cc_l(cpu)) goto L_fn_2DC93_0006F4;   /* jl 0x06F4 */
    mem_write8(cpu, cpu->ds, 0xBFB9, (uint8_t)(0x1)); /* mov byte ds:[0xBFB9], 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FC0)); /* mov ax, word ds:[0x6FC0] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x6FC2); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x6FC2] */
    if (cc_ne(cpu)) goto L_fn_2DC93_0006F4;  /* jne 0x06F4 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(0x8A);              /* mov ax, 0x8A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_2DC93_0006F4:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), 0x5F5); /* cmp word ds:[0x5C3C], 0x5F5 */
    if (cc_l(cpu)) goto L_fn_2DC93_000746;   /* jl 0x0746 */
    if (cc_g(cpu)) goto L_fn_2DC93_000706;   /* jg 0x0706 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), 0xE100); /* cmp word ds:[0x5C3A], 0xE100 */
    if (cc_be(cpu)) goto L_fn_2DC93_000746;  /* jbe 0x0746 */
L_fn_2DC93_000706:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1F00)); /* add dx, 0x1F00 */
    cpu->ax = (uint16_t)(flags_adc(cpu, cpu->ax, 0xFA0A, 16)); /* adc ax, 0xFA0A */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), cpu->dx))); /* sub word ds:[0xBAD4], dx */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), cpu->ax, 16))); /* sbb word ds:[0xBAD6], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD6), 0x0); /* cmp word ds:[0xBAD6], 0x0 */
    if (cc_g(cpu)) goto L_fn_2DC93_000746;   /* jg 0x0746 */
    if (cc_l(cpu)) goto L_fn_2DC93_00073A;   /* jl 0x073A */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBAD4), 0x0); /* cmp word ds:[0xBAD4], 0x0 */
    if (cc_ae(cpu)) goto L_fn_2DC93_000746;  /* jae 0x0746 */
L_fn_2DC93_00073A:;
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(0x0)); /* mov word ds:[0xBAD6], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(0x0)); /* mov word ds:[0xBAD4], 0x0 */
L_fn_2DC93_000746:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->ah = (uint8_t)(0x4F);               /* mov ah, 0x4F */
    { uint8_t _t = mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76)); mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint8_t)(cpu->dl)); cpu->dl = (uint8_t)(_t); } /* xchg byte ds:[bx+si+-0x76], dl */
    push16(cpu, cpu->cx);                    /* push cx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x76), (uint16_t)(pop16(cpu))); /* pop word ds:[bx+si+-0x76] */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5550)); /* mov ax, word ds:[0x5550] */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_00076B;   /* ja 0x076B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_00076B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0173E(cpu);                           /* call 0000:173E */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_l(cpu)) goto L_fn_2DC93_000792;   /* jl 0x0792 */
    if (cc_g(cpu)) goto L_fn_2DC93_00078D;   /* jg 0x078D */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_be(cpu)) goto L_fn_2DC93_000792;  /* jbe 0x0792 */
L_fn_2DC93_00078D:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_2DC93_000794;                  /* jmp 0x0794 */
L_fn_2DC93_000792:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_2DC93_000794:;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBD)); /* push word ds:[0xBFBD] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xBFBB)); /* push word ds:[0xBFBB] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->dx, 16))); /* adc word ss:[bp+-0x2], dx */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBFC7); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBFC7 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBFC7] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x142))); /* mov cx, word es:[bx+0x142] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x140))); /* mov bx, word es:[bx+0x140] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_0007E8;   /* ja 0x07E8 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_0007E8:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2DC93_000893;                  /* jmp 0x0893 */
L_fn_2DC93_0007ED:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
    if (cc_le(cpu)) goto L_fn_2DC93_00081F;  /* jle 0x081F */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAE)); /* mov bx, word ds:[0x6FAE] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A3E))); /* mov ax, word ds:[bx+0x5A3E] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov dx, word ds:[0xCCFC] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xA)); /* add dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0814; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
L_fn_2DC93_00081F:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_000892;   /* je 0x0892 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4394))); /* mov ax, word ds:[bx+0x4394] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->bx = (uint16_t)(0x14);              /* mov bx, 0x14 */
    push16(cpu, cpu->dx);                    /* push dx */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392))); /* mov ax, word ds:[bx+0x4392] */
    cpu->dx = (uint16_t)(0x1A);              /* mov dx, 0x1A */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4552))); /* mov dx, word ds:[bx+0x4552] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4550))); /* mov ax, word ds:[bx+0x4550] */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01B4D(cpu);                           /* call 0000:1B4D */
    cpu->bx = (uint16_t)(0x32);              /* mov bx, 0x32 */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_28FF; cpu->ip = 0x0874; recomp_div0("idiv16"); } } /* idiv bx */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x32)); /* add dx, 0x32 */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
L_fn_2DC93_000892:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2DC93_000893:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    if (cc_ge(cpu)) goto L_fn_2DC93_00089B;  /* jge 0x089B */
    RECOMP_TICK(cpu);
    goto L_fn_2DC93_0007ED;                  /* jmp 0x07ED */
L_fn_2DC93_00089B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBD)); /* mov ax, word ds:[0xBFBD] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFBB)); /* mov dx, word ds:[0xBFBB] */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->dx))); /* sub word ds:[0x5C3A], dx */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_sbb(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->ax, 16))); /* sbb word ds:[0x5C3C], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_2DC93_0008F0;                  /* jmp 0x08F0 */
L_fn_2DC93_0008AE:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6FA6))); /* mov ax, word ds:[bx+0x6FA6] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6875))); /* mov ax, word ds:[bx+0x6875] */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5)); /* add ax, 0x5 */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0163F(cpu);                           /* call 0000:163F */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0172F(cpu);                           /* call 0000:172F */
    mem_write16(cpu, cpu->ds, 0x5C3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x5C3A), cpu->ax))); /* add word ds:[0x5C3A], ax */
    mem_write16(cpu, cpu->ds, 0x5C3C, (uint16_t)(flags_adc(cpu, mem_read16(cpu, cpu->ds, 0x5C3C), cpu->dx, 16))); /* adc word ds:[0x5C3C], dx */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_2DC93_0008F0:;
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_2DC93_0008AE;   /* jl 0x08AE */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3C)); /* mov ax, word ds:[0x5C3C] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5C3A)); /* mov dx, word ds:[0x5C3A] */
    mem_write16(cpu, cpu->ds, 0xBAD6, (uint16_t)(cpu->ax)); /* mov word ds:[0xBAD6], ax */
    mem_write16(cpu, cpu->ds, 0xBAD4, (uint16_t)(cpu->dx)); /* mov word ds:[0xBAD4], dx */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2DC93_000910;   /* ja 0x0910 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2DC93_000910:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2DC93_000928;   /* je 0x0928 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2DC93_000928:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1834F(cpu);                           /* call 17E5:04FF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t table[7] = { 0x4FB4, 0x5086, 0x518A, 0x508F, 0x518A, 0x5098, 0x50A1 };
    fid_init(0x2DC930001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        /* jump table cs:[bx+0x53EF] in the code segment */
        for (int k = 0; k < 7; k++) fid_poke16(0x28FF, (uint16_t)(0x53EF + 2 * k), table[k]);
        if (i % 5 != 4) {
            uint16_t month = (uint16_t)(i % 12);
            uint16_t day = (uint16_t)(1 + (i / 3) % 31);
            fid_poke16(c.ds, 0xCCFE, month);
            fid_poke16(c.ds, 0xCCFC, (uint16_t)((i / 12) % 6));
            fid_poke16(c.ds, 0x6FCB, day);
            fid_poke16(c.ds, (uint16_t)(0x6FCF + 2 * month), (uint16_t)((i % 2) ? day : 30));
            fid_poke16(c.ds, 0x6FC9, (uint16_t)((i / 2) % 15));
            fid_poke16(c.ds, 0xBF63, (uint16_t)((i / 5) % 12));
            fid_poke16(c.ds, 0x5852, (i % 9 == 8) ? 0xFFFF : (uint16_t)(i % 9));
            fid_poke16(c.ds, 0xBF9F, (uint16_t)(i % 4));
            fid_poke16(c.ds, 0x6F8A, (uint16_t)(i % 2));
            fid_poke16(c.ds, 0xBF97, (uint16_t)(i % 3));
            /* committed cash: sometimes negative, sometimes huge */
            if (i % 7 == 0) { fid_poke16(c.ds, 0x5C3C, 0xFFFF); fid_poke16(c.ds, 0x5C3A, (uint16_t)(0x8000 + i)); }
            else if (i % 7 == 1) { fid_poke16(c.ds, 0x5C3C, 0x05F5); fid_poke16(c.ds, 0x5C3A, (uint16_t)(0xE0F0 + i)); }
            else { fid_poke16(c.ds, 0x5C3C, 0x0000); fid_poke16(c.ds, 0x5C3A, (uint16_t)(1000 + i)); }
            fid_poke16(c.ds, 0xBFBD, (i % 4 == 0) ? 0x0000 : (uint16_t)(i % 3));
            fid_poke16(c.ds, 0xBFBB, (i % 4 == 0) ? (uint16_t)(i % 2) : (uint16_t)i);
            fid_poke16(c.ds, 0xBFC7, 0xD000);
            for (int p = 0; p < 10; p++) {
                uint16_t b = (uint16_t)(0x4384 + 0x14 * p);
                fid_poke16(c.ds, (uint16_t)(b + 0x0E), ((i + p) % 3 == 0) ? 0xFFFF : (uint16_t)((i + p) % 8));
                fid_poke16(c.ds, (uint16_t)(b + 0x10), ((i + p) % 4 == 0) ? 0 : (uint16_t)(1 + (i + p) % 5));
            }
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x28FF, ret_ip);
        fid_run(fn_2DC93_lifted, daily_simulation_step, &c);
    }
    fid_done("fn_2DC93");
    return 0;
}
