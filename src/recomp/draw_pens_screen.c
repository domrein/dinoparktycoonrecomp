/*
 * draw_pens_screen.c - cleaned body of fn_17257 (linear 0x17257).
 *
 * Far, entry 13C5:36A7. SI and DI are saved. Draws the pens screen.
 *
 *   - starts the screen, sets the plane stride to WORLD_STRIDE (0x280)
 *     and clears the background;
 *   - averages the ds:[0x444C] pen values at ds:[pen*0x14+0x438E] into
 *     ds:[0x4528] (divided by 10, clamped to >= 0);
 *   - if ds:[0x4528] > 0, draws three "pens.pic" (ds:0x5601) pieces;
 *   - if ds:[0x6FA8] is set, draws its piece; draws the piece for
 *     ds:[0xBF9F] > 4 or not;
 *   - for each pen slot byte ds:[0x444E+i]: if the high nibble is set,
 *     nibble 1 draws the ds:[0x6FAA] piece and nibble 2 the ds:[0x6FA6]
 *     piece (levels clamped to 3); then, if the pen's +0xA is > -1
 *     (signed), draws the pen piece;
 *   - draws the ds:[0x6FAC] piece (clamped to 3) and two pieces for
 *     ds:[0x4528];
 *   - if ds:[0xBFB7] >= 1, loads "pens.act" (ds:0x560A) and draws four
 *     sprites;
 *   - if ds:[0xBFB7] >= 2, builds a name from ds:0x5613, and for each pen
 *     draws the dinosaur sprite centred on its slot position, with
 *     adjustments for kinds 3 and 7;
 *   - if ds:[0xBFB7] is 3..5, draws its piece;
 *   - calls fn_17751, draws each of the 10 slots whose ds:[i*0x14+0x4390]
 *     is set with fn_176EC, then restores the stride SCREEN_STRIDE and
 *     sets the clip to the full screen (SCREEN_RIGHT, SCREEN_BOTTOM).
 *
 * Widescreen: the strides and the full-screen clip use the SCREEN_*
 * macros.
 *
 * The name draw_pens_screen is inferred from behavior. fn_17257 is a
 * one-line shim.
 *
 * src/recomp/fn_17257_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_17257(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_17257");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_17257_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_17257_000013:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C4EE(cpu);                           /* call 0B29:125E */
//     cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17118(cpu);                           /* call 0xFEC1 */
//     mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(0x0)); /* mov word ds:[0x4528], 0x0 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_17257_000044;                  /* jmp 0x0044 */
// L_fn_17257_000032:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
//     mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x4528), cpu->ax))); /* add word ds:[0x4528], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_17257_000044:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17257_000032;   /* jl 0x0032 */
//     cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0051; recomp_div0("idiv16"); } } /* idiv bx */
//     mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(cpu->ax)); /* mov word ds:[0x4528], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4528), 0x0); /* cmp word ds:[0x4528], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_17257_000063;  /* jge 0x0063 */
//     mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(0x0)); /* mov word ds:[0x4528], 0x0 */
// L_fn_17257_000063:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4528), 0x0); /* cmp word ds:[0x4528], 0x0 */
//     if (cc_le(cpu)) goto L_fn_17257_0000CB;  /* jle 0x00CB */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xE3);              /* mov ax, 0xE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* push word ds:[bx+0x5480] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* mov ax, word ds:[bx+0x5480] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x15B);             /* mov ax, 0x15B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* mov ax, word ds:[bx+0x5480] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_17257_0000CB:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA8), 0x0); /* cmp word ds:[0x6FA8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17257_000102;   /* je 0x0102 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov bx, word ds:[0x6FA8] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(0x54D2);            /* mov ax, 0x54D2 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx)); /* push word ds:[bx] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov bx, word ds:[0x6FA8] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54D2))); /* push word ds:[bx+0x54D2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x38)); /* add ax, 0x38 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_17257_000102:;
//     cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x15B);             /* mov ax, 0x15B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
//     if (cc_le(cpu)) goto L_fn_17257_000116;  /* jle 0x0116 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_17257_000118;                  /* jmp 0x0118 */
// L_fn_17257_000116:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
// L_fn_17257_000118:;
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x31)); /* add ax, 0x31 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x12], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x444E)); /* mov word ss:[bp+-0x14], 0x444E */
//     goto L_fn_17257_000221;                  /* jmp 0x0221 */
// L_fn_17257_000136:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x14) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x14] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_logic16(cpu, cpu->si & 0xF0);      /* test si, 0xF0 */
//     if (cc_ne(cpu)) goto L_fn_17257_000149;  /* jne 0x0149 */
//     goto L_fn_17257_0001E1;                  /* jmp 0x01E1 */
// L_fn_17257_000149:;
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_17257_00015A;   /* je 0x015A */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_17257_00019D;   /* je 0x019D */
//     goto L_fn_17257_0001DE;                  /* jmp 0x01DE */
// L_fn_17257_00015A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x0); /* cmp word ds:[0x6FAA], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17257_0001DE;   /* je 0x01DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x3); /* cmp word ds:[0x6FAA], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_17257_00016D;  /* jge 0x016D */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAA)); /* mov ax, word ds:[0x6FAA] */
//     goto L_fn_17257_000170;                  /* jmp 0x0170 */
// L_fn_17257_00016D:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
// L_fn_17257_000170:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54FC))); /* push word ds:[bx+0x54FC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54FA))); /* push word ds:[bx+0x54FA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3C)); /* add ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17257_0001DE;                  /* jmp 0x01DE */
//     goto L_fn_17257_0001DE;                  /* jmp 0x01DE */
// L_fn_17257_00019D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17257_0001DE;   /* je 0x01DE */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x3); /* cmp word ds:[0x6FA6], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_17257_0001B0;  /* jge 0x01B0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA6)); /* mov ax, word ds:[0x6FA6] */
//     goto L_fn_17257_0001B3;                  /* jmp 0x01B3 */
// L_fn_17257_0001B0:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
// L_fn_17257_0001B3:;
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54F0))); /* push word ds:[bx+0x54F0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54EE))); /* push word ds:[bx+0x54EE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x33)); /* add ax, 0x33 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     goto L_fn_17257_0001DE;                  /* jmp 0x01DE */
// L_fn_17257_0001DE:;
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
// L_fn_17257_0001E1:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
//     if (cc_le(cpu)) goto L_fn_17257_00021D;  /* jle 0x021D */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov bx, word es:[bx+0xA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x547C))); /* mov ax, word ds:[bx+0x547C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_17257_00021D:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x14] */
// L_fn_17257_000221:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
//     if (cc_ge(cpu)) goto L_fn_17257_00022A;  /* jge 0x022A */
//     RECOMP_TICK(cpu);
//     goto L_fn_17257_000136;                  /* jmp 0x0136 */
// L_fn_17257_00022A:;
//     cpu->ax = (uint16_t)(0x87);              /* mov ax, 0x87 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x227);             /* mov ax, 0x227 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
//     if (cc_ge(cpu)) goto L_fn_17257_00023E;  /* jge 0x023E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAC)); /* mov ax, word ds:[0x6FAC] */
//     goto L_fn_17257_000241;                  /* jmp 0x0241 */
// L_fn_17257_00023E:;
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
// L_fn_17257_000241:;
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3F)); /* add ax, 0x3F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54CC))); /* push word ds:[bx+0x54CC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54CA))); /* push word ds:[bx+0x54CA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2B)); /* add ax, 0x2B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54C0))); /* push word ds:[bx+0x54C0] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54BE))); /* push word ds:[bx+0x54BE] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x1); /* cmp word ds:[0xBFB7], 0x1 */
//     if (cc_l(cpu)) goto L_fn_17257_000300;   /* jl 0x0300 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x560A);            /* mov ax, 0x560A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E281(cpu);                           /* call 0D88:0A01 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_17257_0002ED;                  /* jmp 0x02ED */
// L_fn_17257_0002C6:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54B0))); /* push word ds:[bx+0x54B0] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54AE))); /* push word ds:[bx+0x54AE] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10606(cpu);                           /* call 0F0B:1556 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_17257_0002ED:;
//     flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17257_0002C6;   /* jl 0x02C6 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1D))); /* push word ss:[bp+-0x1D] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1F))); /* push word ss:[bp+-0x1F] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F28C(cpu);                           /* call 2EE1:047C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_17257_000300:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x2); /* cmp word ds:[0xBFB7], 0x2 */
//     if (cc_ge(cpu)) goto L_fn_17257_00030A;  /* jge 0x030A */
//     goto L_fn_17257_000404;                  /* jmp 0x0404 */
// L_fn_17257_00030A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFA1)); /* mov ax, word ds:[0xBFA1] */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0311; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5613);            /* mov ax, 0x5613 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x12], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(0x444E)); /* mov word ss:[bp+-0x14], 0x444E */
//     goto L_fn_17257_0003EE;                  /* jmp 0x03EE */
// L_fn_17257_000343:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x14) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x14] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x405D))); /* mov ax, word ds:[bx+-0x405D] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5486)); /* add ax, 0x5486 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* mov ax, word ss:[bp+-0x1A] */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov dx, word ds:[0x97FB] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov es, word ss:[bp+-0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x3); /* cmp word ss:[bp+-0x1A], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_17257_0003C3;  /* jne 0x03C3 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFA1)); /* mov ax, word ds:[0xBFA1] */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x03B7; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), cpu->ax))); /* add word ss:[bp+-0x18], ax */
//     goto L_fn_17257_0003D2;                  /* jmp 0x03D2 */
// L_fn_17257_0003C3:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x7); /* cmp word ss:[bp+-0x1A], 0x7 */
//     if (cc_ne(cpu)) goto L_fn_17257_0003D2;  /* jne 0x03D2 */
//     flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_17257_0003D2;  /* jne 0x03D2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 0x5))); /* add word ss:[bp+-0x18], 0x5 */
// L_fn_17257_0003D2:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* push word ss:[bp+-0x18] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* push word ss:[bp+-0x16] */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A))); /* push word ss:[bp+-0x1A] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x14] */
// L_fn_17257_0003EE:;
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
//     if (cc_ge(cpu)) goto L_fn_17257_0003F7;  /* jge 0x03F7 */
//     RECOMP_TICK(cpu);
//     goto L_fn_17257_000343;                  /* jmp 0x0343 */
// L_fn_17257_0003F7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_17257_000404:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x3); /* cmp word ds:[0xBFB7], 0x3 */
//     if (cc_l(cpu)) goto L_fn_17257_000442;   /* jl 0x0442 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x5); /* cmp word ds:[0xBFB7], 0x5 */
//     if (cc_g(cpu)) goto L_fn_17257_000442;   /* jg 0x0442 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov bx, word ds:[0xBFB7] */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     cpu->ax = (uint16_t)(0x54D6);            /* mov ax, 0x54D6 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx)); /* push word ds:[bx] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov bx, word ds:[0xBFB7] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54D6))); /* push word ds:[bx+0x54D6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov ax, word ds:[0xBFB7] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2B)); /* add ax, 0x2B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
// L_fn_17257_000442:;
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_17751(cpu);                           /* call 0x04FA */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_17257_000465;                  /* jmp 0x0465 */
// L_fn_17257_00044B:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
//     if (cc_e(cpu)) goto L_fn_17257_000464;   /* je 0x0464 */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_13C5);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_176EC(cpu);                           /* call 0x0495 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_17257_000464:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_17257_000465:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_17257_00044B;   /* jl 0x044B */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1E1(cpu);                           /* call 0B29:0F51 */
//     cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10032(cpu);                           /* call 0F0B:0F82 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void draw_pens_screen(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_17257");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x48)); /* sub sp, 0x48 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_13C5);
    far_call(cpu, SEG_13C5, fn_0C4EE); /* call 0B29:125E */
    cpu->ax = (uint16_t)(WORLD_STRIDE);             /* mov ax, 0x280 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0B099); /* call 091D:1EC9 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    far_call(cpu, SEG_13C5, fn_17118); /* push cs / call near 0xFEC1 */
    mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(0x0)); /* mov word ds:[0x4528], 0x0 */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp si, word ds:[0x444C] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E))); /* mov ax, word ds:[bx+0x438E] */
        mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x4528), cpu->ax))); /* add word ds:[0x4528], ax */
        { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    cpu->bx = (uint16_t)(0xA);               /* mov bx, 0xA */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0051; recomp_div0("idiv16"); } } /* idiv bx */
    mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(cpu->ax)); /* mov word ds:[0x4528], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4528), 0x0); /* cmp word ds:[0x4528], 0x0 */
    if (!cc_ge(cpu))
    mem_write16(cpu, cpu->ds, 0x4528, (uint16_t)(0x0)); /* mov word ds:[0x4528], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x4528), 0x0); /* cmp word ds:[0x4528], 0x0 */
    if (!cc_le(cpu)) {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xE3);              /* mov ax, 0xE3 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* push word ds:[bx+0x5480] */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* mov ax, word ds:[bx+0x5480] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0x15B);             /* mov ax, 0x15B */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
        { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5480))); /* mov ax, word ds:[bx+0x5480] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA8), 0x0); /* cmp word ds:[0x6FA8], 0x0 */
    if (!cc_e(cpu)) {
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov bx, word ds:[0x6FA8] */
        cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        cpu->ax = (uint16_t)(0x54D2);            /* mov ax, 0x54D2 */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
        push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx)); /* push word ds:[bx] */
        cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov bx, word ds:[0x6FA8] */
        { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
        push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54D2))); /* push word ds:[bx+0x54D2] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA8)); /* mov ax, word ds:[0x6FA8] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x38)); /* add ax, 0x38 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
    }
    cpu->ax = (uint16_t)(0x86);              /* mov ax, 0x86 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x15B);             /* mov ax, 0x15B */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBF9F), 0x4); /* cmp word ds:[0xBF9F], 0x4 */
    if (!cc_le(cpu))
        cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    else
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x31)); /* add ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    set_bp16(cpu, -0x12, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x12], ds */
    set_bp16(cpu, -0x14, (uint16_t)(0x444E)); /* mov word ss:[bp+-0x14], 0x444E */
    /* Draw each pen slot */
    for (;;) {
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);
        { uint16_t _o = bp16(cpu, -0x14); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x14) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x14] */
        cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
        cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
        cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
        flags_logic16(cpu, cpu->si & 0xF0);      /* test si, 0xF0 */
        if (cc_ne(cpu)) {
            cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
            { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, cl */
            flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
            switch (cpu->ax) {
            case 1:
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x0); /* cmp word ds:[0x6FAA], 0x0 */
                if (!cc_e(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAA), 0x3); /* cmp word ds:[0x6FAA], 0x3 */
                    if (!cc_ge(cpu))
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAA)); /* mov ax, word ds:[0x6FAA] */
                    else
                        cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                    set_bp16(cpu, -0xE, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
                    cpu->bx = (uint16_t)(bp16(cpu, -0xE)); /* mov bx, word ss:[bp+-0xE] */
                    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54FC))); /* push word ds:[bx+0x54FC] */
                    cpu->bx = (uint16_t)(bp16(cpu, -0xE)); /* mov bx, word ss:[bp+-0xE] */
                    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54FA))); /* push word ds:[bx+0x54FA] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3C)); /* add ax, 0x3C */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
                    pop_args(cpu, 0xA); /* add sp, 0xA */
                }
                break;
            case 2:
                flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x0); /* cmp word ds:[0x6FA6], 0x0 */
                if (!cc_e(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FA6), 0x3); /* cmp word ds:[0x6FA6], 0x3 */
                    if (!cc_ge(cpu))
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FA6)); /* mov ax, word ds:[0x6FA6] */
                    else
                        cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                    set_bp16(cpu, -0x10, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
                    cpu->bx = (uint16_t)(bp16(cpu, -0x10)); /* mov bx, word ss:[bp+-0x10] */
                    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54F0))); /* push word ds:[bx+0x54F0] */
                    cpu->bx = (uint16_t)(bp16(cpu, -0x10)); /* mov bx, word ss:[bp+-0x10] */
                    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
                    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54EE))); /* push word ds:[bx+0x54EE] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x33)); /* add ax, 0x33 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->ds);                    /* push ds */
                    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
                    pop_args(cpu, 0xA); /* add sp, 0xA */
                }
                break;
            default:
                break;
            }
            { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
        }
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4384)); /* add ax, 0x4384 */
        set_bp16(cpu, -0x2, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
        set_bp16(cpu, -0x4, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
        { uint16_t _o = bp16(cpu, -0x4); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
        flags_cmp16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0xFFFF); /* cmp word es:[bx+0xA], 0xFFFF */
        if (!cc_le(cpu)) {
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov bx, word es:[bx+0xA] */
            { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x547C))); /* mov ax, word ds:[bx+0x547C] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
        }
        { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
        { int _cf = cf(cpu); set_bp16(cpu, -0x14, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x14), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x14] */
    }
    cpu->ax = (uint16_t)(0x87);              /* mov ax, 0x87 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x227);             /* mov ax, 0x227 */
    push16(cpu, cpu->ax);                    /* push ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6FAC), 0x3); /* cmp word ds:[0x6FAC], 0x3 */
    if (!cc_ge(cpu))
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FAC)); /* mov ax, word ds:[0x6FAC] */
    else
        cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3F)); /* add ax, 0x3F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54CC))); /* push word ds:[bx+0x54CC] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54CA))); /* push word ds:[bx+0x54CA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2B)); /* add ax, 0x2B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54C0))); /* push word ds:[bx+0x54C0] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov bx, word ds:[0x4528] */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54BE))); /* push word ds:[bx+0x54BE] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4528)); /* mov ax, word ds:[0x4528] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x1); /* cmp word ds:[0xBFB7], 0x1 */
    if (!cc_l(cpu)) {
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x560A);            /* mov ax, 0x560A */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0E281); /* call 0D88:0A01 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
        for (;;) {
            flags_cmp16(cpu, cpu->si, 0x4);          /* cmp si, 0x4 */
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54B0))); /* push word ds:[bx+0x54B0] */
            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
            { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54AE))); /* push word ds:[bx+0x54AE] */
            cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ss);                    /* push ss */
            cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34)); /* lea ax, word ss:[bp+-0x34] */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_13C5, fn_10606); /* call 0F0B:1556 */
            pop_args(cpu, 0xC); /* add sp, 0xC */
            { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
        }
        push16(cpu, bp16(cpu, -0x1D)); /* push word ss:[bp+-0x1D] */
        push16(cpu, bp16(cpu, -0x1F)); /* push word ss:[bp+-0x1F] */
        far_call(cpu, SEG_13C5, fn_2F28C); /* call 2EE1:047C */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x2); /* cmp word ds:[0xBFB7], 0x2 */
    if (cc_ge(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFA1)); /* mov ax, word ds:[0xBFA1] */
        cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x0311; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x5613);            /* mov ax, 0x5613 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_05BE8); /* call 0000:5BE8 */
        pop_args(cpu, 0xA); /* add sp, 0xA */
        push16(cpu, cpu->ss);                    /* push ss */
        cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48)); /* lea ax, word ss:[bp+-0x48] */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0D885); /* call 0D88:0005 */
        pop_args(cpu, 0x4); /* add sp, 0x4 */
        { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
        set_bp16(cpu, -0x12, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x12], ds */
        set_bp16(cpu, -0x14, (uint16_t)(0x444E)); /* mov word ss:[bp+-0x14], 0x444E */
        for (;;) {
    flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0x444C)); /* cmp di, word ds:[0x444C] */
            if (cc_ge(cpu))
                break;
            RECOMP_TICK(cpu);
            { uint16_t _o = bp16(cpu, -0x14); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x14) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x14] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
            cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
            { uint16_t _r = cpu->ax & 0xF; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xF */
            cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
            cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
            { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x405D))); /* mov ax, word ds:[bx+-0x405D] */
            set_bp16(cpu, -0x1A, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
            cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5486)); /* add ax, 0x5486 */
            set_bp16(cpu, -0xA, (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
            set_bp16(cpu, -0xC, (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
            cpu->ax = (uint16_t)(bp16(cpu, -0x1A)); /* mov ax, word ss:[bp+-0x1A] */
            cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
            { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov dx, word ds:[0x97FB] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            set_bp16(cpu, -0x6, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
            set_bp16(cpu, -0x8, (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x8], bx */
            cpu->es = (uint16_t)(bp16(cpu, -0x6)); /* mov es, word ss:[bp+-0x6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
            { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
            { uint16_t _o = bp16(cpu, -0xC); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
            cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
            set_bp16(cpu, -0x16, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x16], dx */
            { uint16_t _o = bp16(cpu, -0x8); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
            cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
            { uint16_t _o = bp16(cpu, -0xC); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov dx, word es:[bx+0x2] */
            cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
            set_bp16(cpu, -0x18, (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x18], dx */
            flags_cmp16(cpu, bp16(cpu, -0x1A), 0x3); /* cmp word ss:[bp+-0x1A], 0x3 */
            if (cc_e(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFA1)); /* mov ax, word ds:[0xBFA1] */
                cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_13C5; cpu->ip = 0x03B7; recomp_div0("idiv16"); } } /* idiv bx */
                cpu->dx = (uint16_t)(0x7);               /* mov dx, 0x7 */
                { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
                set_bp16(cpu, -0x18, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x18), cpu->ax))); /* add word ss:[bp+-0x18], ax */
            } else {
                flags_cmp16(cpu, bp16(cpu, -0x1A), 0x7); /* cmp word ss:[bp+-0x1A], 0x7 */
                if (cc_e(cpu)) {
    flags_cmp16(cpu, cpu->di, 0x2);          /* cmp di, 0x2 */
                    if (cc_e(cpu))
                        set_bp16(cpu, -0x18, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x18), 0x5))); /* add word ss:[bp+-0x18], 0x5 */
                }
            }
            { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, bp16(cpu, -0x18)); /* push word ss:[bp+-0x18] */
            push16(cpu, bp16(cpu, -0x16)); /* push word ss:[bp+-0x16] */
            cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, bp16(cpu, -0x1A)); /* push word ss:[bp+-0x1A] */
            far_call(cpu, SEG_13C5, fn_10224); /* call 0F0B:1174 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
            { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
            { int _cf = cf(cpu); set_bp16(cpu, -0x14, (uint16_t)(flags_add16(cpu, bp16(cpu, -0x14), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x14] */
        }
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_13C5, fn_0E659); /* call 0D88:0DD9 */
        pop_args(cpu, 0x2); /* add sp, 0x2 */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x3); /* cmp word ds:[0xBFB7], 0x3 */
    if (!cc_l(cpu)) {
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBFB7), 0x5); /* cmp word ds:[0xBFB7], 0x5 */
        if (!cc_g(cpu)) {
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov bx, word ds:[0xBFB7] */
            cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
            { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
            cpu->ax = (uint16_t)(0x54D6);            /* mov ax, 0x54D6 */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
            cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
            push16(cpu, mem_read16(cpu, cpu->ds, cpu->bx)); /* push word ds:[bx] */
            cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov bx, word ds:[0xBFB7] */
            { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x54D6))); /* push word ds:[bx+0x54D6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBFB7)); /* mov ax, word ds:[0xBFB7] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2B)); /* add ax, 0x2B */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->ds);                    /* push ds */
            cpu->ax = (uint16_t)(0x5601);            /* mov ax, 0x5601 */
            push16(cpu, cpu->ax);                    /* push ax */
            far_call(cpu, SEG_13C5, fn_0EC68); /* call 0D88:13E8 */
            pop_args(cpu, 0xA); /* add sp, 0xA */
        }
    }
    /* nop */                                /* nop */
    far_call(cpu, SEG_13C5, fn_17751); /* push cs / call near 0x04FA */
    { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
    for (;;) {
    flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
        { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
        cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x4390)), 0x0); /* cmp word ds:[bx+0x4390], 0x0 */
        if (!cc_e(cpu)) {
            push16(cpu, cpu->si);                    /* push si */
            /* nop */                                /* nop */
            far_call(cpu, SEG_13C5, fn_176EC); /* push cs / call near 0x0495 */
            pop_args(cpu, 0x2); /* add sp, 0x2 */
        }
        { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    far_call(cpu, SEG_13C5, fn_0C1E1); /* call 0B29:0F51 */
    cpu->ax = (uint16_t)(SCREEN_STRIDE);             /* mov ax, 0x140 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0B099); /* call 091D:1EC9 */
    pop_args(cpu, 0x2); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(SCREEN_RIGHT);             /* mov ax, 0x13F */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(SCREEN_BOTTOM);              /* mov ax, 0xC7 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_10032); /* call 0F0B:0F82 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_17257(CPU *cpu) { draw_pens_screen(cpu); }
