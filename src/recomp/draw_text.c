/*
 * draw_text.c - cleaned body of fn_11049 (linear 0x11049).
 *
 * Far, C convention. Entry 10AE:0569. Arguments: [bp+6]:[bp+8] far string
 * (offset advanced in place), [bp+0xA] x (SI), [bp+0xC] y, [bp+0xE] mode,
 * [bp+0x10] style byte, [bp+0x12] maximum count (DI). Returns AX = x after
 * the last glyph drawn (the start x when nothing is drawn).
 *
 * Locals: [bp-0xA] text width from fn_10F77 (string, max count); [bp-0xE]
 * far glyph routine, ds:[0xA28E]:[0xA290] unless the mode replaces it;
 * [bp-2] = 2, or 3 when the style byte is non-zero; [bp-4] = 0; [bp-8]:[bp-6]
 * target (offset or window index : segment); [bp-0x12] far font pointer from
 * ds:[0xA2DA]:[0xA2DC].
 *
 * The count is the string length (far_strlen_or_zero) when that is below the
 * maximum or the maximum is 0xFFFF. Target, with the Mode X driver
 * (ds:[0xA27E] != 0), from the jump table at cs:[0x0791] for modes -2..4
 * (written here as a switch on the table word):
 *   -2 -> ds:[0xB8E1]:[0xB8E3] with glyph routine 091D:1B6B;
 *   -1 -> ds:[0xA2E8]:[0xA2EA] with glyph routine 091D:1B6B;
 *    0 -> window ds:[0x4292]; 1 -> window 1; 2 -> window 2 plus
 *    set_plane_stride(0x280); 3 -> the other of windows 0/1 (DX from cwd);
 *    4 -> window 4; any other mode -> window 2.
 * Without the driver: -1 -> ds:[0xA2E8]:[0xA2EA], 0 -> 0:0,
 * 2 -> ds:[0xA0BF]:[0xA0C1], others -> ds:[0xA0C3]:[0xA0C5].
 *
 * fn_2F498 locks the font (result stored at font+4/+6). When x > -8 and
 * x < 0x280 - width (signed), each character c is drawn with the glyph
 * routine (font+4 far, c, target, x, y, [bp-2], style, 0) and x advances by
 * font[0x12 + c] + 1; otherwise nothing is drawn. Then fn_2F5A7 unlocks the
 * font, and mode 2 calls set_plane_stride(0x140), with or without the
 * driver. 0x280 (640, world width: the clip and the stride) and 0x140 are
 * kept as in the image. The bytes after the retf are the jump table, which
 * the lift also decoded as code; they are dropped.
 *
 * The name draw_text is inferred from behavior (no symbols or debug info).
 * fn_11049 is a one-line shim.
 *
 * src/recomp/fn_11049_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_11049(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_11049");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x12)); /* sub sp, 0x12 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov di, word ss:[bp+0x12] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_11049_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_11049_000019:;
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xFF2E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA290)); /* mov ax, word ds:[0xA290] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA28E)); /* mov dx, word ds:[0xA28E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xE], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0x0); /* cmp byte ss:[bp+0x10], 0x0 */
//     if (cc_e(cpu)) goto L_fn_11049_000045;   /* je 0x0045 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0x2] */
// L_fn_11049_000045:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, cpu->ax, cpu->di);      /* cmp ax, di */
//     if (cc_b(cpu)) goto L_fn_11049_000061;   /* jb 0x0061 */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_ne(cpu)) goto L_fn_11049_000071;  /* jne 0x0071 */
// L_fn_11049_000061:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
// L_fn_11049_000071:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_11049_00007B;  /* jne 0x007B */
//     goto L_fn_11049_000127;                  /* jmp 0x0127 */
// L_fn_11049_00007B:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0xFFFE)); /* sub bx, 0xFFFE */
//     flags_cmp16(cpu, cpu->bx, 0x6);          /* cmp bx, 0x6 */
//     if (cc_be(cpu)) goto L_fn_11049_000089;  /* jbe 0x0089 */
//     goto L_fn_11049_000119;                  /* jmp 0x0119 */
// L_fn_11049_000089:;
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _t = mem_read16(cpu, SEG_10AE, (uint16_t)(cpu->bx + 0x791)); /* jmp word cs:[bx+0x791] */
//       switch (_t) {
//         case 0x0669: goto L_fn_11049_000100;
//         case 0x0650: goto L_fn_11049_0000E7;
//         case 0x05F9: goto L_fn_11049_000090;
//         case 0x0636: goto L_fn_11049_0000CD;
//         case 0x061D: goto L_fn_11049_0000B4;
//         case 0x0609: goto L_fn_11049_0000A0;
//         case 0x0643: goto L_fn_11049_0000DA;
//         default: recomp_dispatch(cpu, SEG_10AE, _t); return;
//       } }
// L_fn_11049_000090:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_0000A0:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x6], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_0000B4:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x2)); /* mov word ss:[bp+-0x8], 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_0000CD:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x1)); /* mov word ss:[bp+-0x8], 0x1 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_0000DA:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x4)); /* mov word ss:[bp+-0x8], 0x4 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_0000E7:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2EA)); /* mov ax, word ds:[0xA2EA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2E8)); /* mov dx, word ds:[0xA2E8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x91D)); /* mov word ss:[bp+-0xC], 0x91D */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1B6B)); /* mov word ss:[bp+-0xE], 0x1B6B */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000100:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E3)); /* mov ax, word ds:[0xB8E3] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xB8E1)); /* mov dx, word ds:[0xB8E1] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x91D)); /* mov word ss:[bp+-0xC], 0x91D */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(0x1B6B)); /* mov word ss:[bp+-0xE], 0x1B6B */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000119:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x2)); /* mov word ss:[bp+-0x8], 0x2 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000127:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->ax, 0xFFFF);       /* cmp ax, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_11049_000155;   /* je 0x0155 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_11049_00013A;   /* je 0x013A */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_11049_000146;   /* je 0x0146 */
//     goto L_fn_11049_000164;                  /* jmp 0x0164 */
// L_fn_11049_00013A:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000146:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000155:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2EA)); /* mov ax, word ds:[0xA2EA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2E8)); /* mov dx, word ds:[0xA2E8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     goto L_fn_11049_000171;                  /* jmp 0x0171 */
// L_fn_11049_000164:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
// L_fn_11049_000171:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2DC)); /* mov ax, word ds:[0xA2DC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA2DA)); /* mov dx, word ds:[0xA2DA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x12], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x6], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     flags_cmp16(cpu, cpu->si, 0xFFF8);       /* cmp si, 0xFFF8 */
//     if (cc_le(cpu)) goto L_fn_11049_0001FC;  /* jle 0x01FC */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* sub ax, word ss:[bp+-0xA] */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_le(cpu)) goto L_fn_11049_0001FC;  /* jle 0x01FC */
//     goto L_fn_11049_0001F5;                  /* jmp 0x01F5 */
// L_fn_11049_0001AC:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     { uint16_t _o=(uint16_t)(cpu->bp - 0xE); uint16_t _s=cpu->ss; push16(cpu,SEG_10AE); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ss:[bp+-0xE] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x14)); /* add sp, 0x14 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->bx)); /* mov al, byte es:[bx] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov al, byte es:[bx+0x12] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->ax)); /* add si, ax */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+0x6] */
// L_fn_11049_0001F5:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_11049_0001AC;  /* jne 0x01AC */
// L_fn_11049_0001FC:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x12) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x12] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x2); /* cmp word ss:[bp+0xE], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_11049_000220;  /* jne 0x0220 */
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_11049_000220:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     { long long _r = (long long)(int16_t)(mem_read16(cpu, cpu->ds, 0x650)) * (int16_t)(0x5F9); cpu->ax = (uint16_t)((uint16_t)_r); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((_r != (int16_t)_r) ? (FLAG_CF|FLAG_OF) : 0); } /* imul ax, 0x5F9 */
//     push16(cpu, cpu->es);                    /* push es */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, 0x906, 16)); /* sbb ax, 0x906 */
//     push16(cpu, cpu->es);                    /* push es */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     push16(cpu, cpu->es);                    /* push es */
//     fn_1127F(cpu); return;                   /* fallthrough 0x01127F */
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

#define DG_MODEX_DRIVER 0xA27E
#define DG_WINDOW_SEL   0x4292    /* byte */
#define DG_GLYPH_FN     0xA28E    /* far: default glyph routine */
#define DG_TEXT_FONT         0xA2DA    /* far: current font */
#define MODE_TABLE      0x0791    /* cs: jump table, modes -2..4 */
#define ALT_GLYPH_SEG   0x091D    /* glyph routine 091D:1B6B for modes -2/-1 */
#define ALT_GLYPH_OFF   0x1B6B

#define WORLD_WIDTH     0x280     /* 640: right clip and world stride */
#define SCREEN_STRIDE   0x140     /* 320 */
#define LEFT_CLIP       0xFFF8    /* -8 */

static uint16_t local16(CPU *cpu, uint16_t neg)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg));
}

static void set_local16(CPU *cpu, uint16_t neg, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v);
}

/* [bp-8] = offset / window, [bp-6] = segment. */
static void set_target(CPU *cpu, uint16_t seg, uint16_t off)
{
    set_local16(cpu, 0x6, seg);
    set_local16(cpu, 0x8, off);
}

/* mov ax, ds:[off + 2]; mov dx, ds:[off]; [bp-6] = ax; [bp-8] = dx. */
static void target_from(CPU *cpu, uint16_t off)
{
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(off + 2));
    cpu->dx = mem_read16(cpu, cpu->ds, off);
    set_target(cpu, cpu->ax, cpu->dx);
}

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

static void call_strlen(CPU *cpu)
{
    push16(cpu, arg16(cpu, 0x8));
    push16(cpu, arg16(cpu, 0x6));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_05EE3(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
}

/* les bx, [bp-0x12]: the font. */
static void les_font(CPU *cpu)
{
    cpu->bx = local16(cpu, 0x12);
    cpu->es = local16(cpu, 0x10);
}

/* les bx, [bp+6]: the string. */
static void les_string(CPU *cpu)
{
    cpu->bx = arg16(cpu, 0x6);
    cpu->es = arg16(cpu, 0x8);
}

/* Font lock / unlock: push the far word at font[0], call far. */
static void call_with_font(CPU *cpu, void (*fn)(CPU *))
{
    les_font(cpu);
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 2)));
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
}

void draw_text(CPU *cpu)
{
    uint16_t target;

    cpu->cs = SEG_10AE;
    RECOMP_ENTER("draw_text");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x12);  /* locals: see the header */
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg16(cpu, 0xA);                  /* x */
    cpu->di = arg16(cpu, 0x12);                 /* maximum count */
    stack_check(cpu, SEG_10AE);

    /* Width of the text (push cs / call near). */
    push16(cpu, cpu->di);
    push16(cpu, arg16(cpu, 0x8));
    push16(cpu, arg16(cpu, 0x6));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_10F77(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 6);
    set_local16(cpu, 0xA, cpu->ax);

    cpu->ax = mem_read16(cpu, cpu->ds, DG_GLYPH_FN + 2);
    cpu->dx = mem_read16(cpu, cpu->ds, DG_GLYPH_FN);
    set_local16(cpu, 0xC, cpu->ax);
    set_local16(cpu, 0xE, cpu->dx);
    set_local16(cpu, 0x2, 2);
    flags_cmp8(cpu, mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)), 0);
    if (mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)) != 0)
        set_local16(cpu, 0x2, inc16(cpu, local16(cpu, 0x2)));
    set_local16(cpu, 0x4, 0);

    /* Count: the string length when it is below the maximum, or when the
     * maximum is 0xFFFF. */
    call_strlen(cpu);
    flags_cmp16(cpu, cpu->ax, cpu->di);
    if (cc_b(cpu)) {
        call_strlen(cpu);
        cpu->di = cpu->ax;
    } else {
        flags_cmp16(cpu, cpu->di, 0xFFFF);
        if (cpu->di == 0xFFFF) {
            call_strlen(cpu);
            cpu->di = cpu->ax;
        }
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER), 0);
    if (mem_read16(cpu, cpu->ds, DG_MODEX_DRIVER) != 0) {
        cpu->bx = flags_sub16(cpu, arg16(cpu, 0xE), 0xFFFE);   /* mode + 2 */
        flags_cmp16(cpu, cpu->bx, 6);
        if (!cc_be(cpu)) {
            set_target(cpu, 0, 2);
        } else {
            cpu->bx = shl16(cpu, cpu->bx, 1);
            target = mem_read16(cpu, SEG_10AE, (uint16_t)(cpu->bx + MODE_TABLE));
            switch (target) {
            case 0x0669:                        /* mode -2 */
                target_from(cpu, 0xB8E1);
                set_local16(cpu, 0xC, ALT_GLYPH_SEG);
                set_local16(cpu, 0xE, ALT_GLYPH_OFF);
                break;
            case 0x0650:                        /* mode -1 */
                target_from(cpu, 0xA2E8);
                set_local16(cpu, 0xC, ALT_GLYPH_SEG);
                set_local16(cpu, 0xE, ALT_GLYPH_OFF);
                break;
            case 0x05F9:                        /* mode 0: the selected window */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                set_target(cpu, 0, cpu->ax);
                break;
            case 0x0636:                        /* mode 1 */
                set_target(cpu, 0, 1);
                break;
            case 0x061D:                        /* mode 2: the 640-wide world */
                set_target(cpu, 0, 2);
                call_set_plane_stride(cpu, WORLD_WIDTH);
                break;
            case 0x0609:                        /* mode 3: the other of windows 0/1 */
                cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
                cpu->ah = 0;
                cpu->ax = flags_sub16(cpu, 0, cpu->ax);             /* neg */
                cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
                cpu->ax = inc16(cpu, cpu->ax);
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;          /* cwd */
                set_target(cpu, cpu->dx, cpu->ax);
                break;
            case 0x0643:                        /* mode 4 */
                set_target(cpu, 0, 4);
                break;
            default:
                recomp_dispatch(cpu, SEG_10AE, target);
                return;
            }
        }
    } else {
        cpu->ax = arg16(cpu, 0xE);
        flags_cmp16(cpu, cpu->ax, 0xFFFF);
        if (cpu->ax == 0xFFFF) {
            target_from(cpu, 0xA2E8);
        } else {
            flags_logic16(cpu, cpu->ax);
            if (cpu->ax == 0) {
                set_target(cpu, 0, 0);
            } else {
                flags_cmp16(cpu, cpu->ax, 2);
                if (cpu->ax == 2)
                    target_from(cpu, 0xA0BF);
                else
                    target_from(cpu, 0xA0C3);
            }
        }
    }

    /* Font: lock it; the result goes to font+4/+6. */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_TEXT_FONT + 2);
    cpu->dx = mem_read16(cpu, cpu->ds, DG_TEXT_FONT);
    set_local16(cpu, 0x10, cpu->ax);
    set_local16(cpu, 0x12, cpu->dx);
    call_with_font(cpu, fn_2F498);
    les_font(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 6), cpu->dx);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 4), cpu->ax);

    /* Draw only when the whole text fits: x > -8 and x < 640 - width. */
    flags_cmp16(cpu, cpu->si, LEFT_CLIP);
    if (!cc_le(cpu)) {
        cpu->ax = flags_sub16(cpu, WORLD_WIDTH, local16(cpu, 0xA));
        flags_cmp16(cpu, cpu->ax, cpu->si);
        if (!cc_le(cpu)) {
            for (;;) {
                cpu->ax = cpu->di;
                cpu->di = dec16(cpu, cpu->di);
                flags_logic16(cpu, cpu->ax);
                RECOMP_TICK(cpu);
                if (cpu->ax == 0)
                    break;
                push16(cpu, local16(cpu, 0x4));
                cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
                cpu->ah = 0;
                push16(cpu, cpu->ax);           /* style */
                push16(cpu, local16(cpu, 0x2));
                push16(cpu, arg16(cpu, 0xC));   /* y */
                push16(cpu, cpu->si);           /* x */
                push16(cpu, local16(cpu, 0x6));
                push16(cpu, local16(cpu, 0x8));
                les_string(cpu);
                cpu->al = mem_read8(cpu, cpu->es, cpu->bx);
                cpu->ah = 0;
                push16(cpu, cpu->ax);           /* character */
                les_font(cpu);
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 6)));
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 4)));
                push16(cpu, SEG_10AE);
                push16(cpu, 0xFFFF);
                dispatch_far(cpu, local16(cpu, 0xC), local16(cpu, 0xE));
                cpu->sp = flags_add16(cpu, cpu->sp, 0x14);
                /* x += font[0x12 + c] + 1; next character. */
                les_string(cpu);
                cpu->al = mem_read8(cpu, cpu->es, cpu->bx);
                cpu->ah = 0;
                les_font(cpu);
                cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
                cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12));
                cpu->ah = 0;
                cpu->ax = inc16(cpu, cpu->ax);
                cpu->si = flags_add16(cpu, cpu->si, cpu->ax);
                mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6), inc16(cpu, arg16(cpu, 0x6)));
            }
        }
    }

    call_with_font(cpu, fn_2F5A7);
    flags_cmp16(cpu, arg16(cpu, 0xE), 2);
    if (arg16(cpu, 0xE) == 2)
        call_set_plane_stride(cpu, SCREEN_STRIDE);

    cpu->ax = cpu->si;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_11049(CPU *cpu) { draw_text(cpu); }
