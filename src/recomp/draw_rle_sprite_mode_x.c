/*
 * draw_rle_sprite_mode_x.c - cleaned body of fn_09ACB (linear 0x09ACB).
 *
 * Far. Entry 091D:03FB (linear 0x09ACB). Draws a run-length coded sprite
 * into a Mode X window. Each run is handed to the near span drawer
 * fn_09DC7.
 *
 * Arguments ([bp+6] onward): sprite far pointer (off, seg), window index
 * [bp+0xA] (segment table cs:[0x2E]), x [bp+0xC], y [bp+0xE], clip left
 * [bp+0x10] and clip right [bp+0x12] (in sprite columns), rows to skip
 * [bp+0x14], height [bp+0x16], mirror flag [bp+0x18], [bp+0x1A] (stored at
 * cs:[0x16] for fn_09DC7).
 *
 * Sprite header: +0 width, +9 far pointer to the run stream, +0xD far
 * pointer to the pixels (the second lds wins, so both are read in the
 * pixel segment). Run byte: 0 ends the sprite; bit 7 starts a new row;
 * bit 6 set means "draw this many pixels" (low 6 bits), clear means "skip
 * this many columns".
 *
 * Scratch in the code segment: cs:[0x14] mirror, cs:[0x1C] clip right,
 * cs:[0x24] clip left, cs:[0x26] skip rows, cs:[0x16] [bp+0x1A],
 * cs:[0x12] last row = min(y + height, 0xC7) (signed), cs:[0x10] current
 * row, cs:[0xA] row offset (row * stride cs:[0x2C]), cs:[0x28] x base
 * (x, or x + width - 1 when mirrored), cs:[0xE] column, cs:[0x20] right
 * clip, cs:[0x22] left clip.
 *
 * The window segment is pushed early and popped only after the skip
 * loop. A zero run byte inside the skip loop leaves it on the stack, so
 * the epilogue pops are shifted by one word, as in the lift (kept).
 *
 * Exit: cld. Flags come from the zero-byte test or the last-row compare.
 * Graphics Controller mode register: write mode and read mode bits
 * cleared (and 0xF4).
 *
 * Widescreen: 0xC7 (199) is a hardcoded bottom clip (SCREEN_LAST_ROW);
 * the row step is the global plane stride cs:[0x2C]. Unchanged.
 *
 * The name draw_rle_sprite_mode_x is inferred from behavior (no symbols or debug info).
 * fn_09ACB is a one-line shim.
 *
 * src/recomp/fn_09ACB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_09ACB(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09ACB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov ax, word ss:[bp+0x18] */
//     mem_write16(cpu, SEG_091D, 0x14, (uint16_t)(cpu->ax)); /* mov word cs:[0x14], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     mem_write16(cpu, SEG_091D, 0x24, (uint16_t)(cpu->ax)); /* mov word cs:[0x24], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
//     mem_write16(cpu, SEG_091D, 0x26, (uint16_t)(cpu->ax)); /* mov word cs:[0x26], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A))); /* mov ax, word ss:[bp+0x1A] */
//     mem_write16(cpu, SEG_091D, 0x16, (uint16_t)(cpu->ax)); /* mov word cs:[0x16], ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xF4; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xF4 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)))); /* add ax, word ss:[bp+0x16] */
//     cpu->cx = (uint16_t)(0xC7);              /* mov cx, 0xC7 */
//     flags_cmp16(cpu, cpu->ax, cpu->cx);      /* cmp ax, cx */
//     if (cc_l(cpu)) goto L_fn_09ACB_000059;   /* jl 0x0059 */
//     cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
// L_fn_09ACB_000059:;
//     mem_write16(cpu, SEG_091D, 0x12, (uint16_t)(cpu->ax)); /* mov word cs:[0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x26))); /* add ax, word cs:[0x26] */
//     mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(cpu->ax)); /* mov word cs:[0x10], ax */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_09ACB_000082;  /* jne 0x0082 */
//     goto L_fn_09ACB_000088;                  /* jmp 0x0088 */
//     /* nop */                                /* nop */
// L_fn_09ACB_000082:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov dx, word es:[bx] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
// L_fn_09ACB_000088:;
//     mem_write16(cpu, SEG_091D, 0x28, (uint16_t)(cpu->ax)); /* mov word cs:[0x28], ax */
//     cpu->dx = (uint16_t)(0x3C5);             /* mov dx, 0x3C5 */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x9) + 2)); cpu->bp = _o; cpu->ds = _s; } /* lds bp, word es:[bx+0x9] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word es:[bx+0xD] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x26)); /* mov cx, word cs:[0x26] */
//     if (cpu->cx == 0) goto L_fn_09ACB_0000C9; /* jcxz 0x00C9 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* sub word cs:[0xA], ax */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
// L_fn_09ACB_0000AC:;
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_09ACB_0000C6;   /* je 0x00C6 */
//     flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
//     if (cc_e(cpu)) goto L_fn_09ACB_0000BC;   /* je 0x00BC */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
//     if (cc_e(cpu)) goto L_fn_09ACB_0000C9;   /* je 0x00C9 */
// L_fn_09ACB_0000BC:;
//     flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_09ACB_0000AC;   /* je 0x00AC */
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_09ACB_0000AC;                  /* jmp 0x00AC */
// L_fn_09ACB_0000C6:;
//     goto L_fn_09ACB_0001BC;                  /* jmp 0x01BC */
// L_fn_09ACB_0000C9:;
//     mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
// L_fn_09ACB_0000D3:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_09ACB_0000C6;   /* je 0x00C6 */
//     flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
//     if (cc_e(cpu)) goto L_fn_09ACB_0000F4;   /* je 0x00F4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* add word cs:[0xA], ax */
//     mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(0x0)); /* mov word cs:[0xE], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0x10, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x10), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word cs:[0x10] */
// L_fn_09ACB_0000F4:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
//     if (cc_ne(cpu)) goto L_fn_09ACB_00010B;  /* jne 0x010B */
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     RECOMP_TICK(cpu);
//     goto L_fn_09ACB_0000D3;                  /* jmp 0x00D3 */
// L_fn_09ACB_000108:;
//     goto L_fn_09ACB_0001B8;                  /* jmp 0x01B8 */
// L_fn_09ACB_00010B:;
//     mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(0x0)); /* mov word cs:[0x20], 0x0 */
//     mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(0x0)); /* mov word cs:[0x22], 0x0 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x12)); /* mov bx, word cs:[0x12] */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x10), cpu->bx); /* cmp word cs:[0x10], bx */
//     if (cc_g(cpu)) goto L_fn_09ACB_000128;   /* jg 0x0128 */
//     goto L_fn_09ACB_00012B;                  /* jmp 0x012B */
//     /* nop */                                /* nop */
// L_fn_09ACB_000128:;
//     goto L_fn_09ACB_0001BC;                  /* jmp 0x01BC */
// L_fn_09ACB_00012B:;
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_09ACB_000108;   /* je 0x0108 */
//     cpu->bl = (uint8_t)(cpu->al);            /* mov bl, al */
//     { uint8_t _r = cpu->bh ^ cpu->bh; flags_logic8(cpu, _r); cpu->bh = (uint8_t)(_r); } /* xor bh, bh */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov ax, word cs:[0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x1C)); /* cmp ax, word cs:[0x1C] */
//     if (cc_be(cpu)) goto L_fn_09ACB_000158;  /* jbe 0x0158 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x1C))); /* sub ax, word cs:[0x1C] */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_b(cpu)) goto L_fn_09ACB_000151;   /* jb 0x0151 */
//     mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x20), cpu->bx))); /* add word cs:[0x20], bx */
//     goto L_fn_09ACB_0001A6;                  /* jmp 0x01A6 */
//     /* nop */                                /* nop */
// L_fn_09ACB_000151:;
//     mem_write16(cpu, SEG_091D, 0x20, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x20), cpu->ax))); /* add word cs:[0x20], ax */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
// L_fn_09ACB_000158:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xE)); /* mov cx, word cs:[0xE] */
//     flags_cmp16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x24)); /* cmp cx, word cs:[0x24] */
//     if (cc_ae(cpu)) goto L_fn_09ACB_00017C;  /* jae 0x017C */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x24)); /* mov ax, word cs:[0x24] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->cx)); /* sub ax, cx */
//     flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
//     if (cc_b(cpu)) goto L_fn_09ACB_000173;   /* jb 0x0173 */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->bx)); /* add si, bx */
//     goto L_fn_09ACB_0001A6;                  /* jmp 0x01A6 */
//     /* nop */                                /* nop */
// L_fn_09ACB_000173:;
//     mem_write16(cpu, SEG_091D, 0x22, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0x22), cpu->ax))); /* add word cs:[0x22], ax */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->ax)); /* sub bx, ax */
// L_fn_09ACB_00017C:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x28)); /* mov cx, word cs:[0x28] */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
//     if (cc_e(cpu)) goto L_fn_09ACB_00018C;   /* je 0x018C */
//     goto L_fn_09ACB_000199;                  /* jmp 0x0199 */
//     /* nop */                                /* nop */
// L_fn_09ACB_00018C:;
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x22))); /* add cx, word cs:[0x22] */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0xE))); /* add cx, word cs:[0xE] */
//     goto L_fn_09ACB_0001A3;                  /* jmp 0x01A3 */
//     /* nop */                                /* nop */
// L_fn_09ACB_000199:;
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0x22))); /* sub cx, word cs:[0x22] */
//     cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, mem_read16(cpu, SEG_091D, 0xE))); /* sub cx, word cs:[0xE] */
// L_fn_09ACB_0001A3:;
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_09DC7(cpu);                           /* call 0x02FC */
// L_fn_09ACB_0001A6:;
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, mem_read16(cpu, SEG_091D, 0x20))); /* add si, word cs:[0x20] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     mem_write16(cpu, SEG_091D, 0xE, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xE), cpu->ax))); /* add word cs:[0xE], ax */
// L_fn_09ACB_0001B8:;
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     RECOMP_TICK(cpu);
//     goto L_fn_09ACB_0000D3;                  /* jmp 0x00D3 */
// L_fn_09ACB_0001BC:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->flags &= ~FLAG_DF;                  /* cld */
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

/* Last screen row the sprite may reach. Widescreen: unchanged. */
#define SCREEN_LAST_ROW SCREEN_BOTTOM

static uint16_t arg(CPU *cpu, uint16_t off)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off));
}

static uint16_t cs_word(CPU *cpu, uint16_t off) { return mem_read16(cpu, SEG_091D, off); }
static void set_cs_word(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, SEG_091D, off, v); }
static void add_cs_word(CPU *cpu, uint16_t off, uint16_t v) { set_cs_word(cpu, off, (uint16_t)(cs_word(cpu, off) + v)); }

void draw_rle_sprite_mode_x(CPU *cpu)
{
    uint16_t last_row, row;
    uint32_t product;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("draw_rle_sprite_mode_x");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    set_cs_word(cpu, 0x14, arg(cpu, 0x18));     /* mirror */
    set_cs_word(cpu, 0x1C, arg(cpu, 0x12));     /* clip right */
    set_cs_word(cpu, 0x24, arg(cpu, 0x10));     /* clip left */
    set_cs_word(cpu, 0x26, arg(cpu, 0x14));     /* rows to skip */
    set_cs_word(cpu, 0x16, arg(cpu, 0x1A));

    /* Graphics Controller mode register: clear write mode and read mode. */
    port_out8(cpu, 0x3CE, 0x05);
    cpu->al = (uint8_t)(port_in8(cpu, 0x3CF) & 0xF4);
    port_out8(cpu, 0x3CF, cpu->al);

    cpu->bx = (uint16_t)(arg(cpu, 0xA) << 1);
    cpu->ax = cs_word(cpu, (uint16_t)(cpu->bx + 0x2E));         /* window segment */
    push16(cpu, cpu->ax);
    cpu->bx = arg(cpu, 0x6);
    cpu->es = arg(cpu, 0x8);

    last_row = (uint16_t)(arg(cpu, 0xE) + arg(cpu, 0x16));
    cpu->cx = SCREEN_LAST_ROW;
    if (!((int16_t)last_row < (int16_t)SCREEN_LAST_ROW))
        last_row = SCREEN_LAST_ROW;
    set_cs_word(cpu, 0x12, last_row);
    row = (uint16_t)(arg(cpu, 0xE) + cs_word(cpu, 0x26));
    set_cs_word(cpu, 0x10, row);
    cpu->cx = cs_word(cpu, 0x2C);
    product = (uint32_t)row * cpu->cx;
    set_cs_word(cpu, 0xA, (uint16_t)product);
    cpu->dx = (uint16_t)(product >> 16);
    cpu->ax = arg(cpu, 0xC);
    if (cs_word(cpu, 0x14) != 0) {
        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx) - 1);   /* width - 1 */
        cpu->ax = (uint16_t)(cpu->ax + cpu->dx);
    }
    set_cs_word(cpu, 0x28, cpu->ax);            /* x base */

    cpu->dx = 0x3C5;
    cpu->ah = 0;
    cpu->bp = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9));
    cpu->ds = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB));
    cpu->si = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD));
    cpu->ds = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF));

    /* Skip the first rows: walk runs until that many row starts went by. */
    cpu->cx = cs_word(cpu, 0x26);
    if (cpu->cx != 0) {
        cpu->ax = cs_word(cpu, 0x2C);
        set_cs_word(cpu, 0xA, (uint16_t)(cs_word(cpu, 0xA) - cpu->ax));
        cpu->ah = 0;
        cpu->bp--;
        for (;;) {
            cpu->bp++;
            cpu->al = mem_read8(cpu, cpu->ds, cpu->bp);
            if (cpu->al == 0) {
                flags_logic8(cpu, 0);
                goto done;              /* window segment still pushed */
            }
            if (cpu->al & 0x80) {
                cpu->cx--;
                if (cpu->cx == 0)
                    break;
            }
            if (cpu->al & 0x40) {
                cpu->al &= 0x3F;
                cpu->si = (uint16_t)(cpu->si + cpu->ax);    /* skip drawn pixels */
            }
            RECOMP_TICK(cpu);
        }
    }

    set_cs_word(cpu, 0xE, 0);                   /* column */
    cpu->ax = pop16(cpu);                       /* window segment */
    cpu->es = cpu->ax;
    for (;;) {
        cpu->al = mem_read8(cpu, cpu->ds, cpu->bp);
        if (cpu->al == 0) {
            flags_logic8(cpu, 0);
            break;
        }
        if (cpu->al & 0x80) {                   /* new row */
            cpu->ax = cs_word(cpu, 0x2C);
            add_cs_word(cpu, 0xA, cpu->ax);
            set_cs_word(cpu, 0xE, 0);
            add_cs_word(cpu, 0x10, 1);
        }
        cpu->al = mem_read8(cpu, cpu->ds, cpu->bp);
        if (!(cpu->al & 0x40)) {                /* skip columns */
            cpu->al &= 0x3F;
            cpu->ah = 0;
            add_cs_word(cpu, 0xE, cpu->ax);
            cpu->bp++;
            RECOMP_TICK(cpu);
            continue;
        }

        /* Draw run. */
        set_cs_word(cpu, 0x20, 0);
        set_cs_word(cpu, 0x22, 0);
        cpu->bx = cs_word(cpu, 0x12);
        flags_cmp16(cpu, cs_word(cpu, 0x10), cpu->bx);
        if (cc_g(cpu))
            break;                              /* past the last row */
        cpu->al &= 0x3F;
        if (cpu->al != 0) {
            cpu->bx = cpu->al;
            cpu->ax = (uint16_t)(cs_word(cpu, 0xE) + cpu->bx);
            if (cpu->ax > cs_word(cpu, 0x1C)) {         /* right clip */
                cpu->ax = (uint16_t)(cpu->ax - cs_word(cpu, 0x1C));
                if (cpu->ax >= cpu->bx) {
                    add_cs_word(cpu, 0x20, cpu->bx);
                    goto advance;
                }
                add_cs_word(cpu, 0x20, cpu->ax);
                cpu->bx = (uint16_t)(cpu->bx - cpu->ax);
            }
            cpu->cx = cs_word(cpu, 0xE);
            if (cpu->cx < cs_word(cpu, 0x24)) {         /* left clip */
                cpu->ax = (uint16_t)(cs_word(cpu, 0x24) - cpu->cx);
                if (cpu->ax >= cpu->bx) {
                    cpu->si = (uint16_t)(cpu->si + cpu->bx);
                    goto advance;
                }
                add_cs_word(cpu, 0x22, cpu->ax);
                cpu->si = (uint16_t)(cpu->si + cpu->ax);
                cpu->bx = (uint16_t)(cpu->bx - cpu->ax);
            }
            cpu->cx = cs_word(cpu, 0x28);               /* screen x of the span */
            if (cs_word(cpu, 0x14) == 0) {
                cpu->cx = (uint16_t)(cpu->cx + cs_word(cpu, 0x22));
                cpu->cx = (uint16_t)(cpu->cx + cs_word(cpu, 0xE));
            } else {
                cpu->cx = (uint16_t)(cpu->cx - cs_word(cpu, 0x22));
                cpu->cx = (uint16_t)(cpu->cx - cs_word(cpu, 0xE));
            }
            push16(cpu, 0xFFFF);
            fn_09DC7(cpu);                              /* draw BX pixels at CX */
        advance:
            cpu->si = (uint16_t)(cpu->si + cs_word(cpu, 0x20));
            cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp) & 0x3F);
            cpu->ah = 0;
            add_cs_word(cpu, 0xE, cpu->ax);
        }
        cpu->bp++;
        RECOMP_TICK(cpu);
    }

done:
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    cpu->flags &= ~FLAG_DF;                     /* cld */
    far_return(cpu);
}

void fn_09ACB(CPU *cpu) { draw_rle_sprite_mode_x(cpu); }
