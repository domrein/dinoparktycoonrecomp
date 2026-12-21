/*
 * spinner_control_handler.c - cleaned body of fn_11856 (linear 0x11856).
 *
 * Far, entry 10AE:0D76. Control type handler in the DG_CTRLS table
 * (ds:[0x42A8 + 4 * type], type 3; checked in DINOPARK.EXE). Arguments
 * at ss:[bp+0x6..0xE]: (record_off, record_seg, message, param_lo,
 * param_hi). DI keeps the message. SI = record[+4] + record[+8] - 0xD,
 * the left edge of the 13-pixel arrow column. Locals: [bp-0x2] mouse x
 * (param_lo), [bp-0x4] mouse y (param_hi), reused as a text y;
 * [bp-0x6] upper arrow colour, [bp-0x8] lower arrow colour;
 * [bp-0xC..-0xA] arrow glyph far pointer.
 * Message dispatch (signed compare tree):
 * - 0x32 (paint): record[+0xA] = 2 * fn_10F4A() (height); draw_control_frame
 *   (x, y, SI - x, h) around the value box; draw_bevel_panel_page0
 *   (SI, y, 0xD, h/2) and (SI, y + h/2, 0xD, h/2) for the two arrow
 *   buttons; draw ds:0x42D5 (0x10) at (SI + 3, y + 2) and ds:0x42D7
 *   (0x11) at (SI + 3, y + h/2 + 2) in 0xF9. Label record[+0x12..+0x14]
 *   if not 0:0: flags (+0xC) & 3 == 0 -> centred above the box at
 *   y - font height - 2; == 1 -> left of the box at x - width. Then
 *   fn_0B977 registers the hit rect (x + DG_SCROLL, y, x + w + DG_SCROLL,
 *   y + h, id, 0, 0).
 * - 0x35 (set value): restore_cursor; fill the inside of the value box
 *   (x + 1, y + 1, SI - 2 - (x + 1), h - 2) with 0xF7; draw the param
 *   far pointer right-aligned at SI - 2 - width, vertically centred;
 *   save_under_cursor unless DG_PAINTING.
 * - 1, 2, 3 (mouse): spinner_mouse. Mouse x left of SI - 8 with message 1
 *   does nothing. Otherwise the upper half (mouse y < y + h/2) on message
 *   3 calls dispatch_dialog_callback(id, 0x38, 0, 0), and on message 1
 *   sets the upper arrow colour to 0xFB; the lower half does the same
 *   with 0x39 and the lower arrow colour. Then restore_cursor, redraw
 *   both arrow glyphs in their colours, save_under_cursor.
 * - anything else: nothing.
 * Returns DX:AX = 0.
 *
 * Callers: only through the DG_CTRLS table (entry 3) and the dispatch
 * entry 0x11856; no direct call sites.
 *
 * The name spinner_control_handler is inferred from behavior (no symbols
 * or debug info). fn_11856 is a one-line shim.
 *
 * src/recomp/fn_11856_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_11856(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_11856");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_11856_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_11856_000016:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11856_000030;  /* jne 0x0030 */
//     goto L_fn_11856_0002AE;                  /* jmp 0x02AE */
// L_fn_11856_000030:;
//     if (cc_g(cpu)) goto L_fn_11856_000045;   /* jg 0x0045 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11856_00003A;  /* jne 0x003A */
//     goto L_fn_11856_0002AE;                  /* jmp 0x02AE */
// L_fn_11856_00003A:;
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_11856_000042;  /* jne 0x0042 */
//     goto L_fn_11856_0002AE;                  /* jmp 0x02AE */
// L_fn_11856_000042:;
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_000045:;
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_11856_000055;   /* je 0x0055 */
//     flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
//     if (cc_ne(cpu)) goto L_fn_11856_000052;  /* jne 0x0052 */
//     goto L_fn_11856_000213;                  /* jmp 0x0213 */
// L_fn_11856_000052:;
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_000055:;
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xF6F4 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* sub ax, word es:[bx+0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12E9A(cpu);                           /* call 0x1644 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12D38(cpu);                           /* call 0x14E2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12D38(cpu);                           /* call 0x14E2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D5);            /* mov ax, 0x42D5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D7);            /* mov ax, 0x42D7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
//     { uint16_t _r = cpu->ax & 0x3; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_11856_000130;   /* je 0x0130 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_e(cpu)) goto L_fn_11856_000197;   /* je 0x0197 */
//     goto L_fn_11856_0001D8;                  /* jmp 0x01D8 */
// L_fn_11856_000130:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
//     if (cc_ne(cpu)) goto L_fn_11856_000140;  /* jne 0x0140 */
//     goto L_fn_11856_0001D8;                  /* jmp 0x01D8 */
// L_fn_11856_000140:;
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xF6F4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov dx, word es:[bx+0x6] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0xF783 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_11856_0001D8;                  /* jmp 0x01D8 */
//     goto L_fn_11856_0001D8;                  /* jmp 0x01D8 */
// L_fn_11856_000197:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
//     if (cc_e(cpu)) goto L_fn_11856_0001D8;   /* je 0x01D8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0xF783 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     goto L_fn_11856_0001D8;                  /* jmp 0x01D8 */
// L_fn_11856_0001D8:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B977(cpu);                           /* call 0B29:06E7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_000213:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     cpu->al = (uint8_t)(0xF7);               /* mov al, 0xF7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFE)); /* add dx, 0xFFFE */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0xF783 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFE)); /* add dx, 0xFFFE */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xF6F4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov dx, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_11856_0002A3;   /* je 0x02A3 */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_0002A3:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_0002AE:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->ax & 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
//     if (cc_l(cpu)) goto L_fn_11856_0002D8;   /* jl 0x02D8 */
//     flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11856_0002D8;  /* jne 0x02D8 */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_0002D8:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* cmp dx, word ss:[bp+-0x4] */
//     if (cc_le(cpu)) goto L_fn_11856_00031A;  /* jle 0x031A */
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11856_00030C;  /* jne 0x030C */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x38);              /* mov ax, 0x38 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x0F65 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_11856_00030C:;
//     flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11856_000342;  /* jne 0x0342 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xFB)); /* mov word ss:[bp+-0x6], 0xFB */
//     goto L_fn_11856_000342;                  /* jmp 0x0342 */
//     goto L_fn_11856_000342;                  /* jmp 0x0342 */
// L_fn_11856_00031A:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11856_000338;  /* jne 0x0338 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x0F65 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
// L_fn_11856_000338:;
//     flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11856_000342;  /* jne 0x0342 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0xFB)); /* mov word ss:[bp+-0x8], 0xFB */
// L_fn_11856_000342:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x42D5)); /* mov word ss:[bp+-0xC], 0x42D5 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xA], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(0x42D7)); /* mov word ss:[bp+-0xC], 0x42D7 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF7C4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_11856_0003BD;                  /* jmp 0x03BD */
// L_fn_11856_0003BD:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Messages 1, 2 and 3 (mouse press, release, click) on the arrow column. */
static void spinner_mouse(CPU *cpu)
{
    int skip_arrows = 0;                     /* set when msg 1 lands left of the arrow column */
    cpu->ax = (uint16_t)(bp16(cpu, 0xC)); /* mov ax, word ss:[bp+0xC] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax & 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x0 */
    cpu->ax = (uint16_t)(bp16(cpu, 0xE)); /* mov ax, word ss:[bp+0xE] */
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0xF9);              /* mov ax, 0xF9 */
    set_bp16(cpu, -0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
    set_bp16(cpu, -0x6, cpu->ax); /* mov word ss:[bp+-0x6], ax */
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
    flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x2)); /* cmp ax, word ss:[bp+-0x2] */
    if (!cc_l(cpu)) {
        flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
        if (!cc_ne(cpu)) {
            skip_arrows = 1;
        }
    }
    if (!skip_arrows) {
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        flags_cmp16(cpu, cpu->dx, bp16(cpu, -0x4)); /* cmp dx, word ss:[bp+-0x4] */
        if (!cc_le(cpu)) {
            /* Upper arrow half: msg 3 sends 0x38; msg 1 highlights the upper arrow. */
            flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
            if (!cc_ne(cpu)) {
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x38);              /* mov ax, 0x38 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_127BB);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
            }
            flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
            if (!cc_ne(cpu)) {
                set_bp16(cpu, -0x6, 0xFB); /* mov word ss:[bp+-0x6], 0xFB */
            }
        } else {
            /* Lower arrow half: msg 3 sends 0x39; msg 1 highlights the lower arrow. */
            flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
            if (!cc_ne(cpu)) {
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x39);              /* mov ax, 0x39 */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_127BB);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
            }
            flags_cmp16(cpu, cpu->di, 0x1);          /* cmp di, 0x1 */
            if (!cc_ne(cpu)) {
                set_bp16(cpu, -0x8, 0xFB); /* mov word ss:[bp+-0x8], 0xFB */
            }
        }
        far_call(cpu, SEG_10AE, fn_06A12);
        set_bp16(cpu, -0xA, cpu->ds); /* mov word ss:[bp+-0xA], ds */
        set_bp16(cpu, -0xC, 0x42D5); /* mov word ss:[bp+-0xC], 0x42D5 */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
        set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
        cpu->al = (uint8_t)(bp8(cpu, -0x6)); /* mov al, byte ss:[bp+-0x6] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
        push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_1101A);
        pop_args(cpu, 0xC); /* add sp, 0xC */
        set_bp16(cpu, -0xA, cpu->ds); /* mov word ss:[bp+-0xA], ds */
        set_bp16(cpu, -0xC, 0x42D7); /* mov word ss:[bp+-0xC], 0x42D7 */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
        set_bp16(cpu, -0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
        cpu->al = (uint8_t)(bp8(cpu, -0x8)); /* mov al, byte ss:[bp+-0x8] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, -0xA)); /* push word ss:[bp+-0xA] */
        push16(cpu, bp16(cpu, -0xC)); /* push word ss:[bp+-0xC] */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_1101A);
        pop_args(cpu, 0xC); /* add sp, 0xC */
        far_call(cpu, SEG_10AE, fn_06939);
    }
}

/* Linear 0x11856. */
void spinner_control_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_11856");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xC)); /* sub sp, 0xC */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(bp16(cpu, 0xA)); /* mov di, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (!cc_a(cpu)) {
        far_call(cpu, SEG_10AE, fn_031FF);
    }
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    /* Message dispatch (signed compare tree): 1, 2, 3 -> mouse; 0x32 -> paint; 0x35 -> set value. */
    if (!cc_ne(cpu)) {
        spinner_mouse(cpu);
    } else {
        if (cc_g(cpu)) {
            flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
            if (cc_e(cpu)) {
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_10F4A);
                cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* sub ax, word es:[bx+0x4] */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_12E9A);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
                push16(cpu, cpu->si);                    /* push si */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_12D38);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->si);                    /* push si */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_12D38);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x42D5);            /* mov ax, 0x42D5 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_1101A);
                pop_args(cpu, 0xC); /* add sp, 0xC */
                cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->ds);                    /* push ds */
                cpu->ax = (uint16_t)(0x42D7);            /* mov ax, 0x42D7 */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_1101A);
                pop_args(cpu, 0xC); /* add sp, 0xC */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* mov ax, word es:[bx+0xC] */
                { uint16_t _r = cpu->ax & 0x3; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x3 */
                { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
                if (cc_e(cpu)) {
                    /* Label placement 0: label centred above the box. */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
                    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
                    if (cc_ne(cpu)) {
                        cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                        push16(cpu, cpu->ax);                    /* push ax */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_10F4A);
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov dx, word es:[bx+0x6] */
                        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_10FD9);
                        pop_args(cpu, 0x4); /* add sp, 0x4 */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
                        push16(cpu, cpu->dx);                    /* push dx */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_1101A);
                        pop_args(cpu, 0xC); /* add sp, 0xC */
                    }
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
                    if (cc_e(cpu)) {
                        /* Label placement 1: label to the left of the box. */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
                        { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
                        if (!cc_e(cpu)) {
                            cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                            push16(cpu, cpu->ax);                    /* push ax */
                            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                            push16(cpu, cpu->ax);                    /* push ax */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
                            push16(cpu, SEG_10AE);                   /* push cs */
                            near_call(cpu, fn_10FD9);
                            pop_args(cpu, 0x4); /* add sp, 0x4 */
                            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov dx, word es:[bx+0x4] */
                            cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                            push16(cpu, cpu->dx);                    /* push dx */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
                            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
                            push16(cpu, SEG_10AE);                   /* push cs */
                            near_call(cpu, fn_1101A);
                            pop_args(cpu, 0xC); /* add sp, 0xC */
                        }
                    }
                }
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
                push16(cpu, cpu->ax);                    /* push ax */
                far_call(cpu, SEG_10AE, fn_0B977);
                pop_args(cpu, 0xE); /* add sp, 0xE */
            } else {
                flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
                if (!cc_ne(cpu)) {
                    far_call(cpu, SEG_10AE, fn_06A12);
                    cpu->al = (uint8_t)(0xF7);               /* mov al, 0xF7 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFE)); /* add ax, 0xFFFE */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFE)); /* add dx, 0xFFFE */
                    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    far_call(cpu, SEG_10AE, fn_0FA1E);
                    pop_args(cpu, 0xC); /* add sp, 0xC */
                    push16(cpu, bp16(cpu, 0xE)); /* push word ss:[bp+0xE] */
                    push16(cpu, bp16(cpu, 0xC)); /* push word ss:[bp+0xC] */
                    push16(cpu, SEG_10AE);                   /* push cs */
                    near_call(cpu, fn_10FD9);
                    pop_args(cpu, 0x4); /* add sp, 0x4 */
                    cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
                    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFE)); /* add dx, 0xFFFE */
                    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                    set_bp16(cpu, -0x2, cpu->dx); /* mov word ss:[bp+-0x2], dx */
                    cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, SEG_10AE);                   /* push cs */
                    near_call(cpu, fn_10F4A);
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                    cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov dx, word es:[bx+0x6] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    push16(cpu, cpu->dx);                    /* push dx */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
                    cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
                    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
                    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
                    push16(cpu, bp16(cpu, 0xE)); /* push word ss:[bp+0xE] */
                    push16(cpu, bp16(cpu, 0xC)); /* push word ss:[bp+0xC] */
                    push16(cpu, SEG_10AE);                   /* push cs */
                    near_call(cpu, fn_1101A);
                    pop_args(cpu, 0xC); /* add sp, 0xC */
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
                    if (cc_e(cpu)) {
                        far_call(cpu, SEG_10AE, fn_06939);
                    }
                }
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
            if (!cc_ne(cpu)) {
                spinner_mouse(cpu);
            } else {
                flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                if (!cc_ne(cpu)) {
                    spinner_mouse(cpu);
                }
            }
        }
    }
    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
    }

/* 0x11856: address shim for existing call sites. */
void fn_11856(CPU *cpu) { spinner_control_handler(cpu); }
