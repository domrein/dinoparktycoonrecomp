/*
 * start_day_report.c - cleaned body of fn_1BA8F (linear 0x1BA8F).
 *
 * Far, no arguments. Entry 1B5D:0F3F. Returns AX = 0.
 *
 * Order of work, as in the image:
 * 1. If ds:[0xBA96] is 0xFFFF: fn_0BF31(0xB, 0). ds:[0x3C69] = 1.
 *    set_plane_stride(0x140) (320, screen width).
 * 2. [bp-2] = 1 unless both ds:[0x6FAE] and ds:[0xBA96] are 0xFFFF; it is
 *    written to word 0 of every 0xA-byte record at ds:[0x5866] for
 *    i < ds:[0x589A] except i = 3 and 4. fn_1CA93 (push cs / call near);
 *    ds:[0xA8C8] = 1 when [bp-2] is set.
 * 3. Counts over the 10 records of 0x14 bytes at ds:[0x438E]: [bp-6] =
 *    records with +0 > -1 (signed), [bp-8] = records with +4 != 0xFFFF.
 *    DI = sum of ds:[0x6F94 + 2i] + ds:[0x6F9A + 2i] for i < 3. [bp-0xA] =
 *    sum of ds:[0x6F88 + 2i] for i < ds:[0x5E63].
 * 4. Message type ds:[0x584E]: 3 if ds:[0x6FAE] is 0xFFFF; else 5 if
 *    [bp-6] is 0; 2 if [bp-0xA] is 0; 1 if [bp-8] is 0; 0 if DI is 0; 4 if
 *    bit 0 of ds:[0xBFBA] is clear; 6 if bit 1 is clear; else 0xFFFF.
 * 5. With a type: panel = ds:[0x91D1] far + 0x57C. Types below 6: panel x
 *    (+0x89) = (rect[type].x0 + rect[type].x1) / 2 from the 0x10-byte
 *    records at ds:[0x589C] / ds:[0x58A0] (signed, toward zero), y base 0x5A
 *    for types 0..2 and 0x9E for 3..5, +0xCD = 1. Type 6: x = 0xC8 (an x
 *    position, 200, not the screen height), y base 0xBE, +0xCD = 0xF.
 *    +0x8B = y base - DG_FONT byte +0x4EA. ds:[0xB8DB] / ds:[0xB8DF] pick
 *    the side: x > 0xB4 -> 0 and x - 0x7B, else 1 and x + 0x18;
 *    ds:[0xB8DD] = +0x8B - 0x19. fn_27B39(0x60); fn_27C84(fn_195ED(type +
 *    8)) (far result); ds:[0xA8C6] = 1. Without a type: ds:[0xA8C6] = 0.
 * 6. ds:[0x584C] = 0. If ds:[0x3DF2] is non-zero, return here.
 * 7. Clock: t = fn_01D09(0) (DX:AX into [bp-0x12]); tm = fn_037A4(&t)
 *    ([bp-0x16] far). ds:[0x584D] = 0. ds:[0x5848] = 0 when 9 <= tm[+4]
 *    <= 20 (day), else 1. By day, 3 bytes from ds:[0xB90B] are copied to
 *    ds:[0x9B52] and to ds:[0x9B4F] (fn_04FB8).
 * 8. fn_0F5C8; fn_1CB77 (push cs / call near).
 *
 * The name start_day_report is inferred from behavior (no symbols or debug info).
 * fn_1BA8F is a one-line shim.
 *
 * src/recomp/fn_1BA8F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1BA8F(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1BA8F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1BA8F_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1BA8F_000013:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000029;  /* jne 0x0029 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1BA8F_000029:;
//     mem_write16(cpu, cpu->ds, 0x3C69, (uint16_t)(0x1)); /* mov word ds:[0x3C69], 0x1 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000049;  /* jne 0x0049 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1BA8F_000050;   /* je 0x0050 */
// L_fn_1BA8F_000049:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
//     goto L_fn_1BA8F_000055;                  /* jmp 0x0055 */
// L_fn_1BA8F_000050:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
// L_fn_1BA8F_000055:;
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1BA8F_000074;                  /* jmp 0x0074 */
// L_fn_1BA8F_000059:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     if (cc_e(cpu)) goto L_fn_1BA8F_000073;   /* je 0x0073 */
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     if (cc_e(cpu)) goto L_fn_1BA8F_000073;   /* je 0x0073 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5866), (uint16_t)(cpu->dx)); /* mov word ds:[bx+0x5866], dx */
// L_fn_1BA8F_000073:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1BA8F_000074:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x589A)); /* cmp si, word ds:[0x589A] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1BA8F_000059;   /* jl 0x0059 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CA93(cpu);                           /* call 0x1004 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x0); /* cmp word ss:[bp+-0x2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BA8F_00008B;   /* je 0x008B */
//     mem_write16(cpu, cpu->ds, 0xA8C8, (uint16_t)(0x1)); /* mov word ds:[0xA8C8], 0x1 */
// L_fn_1BA8F_00008B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1BA8F_0000BE;                  /* jmp 0x00BE */
// L_fn_1BA8F_000097:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF); /* cmp word ds:[bx+0x438E], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_1BA8F_0000AA;  /* jle 0x00AA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x6] */
// L_fn_1BA8F_0000AA:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF); /* cmp word ds:[bx+0x4392], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1BA8F_0000BD;   /* je 0x00BD */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x8] */
// L_fn_1BA8F_0000BD:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1BA8F_0000BE:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1BA8F_000097;   /* jl 0x0097 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1BA8F_0000DA;                  /* jmp 0x00DA */
// L_fn_1BA8F_0000C9:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F94)))); /* add di, word ds:[bx+0x6F94] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F9A)))); /* add di, word ds:[bx+0x6F9A] */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1BA8F_0000DA:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1BA8F_0000C9;   /* jl 0x00C9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1BA8F_0000F4;                  /* jmp 0x00F4 */
// L_fn_1BA8F_0000E8:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x6F88))); /* mov ax, word ds:[bx+0x6F88] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), cpu->ax))); /* add word ss:[bp+-0xA], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1BA8F_0000F4:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5E63)); /* cmp si, word ds:[0x5E63] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1BA8F_0000E8;   /* jl 0x00E8 */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAE), 0xFFFF); /* cmp word ds:[0x6FAE], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_00010F;  /* jne 0x010F */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x3)); /* mov word ds:[0x584E], 0x3 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_00010F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6)), 0x0); /* cmp word ss:[bp+-0x6], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_00011D;  /* jne 0x011D */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x5)); /* mov word ds:[0x584E], 0x5 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_00011D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x0); /* cmp word ss:[bp+-0xA], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_00012B;  /* jne 0x012B */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x2)); /* mov word ds:[0x584E], 0x2 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_00012B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000139;  /* jne 0x0139 */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x1)); /* mov word ds:[0x584E], 0x1 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_000139:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000145;  /* jne 0x0145 */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x0)); /* mov word ds:[0x584E], 0x0 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_000145:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_logic16(cpu, cpu->ax & 0x1);       /* test ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000157;  /* jne 0x0157 */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x4)); /* mov word ds:[0x584E], 0x4 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_000157:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBFBA)); /* mov al, byte ds:[0xBFBA] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     flags_logic16(cpu, cpu->ax & 0x2);       /* test ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000169;  /* jne 0x0169 */
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0x6)); /* mov word ds:[0x584E], 0x6 */
//     goto L_fn_1BA8F_00016F;                  /* jmp 0x016F */
// L_fn_1BA8F_000169:;
//     mem_write16(cpu, cpu->ds, 0x584E, (uint16_t)(0xFFFF)); /* mov word ds:[0x584E], 0xFFFF */
// L_fn_1BA8F_00016F:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0xFFFF); /* cmp word ds:[0x584E], 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000179;  /* jne 0x0179 */
//     goto L_fn_1BA8F_000269;                  /* jmp 0x0269 */
// L_fn_1BA8F_000179:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D3)); /* mov ax, word ds:[0x91D3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x91D1)); /* mov dx, word ds:[0x91D1] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x57C)); /* add dx, 0x57C */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0x6); /* cmp word ds:[0x584E], 0x6 */
//     if (cc_ge(cpu)) goto L_fn_1BA8F_0001D1;  /* jge 0x01D1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov bx, word ds:[0x584E] */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x589C))); /* mov ax, word ds:[bx+0x589C] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov bx, word ds:[0x584E] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x58A0)))); /* add ax, word ds:[bx+0x58A0] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x89], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x584E), 0x3); /* cmp word ds:[0x584E], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_1BA8F_0001C0;  /* jge 0x01C0 */
//     cpu->ax = (uint16_t)(0x5A);              /* mov ax, 0x5A */
//     goto L_fn_1BA8F_0001C3;                  /* jmp 0x01C3 */
// L_fn_1BA8F_0001C0:;
//     cpu->ax = (uint16_t)(0x9E);              /* mov ax, 0x9E */
// L_fn_1BA8F_0001C3:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0x1)); /* mov byte es:[bx+0xCD], 0x1 */
//     goto L_fn_1BA8F_0001E6;                  /* jmp 0x01E6 */
// L_fn_1BA8F_0001D1:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), (uint16_t)(0xC8)); /* mov word es:[bx+0x89], 0xC8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xBE)); /* mov word ss:[bp+-0x4], 0xBE */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), (uint8_t)(0xF)); /* mov byte es:[bx+0xCD], 0xF */
// L_fn_1BA8F_0001E6:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4EA))); /* mov al, byte es:[bx+0x4EA] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x8B], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0xB4); /* cmp word es:[bx+0x89], 0xB4 */
//     if (cc_le(cpu)) goto L_fn_1BA8F_00021A;  /* jle 0x021A */
//     mem_write16(cpu, cpu->ds, 0xB8DB, (uint16_t)(0x0)); /* mov word ds:[0xB8DB], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF85)); /* add ax, 0xFF85 */
//     mem_write16(cpu, cpu->ds, 0xB8DF, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DF], ax */
//     goto L_fn_1BA8F_00022E;                  /* jmp 0x022E */
// L_fn_1BA8F_00021A:;
//     mem_write16(cpu, cpu->ds, 0xB8DB, (uint16_t)(0x1)); /* mov word ds:[0xB8DB], 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89))); /* mov ax, word es:[bx+0x89] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x18)); /* add ax, 0x18 */
//     mem_write16(cpu, cpu->ds, 0xB8DF, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DF], ax */
// L_fn_1BA8F_00022E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B))); /* mov ax, word es:[bx+0x8B] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFE7)); /* add ax, 0xFFE7 */
//     mem_write16(cpu, cpu->ds, 0xB8DD, (uint16_t)(cpu->ax)); /* mov word ds:[0xB8DD], ax */
//     cpu->ax = (uint16_t)(0x60);              /* mov ax, 0x60 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27B39(cpu);                           /* call 27B0:0039 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x584E)); /* mov ax, word ds:[0x584E] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_27C84(cpu);                           /* call 27B0:0184 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA8C6, (uint16_t)(0x1)); /* mov word ds:[0xA8C6], 0x1 */
//     goto L_fn_1BA8F_00026F;                  /* jmp 0x026F */
// L_fn_1BA8F_000269:;
//     mem_write16(cpu, cpu->ds, 0xA8C6, (uint16_t)(0x0)); /* mov word ds:[0xA8C6], 0x0 */
// L_fn_1BA8F_00026F:;
//     mem_write8(cpu, cpu->ds, 0x584C, (uint8_t)(0x0)); /* mov byte ds:[0x584C], 0x0 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0x0); /* cmp byte ds:[0x3DF2], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1BA8F_000283;   /* je 0x0283 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_1BA8F_000283:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_01D09(cpu);                           /* call 0000:1D09 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x10], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12)); /* lea ax, word ss:[bp+-0x12] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_037A4(cpu);                           /* call 0000:37A4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     mem_write8(cpu, cpu->ds, 0x584D, (uint8_t)(0x0)); /* mov byte ds:[0x584D], 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x16] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x9); /* cmp word es:[bx+0x4], 0x9 */
//     if (cc_l(cpu)) goto L_fn_1BA8F_0002C8;   /* jl 0x02C8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 0x14); /* cmp word es:[bx+0x4], 0x14 */
//     if (cc_g(cpu)) goto L_fn_1BA8F_0002C8;   /* jg 0x02C8 */
//     mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x0)); /* mov word ds:[0x5848], 0x0 */
//     goto L_fn_1BA8F_0002CE;                  /* jmp 0x02CE */
// L_fn_1BA8F_0002C8:;
//     mem_write16(cpu, cpu->ds, 0x5848, (uint16_t)(0x1)); /* mov word ds:[0x5848], 0x1 */
// L_fn_1BA8F_0002CE:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5848), 0x0); /* cmp word ds:[0x5848], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1BA8F_000301;  /* jne 0x0301 */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB90B);            /* mov ax, 0xB90B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9B52);            /* mov ax, 0x9B52 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB90B);            /* mov ax, 0xB90B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x9B4F);            /* mov ax, 0x9B4F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_1BA8F_000301:;
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1B5D);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1CB77(cpu);                           /* call 0x10E8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

/* The compiler's stack check: when the limit at ds:[DG_STACK_LIM] is not
 * above SP, call fn_031FF with a far frame of (cs, 0xFFFF), as the lift
 * does. The compare's flags stay in cpu->flags. */
static void stack_check(CPU *cpu, uint16_t cs)
{
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, cs);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }
}

#define DG_REPORT_TYPE  0x584E    /* word: message type or 0xFFFF */
#define DG_DAYTIME      0x5848    /* word: 0 by day (9..20 h), 1 at night */
#define TYPE6_PANEL_X   0xC8      /* x of the type-6 panel (200; not a screen size) */

static uint16_t local16(CPU *cpu, uint16_t neg)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg));
}

static void set_local16(CPU *cpu, uint16_t neg, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v);
}

/* inc word ss:[bp-neg], CF kept. */
static void inc_local16(CPU *cpu, uint16_t neg)
{
    set_local16(cpu, neg, inc16(cpu, local16(cpu, neg)));
}

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_1B5D);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

/* push cs / call near. */
static void near_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_1B5D);
    push16(cpu, 0xFFFF);
    fn(cpu);
}

static void imul_ax(CPU *cpu, uint16_t by)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)by;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? (FLAG_CF | FLAG_OF) : 0));
}

static uint16_t sar16_1(CPU *cpu, uint16_t value)
{
    int16_t v = (int16_t)value;
    int16_t r = (int16_t)(v >> 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0));
    flags_shift16(cpu, (uint16_t)r);
    return (uint16_t)r;
}

/* les bx, [bp-0xE]: the panel. */
static void les_panel(CPU *cpu)
{
    cpu->bx = local16(cpu, 0xE);
    cpu->es = local16(cpu, 0xC);
}

static void set_type(CPU *cpu, uint16_t t) { mem_write16(cpu, cpu->ds, DG_REPORT_TYPE, t); }

/* Step 4: message type. */
static void pick_type(CPU *cpu)
{
    mem_write16(cpu, cpu->ds, DG_REPORT_TYPE, 0xFFFF);
    flags_cmp16(cpu, dsw(cpu, 0x6FAE), 0xFFFF);
    if (dsw(cpu, 0x6FAE) == 0xFFFF) { set_type(cpu, 3); return; }
    flags_cmp16(cpu, local16(cpu, 0x6), 0);
    if (local16(cpu, 0x6) == 0) { set_type(cpu, 5); return; }
    flags_cmp16(cpu, local16(cpu, 0xA), 0);
    if (local16(cpu, 0xA) == 0) { set_type(cpu, 2); return; }
    flags_cmp16(cpu, local16(cpu, 0x8), 0);
    if (local16(cpu, 0x8) == 0) { set_type(cpu, 1); return; }
    flags_logic16(cpu, cpu->di);
    if (cpu->di == 0) { set_type(cpu, 0); return; }
    cpu->al = mem_read8(cpu, cpu->ds, 0xBFBA);
    cpu->ah = 0;
    flags_logic16(cpu, cpu->ax & 1);
    if ((cpu->ax & 1) == 0) { set_type(cpu, 4); return; }
    cpu->al = mem_read8(cpu, cpu->ds, 0xBFBA);
    cpu->ah = 0;
    flags_logic16(cpu, cpu->ax & 2);
    if ((cpu->ax & 2) == 0) { set_type(cpu, 6); return; }
    set_type(cpu, 0xFFFF);
}

/* Step 5: place the panel and start the clip. */
static void place_panel(CPU *cpu)
{
    cpu->ax = dsw(cpu, 0x91D3);
    cpu->dx = flags_add16(cpu, dsw(cpu, 0x91D1), 0x57C);
    set_local16(cpu, 0xC, cpu->ax);
    set_local16(cpu, 0xE, cpu->dx);
    flags_cmp16(cpu, dsw(cpu, DG_REPORT_TYPE), 6);
    if (!cc_ge(cpu)) {
        cpu->bx = dsw(cpu, DG_REPORT_TYPE);
        cpu->cl = 4;
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
        cpu->ax = dsw(cpu, (uint16_t)(cpu->bx + 0x589C));
        cpu->bx = dsw(cpu, DG_REPORT_TYPE);
        cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
        cpu->ax = flags_add16(cpu, cpu->ax, dsw(cpu, (uint16_t)(cpu->bx + 0x58A0)));
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;  /* cwd */
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
        cpu->ax = sar16_1(cpu, cpu->ax);
        les_panel(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), cpu->ax);
        flags_cmp16(cpu, dsw(cpu, DG_REPORT_TYPE), 3);
        cpu->ax = cc_ge(cpu) ? 0x9E : 0x5A;
        set_local16(cpu, 0x4, cpu->ax);
        les_panel(cpu);
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), 1);
    } else {
        les_panel(cpu);
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89), TYPE6_PANEL_X);
        set_local16(cpu, 0x4, 0xBE);
        mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0xCD), 0xF);
    }
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->es = dsw(cpu, DG_FONT + 2);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4EA));
    cpu->ah = 0;
    cpu->dx = flags_sub16(cpu, local16(cpu, 0x4), cpu->ax);
    les_panel(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B), cpu->dx);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0xB4);
    if (!cc_le(cpu)) {
        mem_write16(cpu, cpu->ds, 0xB8DB, 0);
        cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0xFF85);
        mem_write16(cpu, cpu->ds, 0xB8DF, cpu->ax);
    } else {
        mem_write16(cpu, cpu->ds, 0xB8DB, 1);
        les_panel(cpu);
        cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x89)), 0x18);
        mem_write16(cpu, cpu->ds, 0xB8DF, cpu->ax);
    }
    les_panel(cpu);
    cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8B)), 0xFFE7);
    mem_write16(cpu, cpu->ds, 0xB8DD, cpu->ax);
    cpu->ax = 0x60;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_27B39, 2);
    { extern int tutorial_mall_bubble_text(CPU *cpu);
      if (!tutorial_mall_bubble_text(cpu)) {
        cpu->ax = flags_add16(cpu, dsw(cpu, DG_REPORT_TYPE), 8);
        push16(cpu, cpu->ax);
        far_call(cpu, fn_195ED, 2);
      }
    }
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_27C84, 4);
}

/* fn_04FB8(ds:dst, ds:0xB90B, 3) */
static void copy_palette_entry(CPU *cpu, uint16_t dst)
{
    cpu->ax = 3;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = 0xB90B;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = dst;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_04FB8, 0xA);
}

static void finish(CPU *cpu)
{
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void start_day_report(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("start_day_report");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x16);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_1B5D);

    /* 1. */
    flags_cmp16(cpu, dsw(cpu, 0xBA96), 0xFFFF);
    if (dsw(cpu, 0xBA96) == 0xFFFF) {
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        push16(cpu, cpu->ax);
        cpu->ax = 0xB;
        push16(cpu, cpu->ax);
        far_call(cpu, fn_0BF31, 4);
    }
    mem_write16(cpu, cpu->ds, 0x3C69, 1);
    cpu->ax = SCREEN_STRIDE;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0B099, 2);

    /* 2. */
    flags_cmp16(cpu, dsw(cpu, 0x6FAE), 0xFFFF);
    if (dsw(cpu, 0x6FAE) != 0xFFFF) {
        set_local16(cpu, 0x2, 1);
    } else {
        flags_cmp16(cpu, dsw(cpu, 0xBA96), 0xFFFF);
        set_local16(cpu, 0x2, dsw(cpu, 0xBA96) != 0xFFFF ? 1 : 0);
    }
    cpu->si = 0;
    flags_logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, dsw(cpu, 0x589A));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        flags_cmp16(cpu, cpu->si, 3);
        if (cpu->si != 3) {
            flags_cmp16(cpu, cpu->si, 4);
            if (cpu->si != 4) {
                cpu->ax = cpu->si;
                cpu->dx = 0xA;
                imul_ax(cpu, cpu->dx);
                cpu->dx = local16(cpu, 0x2);
                cpu->bx = cpu->ax;
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5866), cpu->dx);
            }
        }
        cpu->si = inc16(cpu, cpu->si);
    }
    { extern void tutorial_on_mall_locks(CPU *cpu); tutorial_on_mall_locks(cpu); }
    near_call(cpu, fn_1CA93);
    flags_cmp16(cpu, local16(cpu, 0x2), 0);
    if (local16(cpu, 0x2) != 0)
        mem_write16(cpu, cpu->ds, 0xA8C8, 1);

    /* 3. */
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    set_local16(cpu, 0x8, cpu->ax);
    set_local16(cpu, 0x6, cpu->ax);
    cpu->si = 0;
    flags_logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0xA);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->ax = cpu->si;
        cpu->dx = 0x14;
        imul_ax(cpu, cpu->dx);
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x438E)), 0xFFFF);
        if (!cc_le(cpu))
            inc_local16(cpu, 0x6);
        cpu->ax = cpu->si;
        cpu->dx = 0x14;
        imul_ax(cpu, cpu->dx);
        cpu->bx = cpu->ax;
        flags_cmp16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x4392)), 0xFFFF);
        if (dsw(cpu, (uint16_t)(cpu->bx + 0x4392)) != 0xFFFF)
            inc_local16(cpu, 0x8);
        cpu->si = inc16(cpu, cpu->si);
    }
    cpu->di = 0;
    flags_logic16(cpu, 0);
    cpu->si = 0;
    flags_logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, 3);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->bx = shl16(cpu, cpu->si, 1);
        cpu->di = flags_add16(cpu, cpu->di, dsw(cpu, (uint16_t)(cpu->bx + 0x6F94)));
        cpu->bx = shl16(cpu, cpu->si, 1);
        cpu->di = flags_add16(cpu, cpu->di, dsw(cpu, (uint16_t)(cpu->bx + 0x6F9A)));
        cpu->si = inc16(cpu, cpu->si);
    }
    set_local16(cpu, 0xA, 0);
    cpu->si = 0;
    flags_logic16(cpu, 0);
    for (;;) {
        flags_cmp16(cpu, cpu->si, dsw(cpu, 0x5E63));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->bx = shl16(cpu, cpu->si, 1);
        cpu->ax = dsw(cpu, (uint16_t)(cpu->bx + 0x6F88));
        set_local16(cpu, 0xA, flags_add16(cpu, local16(cpu, 0xA), cpu->ax));
        cpu->si = inc16(cpu, cpu->si);
    }

    /* 4 and 5. */
    pick_type(cpu);
    { extern void tutorial_on_mall_report(CPU *cpu); tutorial_on_mall_report(cpu); }
    flags_cmp16(cpu, dsw(cpu, DG_REPORT_TYPE), 0xFFFF);
    if (dsw(cpu, DG_REPORT_TYPE) != 0xFFFF) {
        place_panel(cpu);
        mem_write16(cpu, cpu->ds, 0xA8C6, 1);
    } else {
        mem_write16(cpu, cpu->ds, 0xA8C6, 0);
    }

    /* 6. */
    mem_write8(cpu, cpu->ds, 0x584C, 0);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3DF2), 0);
    if (mem_read8(cpu, cpu->ds, 0x3DF2) != 0) {
        finish(cpu);
        return;
    }

    /* 7. Day or night from the clock. */
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->dx = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    far_call(cpu, fn_01D09, 4);
    set_local16(cpu, 0x10, cpu->dx);
    set_local16(cpu, 0x12, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp - 0x12);
    push16(cpu, cpu->ax);
    far_call(cpu, fn_037A4, 4);
    set_local16(cpu, 0x14, cpu->dx);
    set_local16(cpu, 0x16, cpu->ax);
    mem_write8(cpu, cpu->ds, 0x584D, 0);
    cpu->bx = local16(cpu, 0x16);
    cpu->es = local16(cpu, 0x14);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4)), 9);
    if (cc_l(cpu)) {
        mem_write16(cpu, cpu->ds, DG_DAYTIME, 1);
    } else {
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4)), 0x14);
        mem_write16(cpu, cpu->ds, DG_DAYTIME, cc_g(cpu) ? 1 : 0);
    }
    flags_cmp16(cpu, dsw(cpu, DG_DAYTIME), 0);
    if (dsw(cpu, DG_DAYTIME) == 0) {
        copy_palette_entry(cpu, 0x9B52);
        copy_palette_entry(cpu, 0x9B4F);
    }

    /* 8. */
    far_call(cpu, fn_0F5C8, 0);
    near_call(cpu, fn_1CB77);
    finish(cpu);
}

void fn_1BA8F(CPU *cpu) { start_day_report(cpu); }
