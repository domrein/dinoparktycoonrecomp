/*
 * load_font.c - cleaned body of fn_10AE8 (linear 0x10AE8).
 *
 * Far, entry 10AE:0008, one word argument: the font number n at [bp+6].
 * Callers: fn_10C86 (fonts 0 and 1, push cs / near calls at
 * recomp_008.c:1173/1180/1238/1245) and the dispatch table; the test
 * compares everything.
 *
 * The font record is the 0x92-byte entry ds:0xA2EE + n * 0x92:
 *   +0x0  handle (dword) from fn_2EF2B(size, 0, 0x20, 0, 0) with
 *         size = +0x8 = 0x2008
 *   +0x4  locked pointer (dword) from fn_2F498(handle)
 *   +0xA  width * height of the glyph sheet (low word of the IMUL)
 *   +0xC  1 (loaded)
 *   +0x12 one width byte per glyph
 *   +0x32 half the widest glyph (signed halving: cwd / sub / sar 1)
 * fn_0E7F5(0x42CA, ds, pointer, AL = 0, AL = 1, n) fills the sheet: a
 * word width W and height H, then W * H pixel bytes from offset 4. The
 * sheet holds (H >> 3) rows of (W >> 3) glyphs of 8x8 pixels. A glyph's
 * width is one more than the rightmost column with a nonzero pixel in any
 * of its 8 lines (0 for an empty glyph); columns are scanned from 7 down
 * to the width found so far. Finally fn_2F5A7(handle) unlocks it.
 *
 * Widescreen: no screen constant. The survey's 0xC8 hit (ds:[0xA2DE] =
 * 200) is in fn_10C86, the routine after this one's retf, where it is the
 * width of a 200x10 text scratch bitmap.
 *
 * The lifted body runs past its retf into fn_10C86, a separate dispatch
 * entry; it stays separate (playbook section 4, case b).
 *
 * src/recomp/fn_10AE8_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_2EF2B, fn_2F498, fn_0E7F5 (which writes a random
 * glyph sheet) and fn_2F5A7 stubbed.
 *
 * The name load_font is inferred from behavior. fn_10AE8 is a one-line
 * shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10AE8(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10AE8");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x22)); /* sub sp, 0x22 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10AE8_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10AE8_000013:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(0x92);              /* mov dx, 0x92 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA2EE)); /* add ax, 0xA2EE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x2], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(0x2008)); /* mov word es:[bx+0x8], 0x2008 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x2], dx */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42CA);            /* mov ax, 0x42CA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E7F5(cpu);                           /* call 0D88:0F75 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     { uint16_t _o = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)); uint16_t _s = mem_read16(cpu, cpu->es, (uint16_t)((uint16_t)(cpu->bx + 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->cl = (uint8_t)(0x3);                /* mov cl, 0x3 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x14], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0xE] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x0)); /* mov word ss:[bp+-0x18], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1E], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x0)); /* mov word ss:[bp+-0x10], 0x0 */
//     goto L_fn_10AE8_000169;                  /* jmp 0x0169 */
// L_fn_10AE8_0000D7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
//     goto L_fn_10AE8_000158;                  /* jmp 0x0158 */
// L_fn_10AE8_0000E4:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1C], 0x0 */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov di, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(0x0)); /* mov word ss:[bp+-0x1A], 0x0 */
//     goto L_fn_10AE8_000130;                  /* jmp 0x0130 */
// L_fn_10AE8_0000F3:;
//     cpu->si = (uint16_t)(0x7);               /* mov si, 0x7 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->di)); /* add dx, di */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->si)); /* add dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x20), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x20], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x22], dx */
//     goto L_fn_10AE8_000125;                  /* jmp 0x0125 */
// L_fn_10AE8_000110:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x22) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x22] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10AE8_000121;   /* je 0x0121 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1C], ax */
//     goto L_fn_10AE8_00012A;                  /* jmp 0x012A */
// L_fn_10AE8_000121:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ss:[bp+-0x22] */
// L_fn_10AE8_000125:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* cmp si, word ss:[bp+-0x1C] */
//     RECOMP_TICK(cpu);
//     if (cc_ge(cpu)) goto L_fn_10AE8_000110;  /* jge 0x0110 */
// L_fn_10AE8_00012A:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)))); /* add di, word ss:[bp+-0xC] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x1A] */
// L_fn_10AE8_000130:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x8); /* cmp word ss:[bp+-0x1A], 0x8 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_10AE8_0000F3;   /* jl 0x00F3 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x8))); /* add word ss:[bp+-0xA], 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)))); /* add bx, word ss:[bp+-0x18] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov al, byte ss:[bp+-0x1C] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x12], al */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C))); /* mov ax, word ss:[bp+-0x1C] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* cmp ax, word ss:[bp+-0x1E] */
//     if (cc_le(cpu)) goto L_fn_10AE8_000155;  /* jle 0x0155 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
// L_fn_10AE8_000155:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x12] */
// L_fn_10AE8_000158:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16))); /* cmp ax, word ss:[bp+-0x16] */
//     RECOMP_TICK(cpu);
//     if (cc_b(cpu)) goto L_fn_10AE8_0000E4;   /* jb 0x00E4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), cpu->ax))); /* add word ss:[bp+-0x8], ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x10] */
// L_fn_10AE8_000169:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* cmp ax, word ss:[bp+-0x14] */
//     if (cc_ae(cpu)) goto L_fn_10AE8_000174;  /* jae 0x0174 */
//     RECOMP_TICK(cpu);
//     goto L_fn_10AE8_0000D7;                  /* jmp 0x00D7 */
// L_fn_10AE8_000174:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E))); /* mov ax, word ss:[bp+-0x1E] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x32), (uint8_t)(cpu->al)); /* mov byte es:[bx+0x32], al */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(0x1)); /* mov word es:[bx+0xC], 0x1 */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10AE8_0001A9;   /* ja 0x01A9 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10AE8_0001A9:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10AE8(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA2FE, (uint16_t)(0x8)); /* mov word ds:[0xA2FE], 0x8 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10AE8(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA390, (uint16_t)(0x6)); /* mov word ds:[0xA390], 0x6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x20);              /* mov ax, 0x20 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->dx = (uint16_t)(0x7D4);             /* mov dx, 0x7D4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2EF2B(cpu);                           /* call 2EE1:011B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ds, 0xA2E6, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2E6], dx */
//     mem_write16(cpu, cpu->ds, 0xA2E4, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E4], ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA2EA, (uint16_t)(cpu->dx)); /* mov word ds:[0xA2EA], dx */
//     mem_write16(cpu, cpu->ds, 0xA2E8, (uint16_t)(cpu->ax)); /* mov word ds:[0xA2E8], ax */
//     mem_write16(cpu, cpu->ds, 0xA2E2, (uint16_t)(0xA)); /* mov word ds:[0xA2E2], 0xA */
//     mem_write16(cpu, cpu->ds, 0xA2DE, (uint16_t)(0xC8)); /* mov word ds:[0xA2DE], 0xC8 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E2)); /* push word ds:[0xA2E2] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2DE)); /* push word ds:[0xA2DE] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2EA)); /* push word ds:[0xA2EA] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xA2E8)); /* push word ds:[0xA2E8] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0ABE8(cpu);                           /* call 091D:1A18 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xA2EC, (uint16_t)(0x0)); /* mov word ds:[0xA2EC], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F17(cpu);                           /* call 0x042F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    FONTS = 0xA2EE, FONT_SIZE = 0x92,
    F_HANDLE = 0x0, F_PTR = 0x4, F_ALLOC = 0x8, F_AREA = 0xA, F_LOADED = 0xC,
    F_WIDTHS = 0x12, F_HALF_MAX = 0x32,
    ALLOC_SIZE = 0x2008, RES_NAME = 0x42CA, STACK_LIMIT = 0x3DE4,

    ARG_N = 0x6,
    FONT_PTR = -0x4,            /* far pointer to the record (offset, ds) */
    ROW_STEP = -0x6, ROW_BASE = -0x8, CELL = -0xA,
    SHEET_W = -0xC, SHEET_H = -0xE, ROW = -0x10, COL = -0x12,
    ROWS = -0x14, COLS = -0x16, GLYPH = -0x18, LINE = -0x1A,
    WIDTH = -0x1C, MAX_WIDTH = -0x1E, PIXEL = -0x22  /* far pointer */
};

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void step_local(CPU *cpu, int off, int up) { set_local(cpu, off, step16(cpu, local(cpu, off), up)); }

/* les bx, [bp+off] */
static void les_local(CPU *cpu, int off)
{
    cpu->bx = local(cpu, off);
    cpu->es = local(cpu, off + 2);
}

/* les bx, [bp-4]: ES:BX = the font record. */
static void font(CPU *cpu) { les_local(cpu, FONT_PTR); }

static uint16_t fget(CPU *cpu, uint16_t f) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + f)); }
static void fset(CPU *cpu, uint16_t f, uint16_t v) { mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + f), v); }

/* shr ax, cl / shl ax, cl with CL = 3, flags as the lift computes them. */
static void shr3(CPU *cpu)
{
    uint16_t v = cpu->ax, r = (uint16_t)(v >> 3);
    int c = (v >> 2) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((v >> 15) & 1 ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    cpu->ax = r;
}

static void shl3(CPU *cpu)
{
    uint16_t v = cpu->ax, r = (uint16_t)(v << 3);
    int c = (v >> 13) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (c ? FLAG_CF : 0) | ((((r >> 15) & 1) ^ c) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    cpu->ax = r;
}

/* imul: DX:AX = AX * v (signed), CF/OF when the high half matters. */
static void imul16(CPU *cpu, uint16_t v)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)v;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0);
}

static void far_call(CPU *cpu, void (*fn)(CPU *), uint16_t drop)
{
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, drop);
}

static void push_handle(CPU *cpu)
{
    push16(cpu, fget(cpu, F_HANDLE + 2));
    push16(cpu, fget(cpu, F_HANDLE));
}

/* One glyph line: scan columns 7 down to the current width for a set
 * pixel; the first one found sets width = column + 1. DI is the line's
 * offset in the sheet. */
static void scan_line(CPU *cpu)
{
    cpu->si = 0x7;
    font(cpu);
    cpu->ax = fget(cpu, F_PTR + 2);
    cpu->dx = fget(cpu, F_PTR);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->di);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->si);
    cpu->dx = flags_add16(cpu, cpu->dx, 0x4);       /* past the W, H header */
    set_local(cpu, PIXEL + 2, cpu->ax);
    set_local(cpu, PIXEL, cpu->dx);
    for (;;) {
        flags_cmp16(cpu, cpu->si, local(cpu, WIDTH));
        if (!cc_ge(cpu))
            break;
        les_local(cpu, PIXEL);
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0);
        if (!zf(cpu)) {
            cpu->ax = step16(cpu, cpu->si, 1);
            set_local(cpu, WIDTH, cpu->ax);
            break;
        }
        cpu->si = step16(cpu, cpu->si, 0);
        step_local(cpu, PIXEL, 0);
    }
}

static void measure_glyph(CPU *cpu)
{
    set_local(cpu, WIDTH, 0);
    cpu->di = local(cpu, CELL);
    set_local(cpu, LINE, 0);
    for (;;) {
        flags_cmp16(cpu, local(cpu, LINE), 0x8);
        if (!cc_l(cpu))
            break;
        scan_line(cpu);
        cpu->di = flags_add16(cpu, cpu->di, local(cpu, SHEET_W));
        step_local(cpu, LINE, 1);
    }
    set_local(cpu, CELL, flags_add16(cpu, local(cpu, CELL), 0x8));
    font(cpu);
    cpu->bx = flags_add16(cpu, cpu->bx, local(cpu, GLYPH));
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + WIDTH));
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + F_WIDTHS), cpu->al);
    step_local(cpu, GLYPH, 1);
    cpu->ax = local(cpu, WIDTH);
    flags_cmp16(cpu, cpu->ax, local(cpu, MAX_WIDTH));
    if (!cc_le(cpu))
        set_local(cpu, MAX_WIDTH, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void load_font(CPU *cpu)
{
    int16_t half;

    cpu->cs = SEG_10AE;
    RECOMP_ENTER("load_font");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x22);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, STACK_LIMIT), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    /* record = ds:FONTS + n * FONT_SIZE */
    cpu->ax = local(cpu, ARG_N);
    imul16(cpu, FONT_SIZE);
    cpu->ax = flags_add16(cpu, cpu->ax, FONTS);
    set_local(cpu, FONT_PTR + 2, cpu->ds);
    set_local(cpu, FONT_PTR, cpu->ax);

    /* allocate and lock the sheet buffer */
    font(cpu);
    fset(cpu, F_ALLOC, ALLOC_SIZE);
    flags_logic16(cpu, 0);                          /* xor ax, ax */
    cpu->ax = 0;
    flags_logic16(cpu, 0);                          /* xor dx, dx */
    cpu->dx = 0;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = 0x20;
    push16(cpu, cpu->ax);
    flags_logic16(cpu, 0);                          /* xor ax, ax */
    cpu->ax = 0;
    push16(cpu, cpu->ax);
    push16(cpu, fget(cpu, F_ALLOC));
    far_call(cpu, fn_2EF2B, 0xA);
    font(cpu);
    fset(cpu, F_HANDLE + 2, cpu->dx);
    fset(cpu, F_HANDLE, cpu->ax);
    push_handle(cpu);
    far_call(cpu, fn_2F498, 0x4);
    font(cpu);
    fset(cpu, F_PTR + 2, cpu->dx);
    fset(cpu, F_PTR, cpu->ax);

    /* load glyph sheet n */
    push16(cpu, local(cpu, ARG_N));
    cpu->al = 0x1;
    push16(cpu, cpu->ax);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);
    push16(cpu, fget(cpu, F_PTR + 2));
    push16(cpu, fget(cpu, F_PTR));
    push16(cpu, cpu->ds);
    cpu->ax = RES_NAME;
    push16(cpu, cpu->ax);
    far_call(cpu, fn_0E7F5, 0xE);

    /* sheet header: W, H */
    font(cpu);
    {
        uint16_t o = fget(cpu, F_PTR), sg = fget(cpu, F_PTR + 2);
        cpu->bx = o;
        cpu->es = sg;
    }
    cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
    set_local(cpu, SHEET_W, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2));
    set_local(cpu, SHEET_H, cpu->ax);
    cpu->cl = 0x3;
    shr3(cpu);
    set_local(cpu, ROWS, cpu->ax);                  /* H / 8 glyph rows */
    cpu->ax = local(cpu, SHEET_W);
    shr3(cpu);
    set_local(cpu, COLS, cpu->ax);                  /* W / 8 glyph columns */
    cpu->ax = local(cpu, SHEET_W);
    imul16(cpu, local(cpu, SHEET_H));
    font(cpu);
    fset(cpu, F_AREA, cpu->ax);
    cpu->ax = local(cpu, SHEET_W);
    shl3(cpu);
    set_local(cpu, ROW_STEP, cpu->ax);              /* 8 lines of the sheet */
    set_local(cpu, ROW_BASE, 0);
    set_local(cpu, GLYPH, 0);
    set_local(cpu, MAX_WIDTH, 0);
    set_local(cpu, ROW, 0);

    for (;;) {
        cpu->ax = local(cpu, ROW);
        flags_cmp16(cpu, cpu->ax, local(cpu, ROWS));
        if (cc_ae(cpu))
            break;
        cpu->ax = local(cpu, ROW_BASE);
        set_local(cpu, CELL, cpu->ax);
        set_local(cpu, COL, 0);
        for (;;) {
            cpu->ax = local(cpu, COL);
            flags_cmp16(cpu, cpu->ax, local(cpu, COLS));
            if (!cc_b(cpu))
                break;
            measure_glyph(cpu);
            step_local(cpu, COL, 1);
        }
        cpu->ax = local(cpu, ROW_STEP);
        set_local(cpu, ROW_BASE, flags_add16(cpu, local(cpu, ROW_BASE), cpu->ax));
        step_local(cpu, ROW, 1);
    }

    /* half the widest glyph (cwd / sub ax, dx / sar ax, 1) */
    cpu->ax = local(cpu, MAX_WIDTH);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    half = (int16_t)cpu->ax;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((half & 1) ? FLAG_CF : 0);
    flags_shift16(cpu, (uint16_t)(half >> 1));
    cpu->ax = (uint16_t)(half >> 1);
    font(cpu);
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + F_HALF_MAX), cpu->al);
    fset(cpu, F_LOADED, 1);
    push_handle(cpu);
    far_call(cpu, fn_2F5A7, 0x4);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_10AE8(CPU *cpu) { load_font(cpu); }
