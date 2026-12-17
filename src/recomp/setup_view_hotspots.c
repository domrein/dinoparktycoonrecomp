/*
 * setup_view_hotspots.c - cleaned body of fn_1DE25 (linear 0x1DE25).
 *
 * Far, no arguments, no frame (only SI saved). Entry 1D0A:0D25. Returns
 * AX = 0.
 *
 * set_plane_stride(0x140) (320, screen width); fn_0BB0B. For each of the
 * ds:[0x5C24] 16-byte records at ds:[0x5A44] and each of the ds:[0x5C26]
 * records at ds:[0x5B04], fn_0B977 gets the record's seven words (+0..+0xC,
 * pushed last word first); for the second table, when word 0 of the
 * 0x14-byte record i at ds:[0x438E] is not 0xFFFE, fn_0BA53(0x1388 + i,
 * 0xFFFF, 0xFFFF, 0) follows.
 *
 * DG_SCROLL == 0: fn_0BCB4(1, 4, 9, 0xFFFF), and fn_0BF31(9, 0) when
 * ds:[0xBA96] is 0xFFFF. Otherwise: fn_0BCB4(1, 4, 2, 0xFFFF); when
 * fn_04F90(ds:0x4384, ds:0xB91C, 0xC8) returns 0 (0xC8 = 200 is a byte
 * count here, not the screen height), fn_0BF31(2, 0); fn_1D591 (push cs /
 * call near); for the 10 slots: ds:[0xBA76 + 2i] = 0xFFFF when record i's
 * word 0 is not 0xFFFE, else 0x34 when ds:[0xB926 + 0x14 i] > 0xFFFE
 * (signed: >= -1), else ds:[0xBA96] + 0x36; then fn_24DF9(0xFFFF,
 * fn_195ED(0x2F) far).
 *
 * Finally ds:[0x3C58] = DG_SCROLL.
 *
 * The name setup_view_hotspots is inferred from behavior (no symbols or debug info).
 * fn_1DE25 is a one-line shim.
 *
 * src/recomp/fn_1DE25_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1DE25(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1DE25");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1DE25_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1DE25_00000C:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DE25_000060;                  /* jmp 0x0060 */
// L_fn_1DE25_000021:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A50))); /* push word ds:[bx+0x5A50] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A4E))); /* push word ds:[bx+0x5A4E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A4C))); /* push word ds:[bx+0x5A4C] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A4A))); /* push word ds:[bx+0x5A4A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A48))); /* push word ds:[bx+0x5A48] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A46))); /* push word ds:[bx+0x5A46] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5A44))); /* push word ds:[bx+0x5A44] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DE25_000060:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5C24)); /* cmp si, word ds:[0x5C24] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DE25_000021;   /* jl 0x0021 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DE25_0000CF;                  /* jmp 0x00CF */
// L_fn_1DE25_00006A:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B10))); /* push word ds:[bx+0x5B10] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0E))); /* push word ds:[bx+0x5B0E] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0C))); /* push word ds:[bx+0x5B0C] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B0A))); /* push word ds:[bx+0x5B0A] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B08))); /* push word ds:[bx+0x5B08] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B06))); /* push word ds:[bx+0x5B06] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5B04))); /* push word ds:[bx+0x5B04] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_e(cpu)) goto L_fn_1DE25_0000CE;   /* je 0x00CE */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1388)); /* add ax, 0x1388 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_1DE25_0000CE:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DE25_0000CF:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x5C26)); /* cmp si, word ds:[0x5C26] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DE25_00006A;   /* jl 0x006A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_1DE25_000113;  /* jne 0x0113 */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBA96), 0xFFFF); /* cmp word ds:[0xBA96], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_1DE25_0000FE;   /* je 0x00FE */
//     goto L_fn_1DE25_0001C4;                  /* jmp 0x01C4 */
// L_fn_1DE25_0000FE:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     goto L_fn_1DE25_0001C4;                  /* jmp 0x01C4 */
//     goto L_fn_1DE25_0001C4;                  /* jmp 0x01C4 */
// L_fn_1DE25_000113:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BCB4(cpu);                           /* call 0B29:0A24 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04F90(cpu);                           /* call 0000:4F90 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_1DE25_000154;  /* jne 0x0154 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_1DE25_000154:;
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1D591(cpu);                           /* call 0xF76C */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_1DE25_0001A5;                  /* jmp 0x01A5 */
// L_fn_1DE25_00015C:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE); /* cmp word ds:[bx+0x438E], 0xFFFE */
//     if (cc_ne(cpu)) goto L_fn_1DE25_00019A;  /* jne 0x019A */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46DA)), 0xFFFE); /* cmp word ds:[bx+-0x46DA], 0xFFFE */
//     if (cc_le(cpu)) goto L_fn_1DE25_000188;  /* jle 0x0188 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(0x34)); /* mov word ds:[bx+-0x458A], 0x34 */
//     goto L_fn_1DE25_0001A4;                  /* jmp 0x01A4 */
// L_fn_1DE25_000188:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBA96)); /* mov ax, word ds:[0xBA96] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x36)); /* add ax, 0x36 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(cpu->ax)); /* mov word ds:[bx+-0x458A], ax */
//     goto L_fn_1DE25_0001A4;                  /* jmp 0x01A4 */
//     goto L_fn_1DE25_0001A4;                  /* jmp 0x01A4 */
// L_fn_1DE25_00019A:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x458A), (uint16_t)(0xFFFF)); /* mov word ds:[bx+-0x458A], 0xFFFF */
// L_fn_1DE25_0001A4:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_1DE25_0001A5:;
//     flags_cmp16(cpu, cpu->si, 0xA);          /* cmp si, 0xA */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_1DE25_00015C;   /* jl 0x015C */
//     cpu->ax = (uint16_t)(0x2F);              /* mov ax, 0x2F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_195ED(cpu);                           /* call 195E:000D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_24DF9(cpu);                           /* call 234B:1949 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
// L_fn_1DE25_0001C4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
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

#define SCREEN_STRIDE   0x140     /* 320: screen width (plane stride) */
#define COMPARE_BYTES   0xC8      /* 200: fn_04F90 byte count (not a screen size) */
#define DG_SCROLL_MIRROR 0x3C58

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_1D0A);
    push16(cpu, 0xFFFF);
    fn(cpu);
    if (drop)
        cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_imm(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    push16(cpu, cpu->ax);
}

static void push_zero(CPU *cpu)
{
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
}

/* fn_0B977 with the seven words of 16-byte record SI at base. */
static void register_record(CPU *cpu, uint16_t base)
{
    cpu->bx = cpu->si;
    cpu->cl = 4;
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
    push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + base + 0xC)));
    push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + base + 0xA)));
    for (int off = 8; off >= 0; off -= 2) {
        cpu->bx = shl16(cpu, cpu->si, cpu->cl);
        push16(cpu, dsw(cpu, (uint16_t)(cpu->bx + base + off)));
    }
    far_call(cpu, fn_0B977, 0xE);
}

/* mov ax, si; mov dx, 0x14; imul dx; mov bx, ax */
static void slot_index(CPU *cpu)
{
    int32_t r;
    cpu->ax = cpu->si;
    cpu->dx = 0x14;
    r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? (FLAG_CF | FLAG_OF) : 0));
    cpu->bx = cpu->ax;
}

static int loop_while(CPU *cpu, uint16_t limit)
{
    flags_cmp16(cpu, cpu->si, limit);
    RECOMP_TICK(cpu);
    return cc_l(cpu);
}

/* fn_0BCB4(1, 4, page, 0xFFFF) */
static void show_page(CPU *cpu, uint16_t page)
{
    push_imm(cpu, 0xFFFF);
    push_imm(cpu, page);
    push_imm(cpu, 4);
    push_imm(cpu, 1);
    far_call(cpu, fn_0BCB4, 8);
}

/* fn_0BF31(id, 0) */
static void call_0BF31(CPU *cpu, uint16_t id)
{
    push_zero(cpu);
    push_imm(cpu, id);
    far_call(cpu, fn_0BF31, 4);
}

void setup_view_hotspots(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("setup_view_hotspots");
    push16(cpu, cpu->si);
    stack_check(cpu, SEG_1D0A);

    push_imm(cpu, SCREEN_STRIDE);
    far_call(cpu, fn_0B099, 2);
    far_call(cpu, fn_0BB0B, 0);

    cpu->si = 0;
    flags_logic16(cpu, 0);
    while (loop_while(cpu, dsw(cpu, 0x5C24))) {
        register_record(cpu, 0x5A44);
        cpu->si = inc16(cpu, cpu->si);
    }
    cpu->si = 0;
    flags_logic16(cpu, 0);
    while (loop_while(cpu, dsw(cpu, 0x5C26))) {
        register_record(cpu, 0x5B04);
        slot_index(cpu);
        flags_cmp16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE);
        if (dsw(cpu, (uint16_t)(cpu->bx + 0x438E)) != 0xFFFE) {
            push_zero(cpu);
            cpu->ax = 0xFFFF;
            push16(cpu, cpu->ax);
            push16(cpu, cpu->ax);
            cpu->ax = flags_add16(cpu, cpu->si, 0x1388);
            push16(cpu, cpu->ax);
            far_call(cpu, fn_0BA53, 8);
        }
        cpu->si = inc16(cpu, cpu->si);
    }

    flags_cmp16(cpu, dsw(cpu, DG_SCROLL), 0);
    if (dsw(cpu, DG_SCROLL) == 0) {
        show_page(cpu, 9);
        flags_cmp16(cpu, dsw(cpu, 0xBA96), 0xFFFF);
        if (dsw(cpu, 0xBA96) == 0xFFFF)
            call_0BF31(cpu, 9);
    } else {
        show_page(cpu, 2);
        push_imm(cpu, COMPARE_BYTES);
        push16(cpu, cpu->ds);
        push_imm(cpu, 0xB91C);
        push16(cpu, cpu->ds);
        push_imm(cpu, 0x4384);
        far_call(cpu, fn_04F90, 0xA);
        flags_logic16(cpu, cpu->ax);
        if (cpu->ax == 0)
            call_0BF31(cpu, 2);
        push16(cpu, SEG_1D0A);                  /* push cs / call near */
        push16(cpu, 0xFFFF);
        fn_1D591(cpu);
        cpu->si = 0;
        flags_logic16(cpu, 0);
        while (loop_while(cpu, 0xA)) {
            slot_index(cpu);
            flags_cmp16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0x438E)), 0xFFFE);
            if (dsw(cpu, (uint16_t)(cpu->bx + 0x438E)) != 0xFFFE) {
                cpu->bx = shl16(cpu, cpu->si, 1);
                mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA76), 0xFFFF);
            } else {
                slot_index(cpu);
                flags_cmp16(cpu, dsw(cpu, (uint16_t)(cpu->bx + 0xB926)), 0xFFFE);
                if (!cc_le(cpu)) {
                    cpu->bx = shl16(cpu, cpu->si, 1);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA76), 0x34);
                } else {
                    cpu->bx = shl16(cpu, cpu->si, 1);
                    cpu->ax = flags_add16(cpu, dsw(cpu, 0xBA96), 0x36);
                    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0xBA76), cpu->ax);
                }
            }
            cpu->si = inc16(cpu, cpu->si);
        }
        push_imm(cpu, 0x2F);
        far_call(cpu, fn_195ED, 2);
        push16(cpu, cpu->dx);
        push16(cpu, cpu->ax);
        push_imm(cpu, 0xFFFF);
        far_call(cpu, fn_24DF9, 6);
    }

    cpu->ax = dsw(cpu, DG_SCROLL);
    mem_write16(cpu, cpu->ds, DG_SCROLL_MIRROR, cpu->ax);
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    cpu->si = pop16(cpu);
    far_return(cpu);
}

void fn_1DE25(CPU *cpu) { setup_view_hotspots(cpu); }
