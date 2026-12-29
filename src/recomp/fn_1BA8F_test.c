/*
 * Fidelity test for fn_1BA8F. The lifted body is copied verbatim as fn_1BA8F_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 * Ten callees are recording stubs; fn_037A4 (localtime) returns the far
 * pointer 6000:0000 whose hour word (+4) the setup sets to 0..25. The setup
 * drives every message type: ds:[0xBA96] / ds:[0x6FAE] sentinels, the record
 * tables at 0x438E / 0x4392, the sums at 0x6F88 / 0x6F94 / 0x6F9A, the bits
 * of ds:[0xBFBA], and ds:[0x3DF2] for the early return.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"
void tutorial_on_mall_locks(CPU *cpu) { (void)cpu; }
void tutorial_on_mall_report(CPU *cpu) { (void)cpu; }
int tutorial_mall_bubble_text(CPU *cpu) { (void)cpu; return 0; }

#define CLEANED start_day_report

static void fn_1BA8F_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1BA8F");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1BA8F_000013;   /* ja 0x0013 */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1BA8F_000013:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000029;  /* jne 0x0029 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BF31(cpu);                           /* call 0B29:0CA1 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_1BA8F_000029:;
    mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
    cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0B099(cpu);                           /* call 091D:1EC9 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000049;  /* jne 0x0049 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1BA8F_000050;   /* je 0x0050 */
L_fn_1BA8F_000049:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
    goto L_fn_1BA8F_000055;                  /* jmp 0x0055 */
L_fn_1BA8F_000050:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
L_fn_1BA8F_000055:;
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1BA8F_000074;                  /* jmp 0x0074 */
L_fn_1BA8F_000059:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    if (cc_e(cpu)) goto L_fn_1BA8F_000073;   /* je 0x0073 */
    flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
    if (cc_e(cpu)) goto L_fn_1BA8F_000073;   /* je 0x0073 */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5866), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x5866], dx */
L_fn_1BA8F_000073:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BA8F_000074:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x589A)); /* cmp si, word ds:[0x589A] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1BA8F_000059;   /* jl 0x0059 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CA93(cpu);                           /* call 0x1004 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BA8F_00008B;   /* je 0x008B */
    mem_write16(cpu, cpu->ds, 0xA8C8, (uint16_t)(0x1)); /* mov word ds:[0xA8C8], 0x1 */
L_fn_1BA8F_00008B:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1BA8F_0000BE;                  /* jmp 0x00BE */
L_fn_1BA8F_000097:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF); /* cmp word ds:[bx+0x438E], 0xFFFF */
    if (cc_le(cpu)) goto L_fn_1BA8F_0000AA;  /* jle 0x00AA */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
L_fn_1BA8F_0000AA:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1BA8F_0000BD;   /* je 0x00BD */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
L_fn_1BA8F_0000BD:;
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BA8F_0000BE:;
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1BA8F_000097;   /* jl 0x0097 */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1BA8F_0000DA;                  /* jmp 0x00DA */
L_fn_1BA8F_0000C9:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* add di, word ds:[bx+0x6F94] */
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)))); /* add di, word ds:[bx+0x6F9A] */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BA8F_0000DA:;
    flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1BA8F_0000C9;   /* jl 0x00C9 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    goto L_fn_1BA8F_0000F4;                  /* jmp 0x00F4 */
L_fn_1BA8F_0000E8:;
    cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
L_fn_1BA8F_0000F4:;
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
    RECOMP_TICK(cpu);
    if (cc_l(cpu)) goto L_fn_1BA8F_0000E8;   /* jl 0x00E8 */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1BA8F_00010F;  /* jne 0x010F */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x3)); /* mov word ds:[0x584E], 0x3 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_00010F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_00011D;  /* jne 0x011D */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x5)); /* mov word ds:[0x584E], 0x5 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_00011D:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_00012B;  /* jne 0x012B */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x2)); /* mov word ds:[0x584E], 0x2 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_00012B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000139;  /* jne 0x0139 */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x1)); /* mov word ds:[0x584E], 0x1 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_000139:;
    { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000145;  /* jne 0x0145 */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x0)); /* mov word ds:[0x584E], 0x0 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_000145:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_logic16(cpu, cpu->ax & 0x1);       /* test ax, 0x1 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000157;  /* jne 0x0157 */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x4)); /* mov word ds:[0x584E], 0x4 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_000157:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_logic16(cpu, cpu->ax & 0x2);       /* test ax, 0x2 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000169;  /* jne 0x0169 */
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x6)); /* mov word ds:[0x584E], 0x6 */
    goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
L_fn_1BA8F_000169:;
    mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
L_fn_1BA8F_00016F:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000179;  /* jne 0x0179 */
    goto L_fn_1BA8F_000269;                  /* jmp 0x0269 */
L_fn_1BA8F_000179:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x57C)); /* add dx, 0x57C */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0x6); /* cmp word ds:[0x584E], 0x6 */
    if (cc_ge(cpu)) goto L_fn_1BA8F_0001D1;  /* jge 0x01D1 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov bx, word ds:[0x584E] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589C))); /* mov ax, word ds:[bx+0x589C] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov bx, word ds:[0x584E] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A0)))); /* add ax, word ds:[bx+0x58A0] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x89], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0x3); /* cmp word ds:[0x584E], 0x3 */
    if (cc_ge(cpu)) goto L_fn_1BA8F_0001C0;  /* jge 0x01C0 */
    cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
    goto L_fn_1BA8F_0001C3;                  /* jmp 0x01C3 */
L_fn_1BA8F_0001C0:;
    cpu->ax = (uint16_t)(0x9E);              /* mov ax, 0x9E */
L_fn_1BA8F_0001C3:;
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0x1)); /* mov byte es:[bx+0xCD], 0x1 */
    goto L_fn_1BA8F_0001E6;                  /* jmp 0x01E6 */
L_fn_1BA8F_0001D1:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(0xC8)); /* mov word es:[bx+0x89], 0xC8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBE)); /* mov word ss:[bp+-0x4], 0xBE */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0xF)); /* mov byte es:[bx+0xCD], 0xF */
L_fn_1BA8F_0001E6:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4EA))); /* mov al, byte es:[bx+0x4EA] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8B], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0xB4); /* cmp word es:[bx+0x89], 0xB4 */
    if (cc_le(cpu)) goto L_fn_1BA8F_00021A;  /* jle 0x021A */
    mem_write16(cpu, cpu->ds, 0xB8DB, (uint16_t)(0x0)); /* mov word ds:[0xB8DB], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF85)); /* add ax, 0xFF85 */
    mem_write16(cpu, cpu->ds, 0xB8DF, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DF], ax */
    goto L_fn_1BA8F_00022E;                  /* jmp 0x022E */
L_fn_1BA8F_00021A:;
    mem_write16(cpu, cpu->ds, 0xB8DB, (uint16_t)(0x1)); /* mov word ds:[0xB8DB], 0x1 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x18)); /* add ax, 0x18 */
    mem_write16(cpu, cpu->ds, 0xB8DF, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DF], ax */
L_fn_1BA8F_00022E:;
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFE7)); /* add ax, 0xFFE7 */
    mem_write16(cpu, cpu->ds, 0xB8DD, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DD], ax */
    cpu->ax = (uint16_t)(0x60);              /* mov ax, 0x60 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27B39(cpu);                           /* call 27B0:0039 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov ax, word ds:[0x584E] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_27C84(cpu);                           /* call 27B0:0184 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, 0xA8C6, (uint16_t)(0x1)); /* mov word ds:[0xA8C6], 0x1 */
    goto L_fn_1BA8F_00026F;                  /* jmp 0x026F */
L_fn_1BA8F_000269:;
    mem_write16(cpu, cpu->ds, 0xA8C6, (uint16_t)(0x0)); /* mov word ds:[0xA8C6], 0x0 */
L_fn_1BA8F_00026F:;
    mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x0)); /* mov byte ds:[0x584C], 0x0 */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
    if (cc_e(cpu)) goto L_fn_1BA8F_000283;   /* je 0x0283 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_1BA8F_000283:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_01D09(cpu);                           /* call 0000:1D09 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_037A4(cpu);                           /* call 0000:37A4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
    mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(0x0)); /* mov byte ds:[0x584D], 0x0 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x16] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x9); /* cmp word es:[bx+0x4], 0x9 */
    if (cc_l(cpu)) goto L_fn_1BA8F_0002C8;   /* jl 0x02C8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x14); /* cmp word es:[bx+0x4], 0x14 */
    if (cc_g(cpu)) goto L_fn_1BA8F_0002C8;   /* jg 0x02C8 */
    mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x0)); /* mov word ds:[0x5848], 0x0 */
    goto L_fn_1BA8F_0002CE;                  /* jmp 0x02CE */
L_fn_1BA8F_0002C8:;
    mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x1)); /* mov word ds:[0x5848], 0x1 */
L_fn_1BA8F_0002CE:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
    if (cc_ne(cpu)) goto L_fn_1BA8F_000301;  /* jne 0x0301 */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB90B);            /* mov ax, 0xB90B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9B52);            /* mov ax, 0x9B52 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0xB90B);            /* mov ax, 0xB90B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x9B4F);            /* mov ax, 0x9B4F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_04FB8(cpu);                           /* call 0000:4FB8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1BA8F_000301:;
    push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0F5C8(cpu);                           /* call 0F0B:0518 */
    /* nop */                                /* nop */
    push16(cpu, SEG_1B5D);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1CB77(cpu);                           /* call 0x10E8 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

FID_FAR_STUB(fn_0BF31, 0x0BF31)
FID_FAR_STUB(fn_0B099, 0x0B099)
FID_FAR_STUB(fn_1CA93, 0x1CA93)
FID_FAR_STUB(fn_27B39, 0x27B39)
FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_27C84, 0x27C84)
FID_FAR_STUB(fn_01D09, 0x01D09)
FID_FAR_STUB(fn_04FB8, 0x04FB8)
FID_FAR_STUB(fn_0F5C8, 0x0F5C8)
FID_FAR_STUB(fn_1CB77, 0x1CB77)

/* localtime stub: returns a pointer into the stack-free scratch at
 * 6000:0000 whose hour (+4) is set by the case setup. */
void fn_037A4(CPU *cpu)
{
    fid_rec(cpu, 'C', 0x037A4, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4)));
    (void)pop16(cpu);
    (void)pop16(cpu);
    cpu->ax = 0;
    cpu->dx = 0x6000;
}

int main(void)
{
    fid_init(0x1BA8F);
    for (int i = 0; i < 3000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[12];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 12; k++)
            args[k] = fid_rand16();
        {
            static const uint16_t ff = 0xFFFF;
            fid_poke16(c.ds, 0xBA96, (i % 3 == 0) ? ff : fid_rand16());
            fid_poke16(c.ds, 0x6FAE, (i % 5 == 0) ? ff : fid_rand16());
            fid_poke16(c.ds, 0x589A, (uint16_t)(fid_rand() % 9));
            fid_poke16(c.ds, 0x5E63, (uint16_t)(fid_rand() % 6));
            for (int k = 0; k < 10; k++) {
                int r = fid_rand() % 4;
                fid_poke16(c.ds, (uint16_t)(0x438E + 0x14 * k), r == 0 ? (uint16_t)(fid_rand() % 5) : ff);
                fid_poke16(c.ds, (uint16_t)(0x4392 + 0x14 * k), (fid_rand() % 3 == 0) ? 7 : ff);
            }
            if (i % 2) for (int k = 0; k < 6; k++) fid_poke16(c.ds, (uint16_t)(0x6F88 + 2 * k), 0);
            if (i % 3) for (int k = 0; k < 6; k++) { fid_poke16(c.ds, (uint16_t)(0x6F94 + 2 * k), 0); fid_poke16(c.ds, (uint16_t)(0x6F9A + 2 * k), 0); }
            fid_poke8(c.ds, 0xBFBA, (uint8_t)fid_rand());
            fid_poke16(c.ds, 0x91D1, (uint16_t)(fid_rand() % 0x8000));
            fid_poke16(c.ds, 0x91D3, 0x7000);
            fid_poke8(c.ds, 0x3DF2, (i % 4 == 0) ? 1 : 0);
            fid_poke16(0x6000, 4, (uint16_t)(fid_rand() % 26));
        }
        fid_far_frame(&c, args, 0, fid_rand16(), ret);
        fid_run(fn_1BA8F_lifted, CLEANED, &c);
    }
    fid_done("fn_1BA8F");
    return 0;
}
