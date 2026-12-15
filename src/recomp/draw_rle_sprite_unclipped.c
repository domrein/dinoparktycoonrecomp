/*
 * draw_rle_sprite_unclipped.c - cleaned body of fn_0A905 (linear 0x0A905).
 *
 * Far, entry SEG_091D. No direct caller in the image; only the dispatch
 * table entry 0x0A905 reaches it, so the test compares the whole exit
 * state.
 *
 * Draws a run-length coded sprite into a bitmap or onto the screen.
 * Same stream format as fn_0A648 draw_rle_sprite, but with no left/right
 * clip and no bottom clip at row 0xC7.
 *
 *   [bp+6]/[bp+8]     sprite header far pointer (ES:BX). [bx] is the width
 *                     (used when mirroring), [bx+9] the far pointer to the
 *                     control stream (DS:BP), [bx+0xD] the far pointer to
 *                     the pixel bytes (DS:SI after the stream is set up)
 *   [bp+0xA]/[bp+0xC] destination far pointer; segment 0 means the screen
 *   [bp+0xE]          x
 *   [bp+0x10]         y
 *   [bp+0x12]         -> cs:[0x24]   (stored, not read here)
 *   [bp+0x14]         -> cs:[0x1C]   (stored, not read here)
 *   [bp+0x16]         -> cs:[0x26]   rows to skip at the top
 *   [bp+0x1A]         -> cs:[0x14]   mirror flag
 *   [bp+0x1C]         -> cs:[0x16]   (stored, not read here)
 *   cs:[0x2C] is copied to cs:[0x2A].
 *
 * Start offset: (y + skip) * row width + x. For a bitmap the row width is
 * the bitmap's first word (stored at cs:[0xC]) and pixels start 4 bytes in;
 * the high word of the MUL adds 0x1000 to DS per unit, then DS:SI is
 * normalized. For the screen the row width is the stride copy cs:[0x2A]
 * and the segment is the literal 0xA000. The offset goes to cs:[0xA].
 * Mirroring sets DF and moves the start to x + width - 1.
 *
 * Control bytes (one per step, read from DS:BP):
 *   0          end of sprite
 *   bit 7 set  new row: cs:[0xA] += row width (CLC / ADC); if the new
 *              offset is 0x7000..0x7FFF (a signed jl test) ES:DI is
 *              normalized and cs:[0xA] restarts from the nibble
 *   bit 6 set  copy (low 6 bits) pixels from DS:SI (0 copies nothing):
 *              unmirrored with rep movsb; mirrored byte by byte, stored
 *              downwards (DF set) with SI walking up
 *   bit 6 clear skip (low 6 bits) pixels: DI += n, or DI -= n mirrored
 * While skipping rows, bit 7 counts a row and bit 6 advances SI by n.
 *
 * Quirk kept: a 0 control byte during the row skip jumps straight to the
 * epilogue with the extra push ds still on the stack, so the pops and the
 * retf read shifted words. The cleaned body takes the same path.
 *
 * Widescreen: the screen path hardcodes segment 0xA000 and steps rows by
 * the stride copy cs:[0x2A] (= cs:[0x2C] at entry). Nothing hardcodes 320.
 * Left unchanged.
 *
 * Exit: CLD before retf. Everything else ends as the lift leaves it.
 *
 * src/recomp/fn_0A905_test.c runs a verbatim lifted copy beside this body.
 * The name draw_rle_sprite_unclipped is inferred from behavior. fn_0A905 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0A905(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A905");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A))); /* mov ax, word ss:[bp+0x1A] */
//     mem_write16(cpu, SEG_091D, 0x14, (uint16_t)(cpu->ax)); /* mov word cs:[0x14], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov ax, word cs:[0x2C] */
//     mem_write16(cpu, SEG_091D, 0x2A, (uint16_t)(cpu->ax)); /* mov word cs:[0x2A], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14))); /* mov ax, word ss:[bp+0x14] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->ax)); /* mov word cs:[0x1C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     mem_write16(cpu, SEG_091D, 0x24, (uint16_t)(cpu->ax)); /* mov word cs:[0x24], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16))); /* mov ax, word ss:[bp+0x16] */
//     mem_write16(cpu, SEG_091D, 0x26, (uint16_t)(cpu->ax)); /* mov word cs:[0x26], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1C))); /* mov ax, word ss:[bp+0x1C] */
//     mem_write16(cpu, SEG_091D, 0x16, (uint16_t)(cpu->ax)); /* mov word cs:[0x16], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(cpu->ds);           /* mov bx, ds */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, 0x26))); /* add ax, word cs:[0x26] */
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     if (cc_ne(cpu)) goto L_fn_0A905_00004D;  /* jne 0x004D */
//     goto L_fn_0A905_00008A;                  /* jmp 0x008A */
//     /* nop */                                /* nop */
// L_fn_0A905_00004D:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, cpu->si)); /* mov dx, word ds:[si] */
//     mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->dx)); /* mov word cs:[0xC], dx */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->si)); /* add ax, si */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
// L_fn_0A905_000060:;
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0A905_000067;  /* jne 0x0067 */
//     goto L_fn_0A905_000071;                  /* jmp 0x0071 */
//     /* nop */                                /* nop */
// L_fn_0A905_000067:;
//     cpu->ax = (uint16_t)(cpu->ds);           /* mov ax, ds */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_000060;                  /* jmp 0x0060 */
// L_fn_0A905_000071:;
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
//     goto L_fn_0A905_0000A0;                  /* jmp 0x00A0 */
//     /* nop */                                /* nop */
// L_fn_0A905_00008A:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2A)); /* mov dx, word cs:[0x2A] */
//     mem_write16(cpu, SEG_091D, 0xC, (uint16_t)(cpu->dx)); /* mov word cs:[0xC], dx */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(0xA000);            /* mov ax, 0xA000 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
// L_fn_0A905_0000A0:;
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->si)); /* mov word cs:[0xA], si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0A905_0000B4;  /* jne 0x00B4 */
//     goto L_fn_0A905_0000C5;                  /* jmp 0x00C5 */
//     /* nop */                                /* nop */
// L_fn_0A905_0000B4:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov cx, word es:[bx] */
//     cpu->flags |= FLAG_DF;                   /* std */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_add16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->cx))); /* add word cs:[0xA], cx */
//     { int _cf = cf(cpu); mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word cs:[0xA] */
//     goto L_fn_0A905_0000C6;                  /* jmp 0x00C6 */
//     /* nop */                                /* nop */
// L_fn_0A905_0000C5:;
//     cpu->flags &= ~FLAG_DF;                  /* cld */
// L_fn_0A905_0000C6:;
//     cpu->di = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov di, word cs:[0xA] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x9) + 2)); cpu->bp = _o; cpu->ds = _s; } /* lds bp, word es:[bx+0x9] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0xD) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word es:[bx+0xD] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x26)); /* mov cx, word cs:[0x26] */
//     if (cpu->cx == 0) goto L_fn_0A905_000103; /* jcxz 0x0103 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0xC)); /* mov ax, word cs:[0xC] */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, SEG_091D, 0xA), cpu->ax))); /* sub word cs:[0xA], ax */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
// L_fn_0A905_0000E6:;
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_ne(cpu)) goto L_fn_0A905_0000F2;  /* jne 0x00F2 */
//     goto L_fn_0A905_000183;                  /* jmp 0x0183 */
// L_fn_0A905_0000F2:;
//     flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
//     if (cc_e(cpu)) goto L_fn_0A905_0000F9;   /* je 0x00F9 */
//     { int _cf = cf(cpu); cpu->cx = (uint16_t)(flags_sub16(cpu, cpu->cx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec cx */
//     if (cc_e(cpu)) goto L_fn_0A905_000103;   /* je 0x0103 */
// L_fn_0A905_0000F9:;
//     flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_0A905_0000E6;   /* je 0x00E6 */
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_0000E6;                  /* jmp 0x00E6 */
// L_fn_0A905_000103:;
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_sub16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bp */
//     cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xA)); /* mov dx, word cs:[0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, SEG_091D, 0xC)); /* mov bx, word cs:[0xC] */
// L_fn_0A905_00010F:;
//     { int _cf = cf(cpu); cpu->bp = (uint16_t)(flags_add16(cpu, cpu->bp, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bp */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->bp)); /* mov al, byte ds:[bp] */
//     { uint8_t _r = cpu->al | cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, al */
//     if (cc_e(cpu)) goto L_fn_0A905_000183;   /* je 0x0183 */
//     flags_logic8(cpu, cpu->al & 0x80);       /* test al, 0x80 */
//     if (cc_e(cpu)) goto L_fn_0A905_00014F;   /* je 0x014F */
//     cpu->flags &= ~FLAG_CF;                  /* clc */
//     cpu->dx = (uint16_t)(flags_adc(cpu, cpu->dx, cpu->bx, 16)); /* adc dx, bx */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->dx)); /* mov word cs:[0xA], dx */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     flags_cmp16(cpu, cpu->di, 0x7000);       /* cmp di, 0x7000 */
//     if (cc_l(cpu)) goto L_fn_0A905_00014D;   /* jl 0x014D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->di)); /* mov word cs:[0xA], di */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
// L_fn_0A905_00014D:;
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
// L_fn_0A905_00014F:;
//     flags_logic8(cpu, cpu->al & 0x40);       /* test al, 0x40 */
//     if (cc_ne(cpu)) goto L_fn_0A905_000167;  /* jne 0x0167 */
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0A905_000163;  /* jne 0x0163 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_00010F;                  /* jmp 0x010F */
// L_fn_0A905_000163:;
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, cpu->ax)); /* sub di, ax */
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_00010F;                  /* jmp 0x010F */
// L_fn_0A905_000167:;
//     { uint8_t _r = cpu->al & 0x3F; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0x3F */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_0A905_00010F;   /* je 0x010F */
//     cpu->cl = (uint8_t)(cpu->al);            /* mov cl, al */
//     { uint8_t _r = cpu->ch ^ cpu->ch; flags_logic8(cpu, _r); cpu->ch = (uint8_t)(_r); } /* xor ch, ch */
//     flags_cmp16(cpu, mem_read16(cpu, SEG_091D, 0x14), 0x0); /* cmp word cs:[0x14], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0A905_00017B;  /* jne 0x017B */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsb */
//         mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -1 : 1; cpu->di += df(cpu) ? -1 : 1; /* movsb */
//     }
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_00010F;                  /* jmp 0x010F */
// L_fn_0A905_00017B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, cpu->si)); /* mov al, byte ds:[si] */
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0A905_00017B; /* loop 0x017B */
//     RECOMP_TICK(cpu);
//     goto L_fn_0A905_00010F;                  /* jmp 0x010F */
// L_fn_0A905_000183:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     cpu->flags &= ~FLAG_DF;                  /* cld */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static void shr1(CPU *cpu, uint16_t *reg)
{
    uint16_t v = *reg;
    uint16_t result = (uint16_t)(v >> 1);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((v & 1) ? FLAG_CF : 0) | (((v >> 15) & 1) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    *reg = result;
}

/* seg:off -> (seg + (off >> 4)):(off & 0xF) through AX and BX, with the
 * flags of the and / shr x4 / add / and sequence. */
static void normalize(CPU *cpu, uint16_t *seg, uint16_t *off)
{
    cpu->ax = (uint16_t)(*off & 0xFFF0);
    flags_logic16(cpu, cpu->ax);
    for (int i = 0; i < 4; i++)
        shr1(cpu, &cpu->ax);
    cpu->bx = *seg;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    *seg = cpu->ax;
    *off = (uint16_t)(*off & 0xF);
    flags_logic16(cpu, *off);
}

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void mul16(CPU *cpu, uint16_t by)
{
    uint32_t r = (uint32_t)cpu->ax * by;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)(r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (cpu->dx ? FLAG_CF | FLAG_OF : 0));
}

static uint16_t arg(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static uint16_t csw(CPU *cpu, uint16_t off) { return mem_read16(cpu, SEG_091D, off); }
static void set_csw(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, SEG_091D, off, v); }

/* Next control byte: inc bp / mov al, ds:[bp] / or al, al. */
static uint8_t next_code(CPU *cpu)
{
    cpu->bp = step16(cpu, cpu->bp, 1);
    cpu->al = mem_read8(cpu, cpu->ds, cpu->bp);
    flags_logic8(cpu, cpu->al);
    return cpu->al;
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void draw_rle_sprite_unclipped(CPU *cpu)
{
    uint16_t dst_off, header;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("draw_rle_sprite_unclipped");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);
    cpu->ax = 0x3020;
    cpu->ds = cpu->ax;
    cpu->es = cpu->ax;

    set_csw(cpu, 0x14, arg(cpu, 0x1A));            /* mirror flag */
    set_csw(cpu, 0x2A, csw(cpu, 0x2C));            /* stride copy */
    set_csw(cpu, 0x1C, arg(cpu, 0x14));
    set_csw(cpu, 0x24, arg(cpu, 0x12));
    set_csw(cpu, 0x26, arg(cpu, 0x16));            /* rows to skip */
    cpu->ax = arg(cpu, 0x1C);
    set_csw(cpu, 0x16, cpu->ax);

    /* Destination: DS:SI = (y + skip) * row width + x. */
    dst_off = arg(cpu, 0xA);
    cpu->ds = arg(cpu, 0xC);
    cpu->si = dst_off;
    cpu->bx = cpu->ds;
    cpu->ax = flags_add16(cpu, arg(cpu, 0x10), csw(cpu, 0x26));
    flags_logic16(cpu, cpu->bx);
    if (cpu->bx != 0) {
        /* Bitmap: row width is its first word; pixels start 4 bytes in. */
        cpu->dx = mem_read16(cpu, cpu->ds, cpu->si);
        set_csw(cpu, 0xC, cpu->dx);
        mul16(cpu, cpu->dx);
        cpu->ax = flags_add16(cpu, cpu->ax, arg(cpu, 0xE));
        cpu->ax = flags_add16(cpu, cpu->ax, 4);
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->si);
        cpu->si = cpu->ax;
        for (;;) {                                 /* DS += 0x1000 per high-word unit */
            flags_logic16(cpu, cpu->dx);
            if (cpu->dx == 0)
                break;
            cpu->ax = flags_add16(cpu, cpu->ds, 0x1000);
            cpu->dx = step16(cpu, cpu->dx, 0);
            cpu->ds = cpu->ax;
        }
        normalize(cpu, &cpu->ds, &cpu->si);
    } else {
        /* Screen: row width is the stride copy, segment is 0xA000. */
        cpu->dx = csw(cpu, 0x2A);
        set_csw(cpu, 0xC, cpu->dx);
        mul16(cpu, cpu->dx);
        cpu->ax = flags_add16(cpu, cpu->ax, arg(cpu, 0xE));
        cpu->si = cpu->ax;
        cpu->ax = 0xA000;
        cpu->ds = cpu->ax;
    }
    set_csw(cpu, 0xA, cpu->si);

    /* Sprite header in ES:BX. The destination segment stays on the stack. */
    cpu->bx = arg(cpu, 6);
    cpu->es = arg(cpu, 8);
    push16(cpu, cpu->ds);
    flags_cmp16(cpu, csw(cpu, 0x14), 0);
    if (!zf(cpu)) {
        /* Mirrored: start at the right edge and store downwards. */
        cpu->cx = mem_read16(cpu, cpu->es, cpu->bx);
        cpu->flags |= FLAG_DF;
        set_csw(cpu, 0xA, flags_add16(cpu, csw(cpu, 0xA), cpu->cx));
        set_csw(cpu, 0xA, step16(cpu, csw(cpu, 0xA), 0));
    } else {
        cpu->flags &= ~FLAG_DF;
    }
    cpu->di = csw(cpu, 0xA);
    header = cpu->bx;
    cpu->bp = mem_read16(cpu, cpu->es, (uint16_t)(header + 9));      /* control stream */
    cpu->ds = mem_read16(cpu, cpu->es, (uint16_t)(header + 9 + 2));
    cpu->si = mem_read16(cpu, cpu->es, (uint16_t)(header + 0xD));    /* pixel bytes */
    cpu->ds = mem_read16(cpu, cpu->es, (uint16_t)(header + 0xD + 2));

    /* Skip the clipped top rows: bit 7 counts a row, bit 6 skips pixels. */
    cpu->cx = csw(cpu, 0x26);
    if (cpu->cx != 0) {
        cpu->ax = csw(cpu, 0xC);
        set_csw(cpu, 0xA, flags_sub16(cpu, csw(cpu, 0xA), cpu->ax));
        cpu->ah = 0;
        flags_logic8(cpu, cpu->ah);
        cpu->bp = step16(cpu, cpu->bp, 0);
        for (;;) {
            if (next_code(cpu) == 0)
                goto out;                          /* quirk: push ds not undone */
            flags_logic8(cpu, cpu->al & 0x80);
            if (cpu->al & 0x80) {
                cpu->cx = step16(cpu, cpu->cx, 0);
                if (cpu->cx == 0)
                    break;
            }
            flags_logic8(cpu, cpu->al & 0x40);
            if (cpu->al & 0x40) {
                cpu->al &= 0x3F;
                flags_logic8(cpu, cpu->al);
                cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
            }
        }
    }

    /* Draw. */
    cpu->es = pop16(cpu);
    cpu->bp = step16(cpu, cpu->bp, 0);
    cpu->dx = csw(cpu, 0xA);
    cpu->bx = csw(cpu, 0xC);
    while (next_code(cpu) != 0) {
        flags_logic8(cpu, cpu->al & 0x80);
        if (cpu->al & 0x80) {                      /* new row */
            cpu->flags &= ~FLAG_CF;
            cpu->dx = (uint16_t)flags_adc(cpu, cpu->dx, cpu->bx, 16);
            set_csw(cpu, 0xA, cpu->dx);
            cpu->di = cpu->dx;
            flags_cmp16(cpu, cpu->di, 0x7000);
            if (!cc_l(cpu)) {
                push16(cpu, cpu->ax);
                push16(cpu, cpu->bx);
                normalize(cpu, &cpu->es, &cpu->di);
                cpu->bx = pop16(cpu);
                cpu->ax = pop16(cpu);
                set_csw(cpu, 0xA, cpu->di);
                cpu->dx = cpu->di;
            }
            cpu->di = cpu->dx;
        }
        flags_logic8(cpu, cpu->al & 0x40);
        if (!(cpu->al & 0x40)) {                   /* skip n pixels */
            cpu->al &= 0x3F;
            flags_logic8(cpu, cpu->al);
            cpu->ah = 0;
            flags_logic8(cpu, cpu->ah);
            flags_cmp16(cpu, csw(cpu, 0x14), 0);
            if (!zf(cpu))
                cpu->di = flags_sub16(cpu, cpu->di, cpu->ax);
            else
                cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
            continue;
        }
        cpu->al &= 0x3F;                           /* copy n pixels */
        flags_logic8(cpu, cpu->al);
        if (cpu->al == 0)
            continue;
        cpu->cl = cpu->al;
        cpu->ch = 0;
        flags_logic8(cpu, cpu->ch);
        flags_cmp16(cpu, csw(cpu, 0x14), 0);
        if (zf(cpu)) {
            /* rep movsb: n bytes, DF clear. */
            while (cpu->cx != 0) {
                cpu->cx--;
                mem_write8(cpu, cpu->es, cpu->di, mem_read8(cpu, cpu->ds, cpu->si));
                cpu->si += df(cpu) ? -1 : 1;
                cpu->di += df(cpu) ? -1 : 1;
                RECOMP_TICK(cpu);
            }
        } else {
            /* Mirrored: n bytes, DI follows DF (set), SI walks up. */
            do {
                cpu->al = mem_read8(cpu, cpu->ds, cpu->si);
                mem_write8(cpu, cpu->es, cpu->di, cpu->al);
                cpu->di += df(cpu) ? -1 : 1;
                cpu->si = step16(cpu, cpu->si, 1);
                cpu->cx--;
                RECOMP_TICK(cpu);
            } while (cpu->cx != 0);
        }
    }

out:
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    cpu->flags &= ~FLAG_DF;
    retf_no_cs(cpu);
}

void fn_0A905(CPU *cpu) { draw_rle_sprite_unclipped(cpu); }
