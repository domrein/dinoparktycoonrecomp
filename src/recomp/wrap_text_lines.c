/*
 * wrap_text_lines.c - cleaned body of fn_1127F (linear 0x1127F).
 *
 * Far, entry 10AE:079F. Callers: fn_11049's lifted body falls through into
 * it (recomp_008.c:2598), two near-call sites with push cs (recomp_008.c
 * :5713, :6003), one far call (recomp_012.c:6852), and the dispatch table;
 * the test compares everything.
 *
 * Word-wraps a NUL-terminated string in place into lines that fit a pixel
 * width, using the font routines fn_10F77 (pixel width of n characters)
 * and fn_10F4A (line height).
 *
 *   [bp+6]/[bp+8]     text far pointer; line ends are written as NULs
 *   [bp+0xA]          far pointer to a word array: start offset of each line
 *                     (relative to the text)
 *   [bp+0xE]          far pointer to a word array: length of each line
 *                     (trailing bytes <= 0x20, signed, trimmed)
 *   [bp+0x12]         far pointer to a word: in, the maximum width (0 means
 *                     0xC8 = 200 pixels); out, the widest line
 *   [bp+0x16]         far pointer to a word: out, total height =
 *                     (fn_10F4A() + 1) * lines (IMUL)
 *   [bp+0x1A]         far pointer to a word: out, the line count
 *
 * Per line: skip leading spaces; record the start; grow the line a word at
 * a time (a word ends at NUL or a byte <= 0x20, signed) while its width
 * stays <= the maximum, stopping at '\n' or NUL. If not even the first
 * word fits, the line is cut a character at a time until it is <= 200
 * pixels (the literal 0xC8, not the maximum). The byte after the line
 * becomes NUL (unless it already is), the length is trimmed of trailing
 * blanks, and the widest width is kept.
 *
 * Dead code dropped: two jmps that follow another jmp (unreachable), and a
 * tail after the final retf (stack check, then return ds:[0xA2D8]:[0xA2D6])
 * that no jump, dispatch entry or Ghidra function reaches. See
 * "Deviations from original" in docs/examples/fn_1127F.md.
 *
 * Widescreen: 0xC8 (200) here is a text width in pixels (the default wrap
 * width and the hard cut limit), not the screen height. Unchanged.
 *
 * src/recomp/fn_1127F_test.c runs a verbatim lifted copy beside this body
 * with fn_031FF, fn_10F77 and fn_10F4A stubbed and recorded.
 *
 * The name wrap_text_lines is inferred from behavior. fn_1127F is a
 * one-line shim.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1127F(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1127F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1127F_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1127F_000013:;
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x0); /* cmp word es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1127F_000026;   /* je 0x0026 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     goto L_fn_1127F_00002B;                  /* jmp 0x002B */
// L_fn_1127F_000026:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0xC8)); /* mov word ss:[bp+-0xA], 0xC8 */
// L_fn_1127F_00002B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_1127F_000143;                  /* jmp 0x0143 */
//     goto L_fn_1127F_000047;                  /* jmp 0x0047 */
// L_fn_1127F_000044:;
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_1127F_000047:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_1127F_000044;   /* je 0x0044 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* sub ax, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
// L_fn_1127F_000064:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x8], si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0xA); /* cmp byte es:[bx], 0xA */
//     if (cc_e(cpu)) goto L_fn_1127F_0000A9;   /* je 0x00A9 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_1127F_0000A9;   /* je 0x00A9 */
// L_fn_1127F_00007F:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1127F_000096;   /* je 0x0096 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov bx, word ss:[bp+-0x4] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->si)); /* add bx, si */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20); /* cmp byte es:[bx], 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1127F_00007F;   /* jg 0x007F */
// L_fn_1127F_000096:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xFCF8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp ax, word ss:[bp+-0xA] */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1127F_000064;  /* jle 0x0064 */
// L_fn_1127F_0000A9:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)), 0x0); /* cmp word ss:[bp+-0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1127F_0000B7;   /* je 0x00B7 */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov si, word ss:[bp+-0x8] */
//     goto L_fn_1127F_0000CA;                  /* jmp 0x00CA */
//     goto L_fn_1127F_0000B7;                  /* jmp 0x00B7 */
// L_fn_1127F_0000B6:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec si */
// L_fn_1127F_0000B7:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xFCF8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     flags_cmp16(cpu, cpu->ax, 0xC8);         /* cmp ax, 0xC8 */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_1127F_0000B6;   /* jg 0x00B6 */
// L_fn_1127F_0000CA:;
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xFCF8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* add word ss:[bp+-0x4], si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1127F_0000EE;   /* je 0x00EE */
//     mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(0x0)); /* mov byte es:[bx], 0x0 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x4] */
// L_fn_1127F_0000EE:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->si)); /* mov word es:[bx], si */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
//     goto L_fn_1127F_000114;                  /* jmp 0x0114 */
// L_fn_1127F_000108:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx] */
// L_fn_1127F_000114:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* add ax, word es:[bx] */
//     cpu->es = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov es, word ss:[bp+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* add ax, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 0x1)), 0x20); /* cmp byte es:[bx+-0x1], 0x20 */
//     RECOMP_TICK(cpu);
//     if (cc_le(cpu)) goto L_fn_1127F_000108;  /* jle 0x0108 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x12] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* cmp ax, word ss:[bp+-0x6] */
//     if (cc_ge(cpu)) goto L_fn_1127F_000143;  /* jge 0x0143 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
// L_fn_1127F_000143:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x0); /* cmp byte es:[bx], 0x0 */
//     if (cc_e(cpu)) goto L_fn_1127F_00014F;   /* je 0x014F */
//     RECOMP_TICK(cpu);
//     goto L_fn_1127F_000047;                  /* jmp 0x0047 */
// L_fn_1127F_00014F:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x1A)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x1A) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x1A] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->di)); /* mov word es:[bx], di */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xFCCB */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x16] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(cpu->ax)); /* mov word es:[bx], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1127F_000173;   /* ja 0x0173 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1127F_000173:;
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D8)); /* mov dx, word ds:[0xA2D8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2D6)); /* mov ax, word ds:[0xA2D6] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    CUR_OFF = -0x4, CUR_SEG = -0x2,    /* scan pointer into the text */
    LAST_FIT = -0x8,                   /* length that last fitted */
    LINE_W = -0x6,                     /* width of the line just closed */
    MAX_W = -0xA
};

static uint16_t arg(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_arg(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }

/* les bx, ss:[bp+off] */
static void les_bx(CPU *cpu, int off)
{
    cpu->bx = arg(cpu, off);
    cpu->es = arg(cpu, off + 2);
}

/* INC/DEC: ADD/SUB 1 with CF kept. */
static uint16_t step16(CPU *cpu, uint16_t v, int up)
{
    int carry = cf(cpu);
    v = up ? flags_add16(cpu, v, 1) : flags_sub16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

/* ax = di << 1 (SHL flags). */
static void index_di(CPU *cpu)
{
    uint16_t v = cpu->di;
    uint16_t r = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
        ((((r >> 15) & 1) ^ carry) ? FLAG_OF : 0));
    flags_shift16(cpu, r);
    cpu->ax = r;
}

/* es:bx = &array[di] for the word array whose far pointer is at [bp+off]. */
static void array_slot(CPU *cpu, int off)
{
    index_di(cpu);
    les_bx(cpu, off);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
}

/* Byte at cur + si (les bx, cur / add bx, si). */
static uint8_t cur_byte_si(CPU *cpu)
{
    les_bx(cpu, CUR_OFF);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
    return mem_read8(cpu, cpu->es, cpu->bx);
}

/* Same byte, re-read with mov bx, cur_off / add bx, si (ES unchanged). */
static uint8_t cur_byte_si_again(CPU *cpu)
{
    cpu->bx = arg(cpu, CUR_OFF);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->si);
    return mem_read8(cpu, cpu->es, cpu->bx);
}

/* AX = fn_10F77(cur, si): pixel width of si characters at cur. */
static void text_width(CPU *cpu)
{
    push16(cpu, cpu->si);
    push16(cpu, arg(cpu, CUR_SEG));
    push16(cpu, arg(cpu, CUR_OFF));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_10F77(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 6);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void wrap_text_lines(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("wrap_text_lines");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    cpu->di = 0;                                   /* line count */
    flags_logic16(cpu, cpu->di);

    /* Maximum width: *[bp+0x12], or 200 pixels when 0. Then reset it to
     * collect the widest line. */
    les_bx(cpu, 0x12);
    flags_cmp16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0);
    if (!zf(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
        set_arg(cpu, MAX_W, cpu->ax);
    } else {
        set_arg(cpu, MAX_W, 0xC8);                 /* 200 px, a text width */
    }
    les_bx(cpu, 0x12);
    mem_write16(cpu, cpu->es, cpu->bx, 0);

    cpu->ax = arg(cpu, 8);
    cpu->dx = arg(cpu, 6);
    set_arg(cpu, CUR_SEG, cpu->ax);
    set_arg(cpu, CUR_OFF, cpu->dx);

    for (;;) {
        les_bx(cpu, CUR_OFF);
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0);
        if (zf(cpu))
            break;

        /* Skip leading spaces. */
        for (;;) {
            les_bx(cpu, CUR_OFF);
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0x20);
            if (!zf(cpu))
                break;
            set_arg(cpu, CUR_OFF, step16(cpu, arg(cpu, CUR_OFF), 1));
        }

        /* starts[di] = cur - text */
        array_slot(cpu, 0xA);
        cpu->ax = flags_sub16(cpu, arg(cpu, CUR_OFF), arg(cpu, 6));
        mem_write16(cpu, cpu->es, cpu->bx, cpu->ax);

        /* Grow a word at a time while the width fits. */
        cpu->si = 0;
        flags_logic16(cpu, cpu->si);
        for (;;) {
            set_arg(cpu, LAST_FIT, cpu->si);
            flags_cmp8(cpu, cur_byte_si(cpu), 0xA);
            if (zf(cpu))
                break;                             /* newline */
            cpu->al = cur_byte_si_again(cpu);
            cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
            flags_logic16(cpu, cpu->ax);
            if (cpu->ax == 0)
                break;                             /* end of text */
            do {                                   /* to the end of this word */
                cpu->si = step16(cpu, cpu->si, 1);
                flags_cmp8(cpu, cur_byte_si(cpu), 0);
                if (zf(cpu))
                    break;
                flags_cmp8(cpu, cur_byte_si_again(cpu), 0x20);
            } while (cc_g(cpu));
            text_width(cpu);
            flags_cmp16(cpu, cpu->ax, arg(cpu, MAX_W));
            if (!cc_le(cpu))
                break;                             /* too wide */
        }

        flags_cmp16(cpu, arg(cpu, LAST_FIT), 0);
        if (!zf(cpu)) {
            cpu->si = arg(cpu, LAST_FIT);
        } else {
            /* Not even one word fits: cut until <= 200 px. */
            for (;;) {
                text_width(cpu);
                flags_cmp16(cpu, cpu->ax, 0xC8);
                if (!cc_g(cpu))
                    break;
                cpu->si = step16(cpu, cpu->si, 0);
            }
        }

        /* Close the line. */
        text_width(cpu);
        set_arg(cpu, LINE_W, cpu->ax);
        set_arg(cpu, CUR_OFF, flags_add16(cpu, arg(cpu, CUR_OFF), cpu->si));
        les_bx(cpu, CUR_OFF);
        flags_cmp8(cpu, mem_read8(cpu, cpu->es, cpu->bx), 0);
        if (!zf(cpu)) {
            mem_write8(cpu, cpu->es, cpu->bx, 0);
            set_arg(cpu, CUR_OFF, step16(cpu, arg(cpu, CUR_OFF), 1));
        }

        /* lengths[di] = si, then trim trailing blanks (signed <= 0x20). */
        array_slot(cpu, 0xE);
        mem_write16(cpu, cpu->es, cpu->bx, cpu->si);
        array_slot(cpu, 0xA);
        cpu->si = mem_read16(cpu, cpu->es, cpu->bx);    /* start offset */
        for (;;) {
            array_slot(cpu, 0xE);
            cpu->ax = flags_add16(cpu, cpu->si, mem_read16(cpu, cpu->es, cpu->bx));
            cpu->es = arg(cpu, 8);
            cpu->ax = flags_add16(cpu, cpu->ax, arg(cpu, 6));
            cpu->bx = cpu->ax;
            flags_cmp8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx - 1)), 0x20);
            if (!cc_le(cpu))
                break;
            array_slot(cpu, 0xE);
            mem_write16(cpu, cpu->es, cpu->bx, step16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0));
        }

        cpu->di = step16(cpu, cpu->di, 1);

        /* Keep the widest line. */
        les_bx(cpu, 0x12);
        cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
        flags_cmp16(cpu, cpu->ax, arg(cpu, LINE_W));
        if (!cc_ge(cpu)) {
            cpu->ax = arg(cpu, LINE_W);
            mem_write16(cpu, cpu->es, cpu->bx, cpu->ax);
        }
    }

    /* Line count and total height. */
    les_bx(cpu, 0x1A);
    mem_write16(cpu, cpu->es, cpu->bx, cpu->di);
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_10F4A(cpu);
    cpu->ax = step16(cpu, cpu->ax, 1);
    {
        int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->di;
        cpu->ax = (uint16_t)r;
        cpu->dx = (uint16_t)((uint32_t)r >> 16);
        cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
            ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0));
    }
    les_bx(cpu, 0x16);
    mem_write16(cpu, cpu->es, cpu->bx, cpu->ax);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_1127F(CPU *cpu) { wrap_text_lines(cpu); }
