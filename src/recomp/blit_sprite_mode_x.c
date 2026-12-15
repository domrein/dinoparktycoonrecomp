/*
 * blit_sprite_mode_x.c - cleaned body of fn_0AF6F (linear 0x0AF6F).
 *
 * Far. Entry 091D:1D9F (linear 0x0AF6F). Draws a bitmap into a Mode X
 * window, one plane at a time, with optional transparency and recolor.
 *
 * Arguments ([bp+6] onward): bitmap far pointer (off, seg), source x
 * [bp+0xA], window index [bp+0xC] (into the segment table cs:[0x2E]),
 * [bp+0xE] unused, destination x [bp+0x10], destination y [bp+0x12],
 * flags [bp+0x14], color byte [bp+0x16], mode [bp+0x18].
 *
 * Setup: Graphics Controller index 5 (mode register) gets its write-mode
 * bits cleared (out 0x3CE,5 / in 0x3CF / and 0xFC / out). The global plane
 * stride cs:[0x2C] is copied to cs:[0x2A]. The bitmap's first word (its
 * row pitch) goes to cs:[0x1C]. The source offset is
 * ((x & cs:[m+0x1B57]) << cs:[m+0x1B5B]) + ((x & cs:[m+0x1B5F]) << (3, or 4
 * when mode != 0)) + 4, m = mode*2, and the source far pointer is then
 * normalized to a paragraph (SI 0..15). The destination offset is
 * dest_x/4 + dest_y * cs:[0x2A]; ES is the window segment. The row count
 * cs:[m+0x1B63] is stored at cs:[0x1D9D].
 *
 * Per row, four planes starting at 1 << (dest_x & 3): Map Mask
 * (out 0x3C4, mask<<8 | 2), then every 4th source byte up to
 * row start + cs:[m+0x1B63]. A zero byte is skipped (DI += 1) when flags
 * bit 1 is set, otherwise stored. A non-zero byte is replaced by the color
 * when flags bit 0 is set. When the plane mask wraps past 8 back to 1,
 * the destination steps one byte right. After four planes the
 * destination row steps by cs:[0x2A] and the source by cs:[0x1C].
 *
 * lodsb/stosb follow DF like the lift; the skip and the plane-wrap step
 * are INC DI. Memory is re-read where the lift re-reads it (arguments,
 * tables, cs:[0x2A], cs:[0x1C]), so a store that aliases them behaves the
 * same.
 *
 * Exit: AL is the last source byte (or the color), AH the plane mask
 * (equal to the start mask), BX the last row end, CX (start mask << 8) |
 * (dest_x & 3), DX 0x3C4. SI, DI, DS, ES and BP are popped. Flags come
 * from add si, cs:[0x1C] (CF) and dec word cs:[0x1D9D] (the rest), as in
 * the lift. CS stays SEG_091D.
 *
 * Widescreen: no screen constant. The row step is the global plane stride
 * cs:[0x2C] (copied to cs:[0x2A]); x/4 is the Mode X plane split. Nothing
 * was changed.
 *
 * The name blit_sprite_mode_x is inferred from behavior (no symbols or debug info).
 * fn_0AF6F is a one-line shim.
 *
 * src/recomp/fn_0AF6F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0AF6F(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0AF6F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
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
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _r = cpu->ax & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B57)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word cs:[bx+0x1B57] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5B))); /* mov cx, word cs:[bx+0x1B5B] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _r = cpu->di & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5F)); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, word cs:[bx+0x1B5F] */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
//     if (cc_e(cpu)) goto L_fn_0AF6F_000052;   /* je 0x0052 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
// L_fn_0AF6F_000052:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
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
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov bx, word ss:[bp+0x10] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov cx, word cs:[0x2A] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->di = (uint16_t)(cpu->bx);           /* mov di, bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov bx, word ss:[bp+0xC] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov ax, word cs:[bx+0x1B63] */
//     mem_write16(cpu, SEG_091D, 0x1D9D, (uint16_t)(cpu->ax)); /* mov word cs:[0x1D9D], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov bx, word cs:[bx+0x1B63] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
// L_fn_0AF6F_0000A8:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov cx, word ss:[bp+0x10] */
//     { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
//     { uint8_t _v = cpu->ah; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, cl */
//     cpu->ch = (uint8_t)(cpu->ah);            /* mov ch, ah */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov bx, word cs:[bx+0x1B63] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
// L_fn_0AF6F_0000C3:;
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
// L_fn_0AF6F_0000C9:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
//     if (cc_e(cpu)) goto L_fn_0AF6F_0000DB;   /* je 0x00DB */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x1); /* test word ss:[bp+0x14], 0x1 */
//     if (cc_e(cpu)) goto L_fn_0AF6F_0000E6;   /* je 0x00E6 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov al, byte ss:[bp+0x16] */
//     goto L_fn_0AF6F_0000E6;                  /* jmp 0x00E6 */
//     /* nop */                                /* nop */
// L_fn_0AF6F_0000DB:;
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0AF6F_0000E6;   /* je 0x00E6 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     goto L_fn_0AF6F_0000E7;                  /* jmp 0x00E7 */
//     /* nop */                                /* nop */
// L_fn_0AF6F_0000E6:;
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
// L_fn_0AF6F_0000E7:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x3)); /* add si, 0x3 */
//     flags_cmp16(cpu, cpu->bx, cpu->si);      /* cmp bx, si */
//     RECOMP_TICK(cpu);
//     if (cc_a(cpu)) goto L_fn_0AF6F_0000C9;   /* ja 0x00C9 */
//     { uint8_t _v = cpu->ah; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _r = (_c >= 8) ? 0 : (uint8_t)(_v << _c); int _cf = (_c <= 8) ? ((_v >> (8 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (8 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift8(cpu, _r); cpu->ah = (uint8_t)(_r); } } /* shl ah, 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp8(cpu, cpu->ah, 0x10);          /* cmp ah, 0x10 */
//     if (cc_e(cpu)) goto L_fn_0AF6F_0000FD;   /* je 0x00FD */
//     goto L_fn_0AF6F_0000FF;                  /* jmp 0x00FF */
//     /* nop */                                /* nop */
// L_fn_0AF6F_0000FD:;
//     cpu->ah = (uint8_t)(0x1);                /* mov ah, 0x1 */
// L_fn_0AF6F_0000FF:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_l(cpu)) goto L_fn_0AF6F_000106;   /* jl 0x0106 */
//     goto L_fn_0AF6F_000107;                  /* jmp 0x0107 */
//     /* nop */                                /* nop */
// L_fn_0AF6F_000106:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_0AF6F_000107:;
//     flags_cmp8(cpu, cpu->ah, cpu->ch);       /* cmp ah, ch */
//     if (cc_ne(cpu)) goto L_fn_0AF6F_00010E;  /* jne 0x010E */
//     goto L_fn_0AF6F_000110;                  /* jmp 0x0110 */
//     /* nop */                                /* nop */
// L_fn_0AF6F_00010E:;
//     RECOMP_TICK(cpu);
//     goto L_fn_0AF6F_0000C3;                  /* jmp 0x00C3 */
// L_fn_0AF6F_000110:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x2A))); /* add di, word cs:[0x2A] */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C))); /* add si, word cs:[0x1C] */
//     { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0x1D9D, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0x1D9D), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0x1D9D] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0AF6F_0000A8;  /* jne 0x00A8 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* A word argument at [bp+off]. */
static uint16_t arg(CPU *cpu, uint16_t off)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off));
}

void blit_sprite_mode_x(CPU *cpu)
{
    uint16_t x, mode2, shift, src_shifted, rows_val, row_end, step;
    uint8_t mask, start_mask, pixel = 0;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("blit_sprite_mode_x");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    step = df(cpu) ? 0xFFFF : 1;

    /* Graphics Controller mode register: clear the write-mode bits. */
    port_out8(cpu, 0x3CE, 0x05);
    port_out8(cpu, 0x3CF, (uint8_t)(port_in8(cpu, 0x3CF) & 0xFC));

    mem_write16(cpu, SEG_091D, 0x2A, mem_read16(cpu, SEG_091D, 0x2C));
    mem_write16(cpu, SEG_091D, 0x1C, mem_read16(cpu, arg(cpu, 0x8), arg(cpu, 0x6)));

    /* Source offset inside the bitmap. */
    x = arg(cpu, 0xA);
    mode2 = (uint16_t)(arg(cpu, 0x18) << 1);
    src_shifted = (uint16_t)(x & mem_read16(cpu, SEG_091D, (uint16_t)(mode2 + 0x1B57)));
    shift = mem_read16(cpu, SEG_091D, (uint16_t)(mode2 + 0x1B5B)) & 0x1F;
    src_shifted = (shift >= 16) ? 0 : (uint16_t)(src_shifted << shift);
    cpu->di = (uint16_t)((x & mem_read16(cpu, SEG_091D, (uint16_t)(mode2 + 0x1B5F))) << 3);
    if (mode2 != 0)
        cpu->di = (uint16_t)(cpu->di << 1);
    cpu->di = (uint16_t)(cpu->di + src_shifted + 4);

    /* Normalize bitmap + offset to a paragraph: SI is 0..15. */
    cpu->si = (uint16_t)(arg(cpu, 0x6) + cpu->di);
    cpu->ds = (uint16_t)(arg(cpu, 0x8) + ((cpu->si & 0xFFF0) >> 4));
    cpu->si &= 0xF;

    /* Destination: dest_x / 4 + dest_y * stride in the chosen window. */
    cpu->di = (uint16_t)((arg(cpu, 0x10) >> 2) +
        (uint16_t)((uint32_t)arg(cpu, 0x12) * mem_read16(cpu, SEG_091D, 0x2A)));
    cpu->es = mem_read16(cpu, SEG_091D, (uint16_t)((arg(cpu, 0xC) << 1) + 0x2E));
    mode2 = (uint16_t)(arg(cpu, 0x18) << 1);
    mem_write16(cpu, SEG_091D, 0x1D9D, mem_read16(cpu, SEG_091D, (uint16_t)(mode2 + 0x1B63)));

    do {
        uint16_t plane_x = arg(cpu, 0x10) & 3;

        start_mask = (uint8_t)(1u << plane_x);
        mask = start_mask;
        cpu->cx = (uint16_t)((start_mask << 8) | plane_x);
        push16(cpu, cpu->si);           /* row source */
        push16(cpu, cpu->di);           /* row destination */
        push16(cpu, cpu->si);           /* plane source */
        rows_val = mem_read16(cpu, SEG_091D, (uint16_t)((uint16_t)(arg(cpu, 0x18) << 1) + 0x1B63));
        row_end = (uint16_t)(rows_val + cpu->si);

        for (;;) {
            port_out16(cpu, 0x3C4, (uint16_t)((mask << 8) | 0x02));     /* Map Mask */
            do {
                pixel = mem_read8(cpu, cpu->ds, cpu->si);
                cpu->si = (uint16_t)(cpu->si + step);
                if (pixel == 0 && (arg(cpu, 0x14) & 2)) {
                    cpu->di++;                                          /* transparent */
                } else {
                    if (pixel != 0 && (arg(cpu, 0x14) & 1))
                        pixel = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); /* recolor */
                    mem_write8(cpu, cpu->es, cpu->di, pixel);
                    cpu->di = (uint16_t)(cpu->di + step);
                }
                cpu->si = (uint16_t)(cpu->si + 3);
                RECOMP_TICK(cpu);
            } while (row_end > cpu->si);

            mask = (uint8_t)(mask << 1);
            cpu->si = (uint16_t)(pop16(cpu) + 1);   /* next plane's source */
            cpu->di = pop16(cpu);                   /* back to the row destination */
            push16(cpu, cpu->di);
            push16(cpu, cpu->si);
            if (mask == 0x10)
                mask = 1;
            if ((int8_t)mask < (int8_t)start_mask)
                cpu->di++;                          /* wrapped: one byte right */
            if (mask == start_mask)
                break;
            RECOMP_TICK(cpu);
        }

        (void)pop16(cpu);
        cpu->di = (uint16_t)(pop16(cpu) + mem_read16(cpu, SEG_091D, 0x2A));
        cpu->si = pop16(cpu);
        cpu->si = flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x1C));
        {
            int carry = cf(cpu);    /* dec keeps CF */
            mem_write16(cpu, SEG_091D, 0x1D9D, flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0x1D9D), 1));
            if (carry) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF;
        }
        RECOMP_TICK(cpu);
    } while (!cc_e(cpu));

    cpu->ax = (uint16_t)((mask << 8) | pixel);
    cpu->bx = row_end;
    cpu->dx = 0x3C4;
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_0AF6F(CPU *cpu) { blit_sprite_mode_x(cpu); }
