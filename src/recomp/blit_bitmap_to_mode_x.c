/*
 * blit_bitmap_to_mode_x.c - cleaned body of fn_09848 (linear 0x09848).
 *
 * Far. Entry 091D:0128. Installed in driver slot ds:[0xA2A2]; fn_0FDC1
 * (clip_screen_rect) calls the slot in mode 0 when its byte argument is 0
 * and drops the arguments without reading a register.
 *
 * Arguments: [bp+6] far pointer to a bitmap whose first word is its row
 * width (the pixels start 4 bytes in), [bp+0xA] source x, [bp+0xC] source
 * y, [bp+0xE] destination x, [bp+0x10] destination y, [bp+0x12] width,
 * [bp+0x14] height (low byte, counted down; 0 means 256 rows), [bp+0x16]
 * destination window index into cs:[0x2E].
 *
 * A width of 0 returns at once (AX = 0x3020, flags from the compare).
 * Otherwise graphics-controller register 5 gets its write-mode bits cleared
 * (read 0x3CF, AND 0xFC, write back), cs:[0x2C] (the plane stride) is copied
 * to cs:[0x2A], and the bitmap width to cs:[0x1C]. The source address is
 * pointer + y * bitmap width + x + 4 as a huge pointer: the high word of the
 * product adds 0x1000 to DS per unit, then DS:SI is normalized (SI < 16).
 * The destination is (x >> 2) + y * stride in the window segment.
 *
 * Each row: for the four planes, starting at plane (x & 3), the Map Mask
 * (0x3C4 index 2) is set and every fourth source byte is copied while SI is
 * below row start + width; the next plane starts one source byte later, and
 * DI steps one byte when the plane wraps from 3 to 0. Then DI advances by
 * the stride (a carry adds 0x1000 to ES), SI by the bitmap width (then
 * normalized), and the height byte is decremented.
 *
 * The stride is read from cs:[0x2C]; no screen width or height constant is
 * used. The opening mov ds/es, 0x3020 is not repeated: both are reloaded or
 * popped before any use. AX = 0x3020 is kept for the early return.
 *
 * The name blit_bitmap_to_mode_x is inferred from behavior (no symbols or debug info).
 * fn_09848 is a one-line shim.
 *
 * src/recomp/fn_09848_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_09848(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09848");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)), 0x0); /* cmp word ss:[bp+0x12], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_09848_00001A;  /* jne 0x001A */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_09848_00001A:;
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->ds = _s; } /* lds di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov ax, word ds:[di] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->di)); /* mov dx, word ds:[di] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_09848_000049:;
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_09848_000050;  /* jne 0x0050 */
//     goto L_fn_09848_00005A;                  /* jmp 0x005A */
//     /* nop */                                /* nop */
// L_fn_09848_000050:;
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_09848_000049;                  /* jmp 0x0049 */
// L_fn_09848_00005A:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov bx, word ss:[bp+0x16] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_09848_000091:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov cx, word ss:[bp+0xE] */
//     { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
//     { uint8_t _v = cpu->ah; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, cl */
//     cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov bx, word ss:[bp+0x12] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
// L_fn_09848_0000A5:;
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
// L_fn_09848_0000AB:;
//     mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x3)); /* add si, 0x3 */
//     flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_09848_0000AB;   /* ja 0x00AB */
//     { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp8(cpu, cpu->ah, 0x10);          /* cmp ah, 0x10 */
//     if (cc_e(cpu)) goto L_fn_09848_0000C2;   /* je 0x00C2 */
//     goto L_fn_09848_0000C4;                  /* jmp 0x00C4 */
//     /* nop */                                /* nop */
// L_fn_09848_0000C2:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
// L_fn_09848_0000C4:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_l(cpu)) goto L_fn_09848_0000CB;   /* jl 0x00CB */
//     goto L_fn_09848_0000CC;                  /* jmp 0x00CC */
//     /* nop */                                /* nop */
// L_fn_09848_0000CB:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_09848_0000CC:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_ne(cpu)) goto L_fn_09848_0000D3;  /* jne 0x00D3 */
//     goto L_fn_09848_0000D5;                  /* jmp 0x00D5 */
//     /* nop */                                /* nop */
// L_fn_09848_0000D3:;
//     RECOMP_TICK(cpu);
//     goto L_fn_09848_0000A5;                  /* jmp 0x00A5 */
// L_fn_09848_0000D5:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->di = (uint16_t)(flags_adc(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x2A), 16)); /* adc di, word cs:[0x2A] */
//     if (cc_ae(cpu)) goto L_fn_09848_0000E9;  /* jae 0x00E9 */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 0x1000)); /* add bx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->bx);           /* mov es, bx */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
// L_fn_09848_0000E9:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C))); /* add si, word cs:[0x1C] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     { uint16_t _r = cpu->si & 0xF; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* and si, 0xF */
//     { int _cf = cf(cpu); mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14), (uint8_t)(flags_sub8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec byte ss:[bp+0x14] */
//     if (cc_e(cpu)) goto L_fn_09848_00010C;   /* je 0x010C */
//     RECOMP_TICK(cpu);
//     goto L_fn_09848_000091;                  /* jmp 0x0091 */
// L_fn_09848_00010C:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#include "x86ops.h"

#define CS_SRC_WIDTH    0x1C    /* bitmap row width, from its first word */
#define CS_STRIDE_COPY  0x2A    /* copy of the plane stride */
#define CS_PLANE_STRIDE 0x2C    /* global plane stride (set_plane_stride) */
#define CS_WINDOW_SEGS  0x2E    /* window segment table */

/* DS:SI as a huge pointer -> normalized (SI < 16). AX ends as the new DS
 * and BX as the old one, as the asm leaves them. */
static void normalize_ds_si(CPU *cpu)
{
    cpu->ax = and16(cpu, cpu->si, 0xFFF0);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->bx = cpu->ds;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->ds = cpu->ax;
    cpu->si = and16(cpu, cpu->si, 0xF);
}

static void pop_frame_and_return(CPU *cpu)
{
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void blit_bitmap_to_mode_x(CPU *cpu)
{
    uint16_t width;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("blit_bitmap_to_mode_x");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = 0x3020;

    width = arg16(cpu, 0x12);
    flags_cmp16(cpu, width, 0);
    if (width == 0) {
        pop_frame_and_return(cpu);
        return;
    }

    /* Graphics controller mode register: clear the write-mode bits. */
    cpu->dx = 0x3CE;
    cpu->al = 5;
    port_out8(cpu, cpu->dx, cpu->al);
    cpu->dx = inc16(cpu, cpu->dx);
    cpu->al = port_in8(cpu, cpu->dx);
    cpu->al = and8(cpu, cpu->al, 0xFC);
    port_out8(cpu, cpu->dx, cpu->al);

    cpu->ax = mem_read16(cpu, SEG_091D, CS_PLANE_STRIDE);
    mem_write16(cpu, SEG_091D, CS_STRIDE_COPY, cpu->ax);

    /* Source: bitmap + y * bitmap width + x + 4, as a huge pointer. */
    cpu->di = arg16(cpu, 6);
    cpu->ds = arg16(cpu, 8);
    cpu->ax = mem_read16(cpu, cpu->ds, cpu->di);
    mem_write16(cpu, SEG_091D, CS_SRC_WIDTH, cpu->ax);
    cpu->ax = arg16(cpu, 0xC);
    cpu->bx = arg16(cpu, 0xA);
    cpu->dx = mem_read16(cpu, cpu->ds, cpu->di);
    mul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->di);
    cpu->ax = flags_add16(cpu, cpu->ax, 4);
    cpu->si = cpu->ax;
    for (;;) {                      /* each unit of the high word is 64 KB */
        cpu->dx = or16(cpu, cpu->dx, cpu->dx);
        if (cpu->dx == 0)
            break;
        cpu->ax = flags_add16(cpu, cpu->ds, 0x1000);
        cpu->dx = dec16(cpu, cpu->dx);
        cpu->ds = cpu->ax;
        RECOMP_TICK(cpu);
    }
    normalize_ds_si(cpu);

    /* Destination: (x >> 2) + y * stride in the chosen window. */
    cpu->bx = shr16(cpu, arg16(cpu, 0xE), 1);
    cpu->bx = shr16(cpu, cpu->bx, 1);
    cpu->ax = arg16(cpu, 0x10);
    cpu->cx = mem_read16(cpu, SEG_091D, CS_STRIDE_COPY);
    mul16(cpu, cpu->cx);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->di = cpu->bx;
    cpu->bx = shl16(cpu, arg16(cpu, 0x16), 1);
    cpu->ax = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + CS_WINDOW_SEGS));
    cpu->es = cpu->ax;

    for (;;) {                      /* each row */
        uint8_t first_plane;

        cpu->ah = 1;
        cpu->cx = and16(cpu, arg16(cpu, 0xE), 3);
        cpu->ah = shl8(cpu, cpu->ah, cpu->cl);
        first_plane = cpu->ah;
        cpu->ch = first_plane;
        push16(cpu, cpu->si);
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        cpu->bx = flags_add16(cpu, arg16(cpu, 0x12), cpu->si);     /* row end */

        do {                        /* each of the four planes */
            cpu->dx = 0x3C4;
            cpu->al = 2;
            port_out16(cpu, cpu->dx, cpu->ax);                      /* Map Mask = AH */
            do {
                movsb(cpu);
                cpu->si = flags_add16(cpu, cpu->si, 3);
                flags_cmp16(cpu, cpu->bx, cpu->si);
                RECOMP_TICK(cpu);
            } while (cc_a(cpu));
            cpu->ah = shl8(cpu, cpu->ah, 1);
            cpu->si = pop16(cpu);
            cpu->si = inc16(cpu, cpu->si);      /* next plane starts one source byte later */
            cpu->di = pop16(cpu);
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            flags_cmp8(cpu, cpu->ah, 0x10);
            if (cpu->ah == 0x10)
                cpu->ah = 1;
            flags_cmp8(cpu, cpu->ah, cpu->ch);
            if (cc_l(cpu))                      /* wrapped past plane 3 */
                cpu->di = inc16(cpu, cpu->di);
            flags_cmp8(cpu, cpu->ah, cpu->ch);
            RECOMP_TICK(cpu);
        } while (cpu->ah != cpu->ch);

        cpu->si = pop16(cpu);
        cpu->di = pop16(cpu);
        cpu->flags &= ~FLAG_CF;
        cpu->di = (uint16_t)flags_adc(cpu, cpu->di, mem_read16(cpu, SEG_091D, CS_STRIDE_COPY), 16);
        if (!cc_ae(cpu)) {                      /* carry: next 64 KB of the window */
            push16(cpu, cpu->bx);
            cpu->bx = flags_add16(cpu, cpu->es, 0x1000);
            cpu->es = cpu->bx;
            cpu->bx = pop16(cpu);
        }
        cpu->si = pop16(cpu);
        cpu->si = flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, CS_SRC_WIDTH));
        normalize_ds_si(cpu);
        {
            uint16_t at = (uint16_t)(cpu->bp + 0x14);
            uint8_t rows = dec8(cpu, mem_read8(cpu, cpu->ss, at));
            mem_write8(cpu, cpu->ss, at, rows);
            if (rows == 0)
                break;
        }
        RECOMP_TICK(cpu);
    }
    pop_frame_and_return(cpu);
}

void fn_09848(CPU *cpu) { blit_bitmap_to_mode_x(cpu); }
