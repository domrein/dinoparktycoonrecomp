/*
 * list_control_handler.c - cleaned body of fn_11C1D (linear 0x11C1D).
 *
 * Far, entry 10AE:113D. Control type handler in the DG_CTRLS table
 * (ds:[0x42A8 + 4 * type], type 5; checked in DINOPARK.EXE). Arguments
 * at ss:[bp+0x6..0xE]: (record_off, record_seg, message, param_lo,
 * param_hi). DI = record[+4] + record[+8] - 0xD, the left edge of the
 * 13-pixel arrow column. Locals: [bp-0x8] row height (fn_10F4A() + 2);
 * [bp-0x2] text x / mouse x; [bp-0x4] text y / mouse y; [bp-0x6] text
 * colour; [bp-0xA] end row; [bp-0xC] row width; [bp-0x10..-0xE] arrow
 * glyph far pointer; [bp-0x74..-0xD] a copy of the row text.
 * The list keeps its state in DGROUP: ds:[0xA412] control id,
 * ds:[0xA414] item count, ds:[0xA416] selected item, ds:[0xA418] first
 * visible item, ds:[0xA41A] visible rows, ds:[0xA41C..0xA41E] far
 * pointer to the 0:0-terminated array of item string far pointers,
 * ds:[0xA420] 1 while the arrow column is shown, ds:[0x9ABB].
 * Message dispatch (signed compare tree):
 * - 0x32 (init/paint): id = record[+2]; count, selection, top, item
 *   pointer and arrow flag cleared; record[+0xA] (h) shrunk by 2 and
 *   then by 1 until it is a multiple of the row height; visible rows =
 *   h / row height; h restored (+2). With the Mode X driver
 *   (ds:[0xA27E] != 0) record[+4] (x) is moved left until it is a
 *   multiple of 4, DI recomputed, then DI moved left (record[+8] w
 *   shrunk) until DI is a multiple of 4. Title record[+0x12..+0x14] if
 *   not 0:0: drawn centred over the width at y - row height. fn_0B977
 *   registers the hit rect, then send_control_message(id, 0x3C, 0, 0).
 * - 0x35 (set items): restore_cursor; item pointer = param pair; count
 *   = items before the 0:0 terminator; selection and top = 0; falls
 *   into 0x3C.
 * - 0x3C (redraw): restore_cursor; DI = x + w; arrow flag = 0. If count
 *   > visible rows: DI -= 0xD, draw the up and down arrow buttons
 *   (draw_bevel_panel_page0, glyphs ds:0x42D5 / ds:0x42D7), send
 *   send_control_message(id, 2, DI, y) and (id, 2, DI, y + h/2), arrow
 *   flag = 1. draw_control_frame(x, y, DI - x, h). Draw rows from top
 *   while row < min(top + visible, count): the selected row gets a 0xF9
 *   fill and is drawn in 0xF7, others in 0xF9; each item string is
 *   copied to the local buffer and trailing characters are cut until
 *   its width fits the row width - 4. save_under_cursor unless
 *   DG_PAINTING.
 * - 0x36 (set selection): selection = param_lo; if the selection
 *   (32-bit param) is below top or at/after top + visible rows, top =
 *   param_lo; send_control_message(id, 0x3C, 0, 0).
 * - 1, 2, 3 (mouse): list_mouse. If the arrow column is shown and mouse
 *   x > DI - 8: up half (mouse y < y + h/2) or down half. On message 3
 *   the up arrow scrolls up a page (top -= visible, or 0) unless top is
 *   0, the down arrow scrolls down a page unless top + visible reaches
 *   count - 1; both set selection = top, ds:[0x9ABB] = 1,
 *   send_control_message(id, 0x3C) and dispatch_dialog_callback(id,
 *   0x36, selection). On messages 1 and 2 the arrow glyph is redrawn in
 *   0xFB (message 1) or 0xF9 by list_arrow_redraw. Otherwise (row area)
 *   message 3 selects top + (mouse y - y - 1) / row height, clamped to
 *   count - 1, and sends 0x3C and the 0x36 callback.
 * - anything else: nothing.
 * Returns DX:AX = 0.
 *
 * Callers: only through the DG_CTRLS table (entry 5) and the dispatch
 * entry 0x11C1D; no direct call sites.
 *
 * The name list_control_handler is inferred from behavior (no symbols or
 * debug info). fn_11C1D is a one-line shim.
 *
 * src/recomp/fn_11C1D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_11C1D(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_11C1D");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x74)); /* sub sp, 0x74 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_11C1D_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_11C1D_000013:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xF32D */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
//     if (cc_e(cpu)) goto L_fn_11C1D_00006D;   /* je 0x006D */
//     if (cc_g(cpu)) goto L_fn_11C1D_000052;   /* jg 0x0052 */
//     flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_00003F;  /* jne 0x003F */
//     goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
// L_fn_11C1D_00003F:;
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_000047;  /* jne 0x0047 */
//     goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
// L_fn_11C1D_000047:;
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_00004F;  /* jne 0x004F */
//     goto L_fn_11C1D_0004A3;                  /* jmp 0x04A3 */
// L_fn_11C1D_00004F:;
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_000052:;
//     flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_00005A;  /* jne 0x005A */
//     goto L_fn_11C1D_0001B6;                  /* jmp 0x01B6 */
// L_fn_11C1D_00005A:;
//     flags_cmp16(cpu, cpu->ax, 0x36);         /* cmp ax, 0x36 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_000062;  /* jne 0x0062 */
//     goto L_fn_11C1D_000457;                  /* jmp 0x0457 */
// L_fn_11C1D_000062:;
//     flags_cmp16(cpu, cpu->ax, 0x3C);         /* cmp ax, 0x3C */
//     if (cc_ne(cpu)) goto L_fn_11C1D_00006A;  /* jne 0x006A */
//     goto L_fn_11C1D_0001EE;                  /* jmp 0x01EE */
// L_fn_11C1D_00006A:;
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_00006D:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ds, 0xA412, (uint16_t)(cpu->ax)); /* mov word ds:[0xA412], ax */
//     mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(0x0)); /* mov word ds:[0xA414], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
//     mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(0x0)); /* mov word ds:[0xA41E], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(0x0)); /* mov word ds:[0xA41C], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* sub word es:[bx+0xA], 0x2 */
//     goto L_fn_11C1D_0000A5;                  /* jmp 0x00A5 */
// L_fn_11C1D_00009E:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xA] */
// L_fn_11C1D_0000A5:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00AD; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_11C1D_00009E;  /* jne 0x009E */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00B9; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ds, 0xA41A, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41A], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* add word es:[bx+0xA], 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_e(cpu)) goto L_fn_11C1D_00010B;   /* je 0x010B */
//     goto L_fn_11C1D_0000D4;                  /* jmp 0x00D4 */
// L_fn_11C1D_0000CD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x4] */
// L_fn_11C1D_0000D4:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00DF; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_11C1D_0000CD;  /* jne 0x00CD */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     goto L_fn_11C1D_0000FF;                  /* jmp 0x00FF */
// L_fn_11C1D_0000F7:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
// L_fn_11C1D_0000FF:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0105; recomp_div0("idiv16"); } } /* idiv bx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_11C1D_0000F7;  /* jne 0x00F7 */
// L_fn_11C1D_00010B:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
//     if (cc_e(cpu)) goto L_fn_11C1D_000162;   /* je 0x0162 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)))); /* sub ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* push word es:[bx+0x14] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* push word es:[bx+0x12] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0xF3BC */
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
//     fn_1101A(cpu);                           /* call 0xF3FD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
// L_fn_11C1D_000162:;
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
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_0001B6:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41E], ax */
//     mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(cpu->dx)); /* mov word ds:[0xA41C], dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_11C1D_0001CD;                  /* jmp 0x01CD */
// L_fn_11C1D_0001CC:;
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_11C1D_0001CD:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_11C1D_0001CC;  /* jne 0x01CC */
//     mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(cpu->si)); /* mov word ds:[0xA414], si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
// L_fn_11C1D_0001EE:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
//     if (cc_g(cpu)) goto L_fn_11C1D_000212;   /* jg 0x0212 */
//     goto L_fn_11C1D_000341;                  /* jmp 0x0341 */
// L_fn_11C1D_000212:;
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xD)); /* sub di, 0xD */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, cpu->di);                    /* push di */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12D38(cpu);                           /* call 0x111B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0246; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D5);            /* mov ax, 0x42D5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF3FD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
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
//     push16(cpu, cpu->di);                    /* push di */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12D38(cpu);                           /* call 0x111B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x02B5; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D7);            /* mov ax, 0x42D7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF3FD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x1)); /* mov word ds:[0xA420], 0x1 */
// L_fn_11C1D_000341:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* sub ax, word es:[bx+0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_12E9A(cpu);                           /* call 0x127D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
//     if (cc_le(cpu)) goto L_fn_11C1D_00038F;  /* jle 0x038F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_11C1D_00038F:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov si, word ds:[0xA418] */
//     goto L_fn_11C1D_00043A;                  /* jmp 0x043A */
// L_fn_11C1D_000396:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x6], 0xF9 */
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA416)); /* cmp si, word ds:[0xA416] */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0003C9;  /* jne 0x03C9 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF7)); /* mov word ss:[bp+-0x6], 0xF7 */
// L_fn_11C1D_0003C9:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_000404;                  /* jmp 0x0404 */
// L_fn_11C1D_0003EB:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05EE3(cpu);                           /* call 0000:5EE3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea dx, word ss:[bp+-0x74] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
// L_fn_11C1D_000404:;
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0xF3BC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov dx, word ss:[bp+-0xC] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_11C1D_0003EB;   /* jg 0x03EB */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF3FD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->ax))); /* add word ss:[bp+-0x4], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_11C1D_00043A:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* cmp si, word ss:[bp+-0xA] */
//     if (cc_ge(cpu)) goto L_fn_11C1D_000442;  /* jge 0x0442 */
//     RECOMP_TICK(cpu);
//     goto L_fn_11C1D_000396;                  /* jmp 0x0396 */
// L_fn_11C1D_000442:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
//     if (cc_e(cpu)) goto L_fn_11C1D_00044C;   /* je 0x044C */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_00044C:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_000457:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp dx, word ss:[bp+0xE] */
//     if (cc_g(cpu)) goto L_fn_11C1D_000481;   /* jg 0x0481 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_00046D;  /* jne 0x046D */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
//     if (cc_a(cpu)) goto L_fn_11C1D_000481;   /* ja 0x0481 */
// L_fn_11C1D_00046D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* cmp dx, word ss:[bp+0xE] */
//     if (cc_g(cpu)) goto L_fn_11C1D_000487;   /* jg 0x0487 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_000481;  /* jne 0x0481 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* cmp ax, word ss:[bp+0xC] */
//     if (cc_a(cpu)) goto L_fn_11C1D_000487;   /* ja 0x0487 */
// L_fn_11C1D_000481:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
// L_fn_11C1D_000487:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_0004A3:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->ax & 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA420), 0x0); /* cmp word ds:[0xA420], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0004BC;  /* jne 0x04BC */
//     goto L_fn_11C1D_00065C;                  /* jmp 0x065C */
// L_fn_11C1D_0004BC:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* cmp ax, word ss:[bp+-0x2] */
//     if (cc_l(cpu)) goto L_fn_11C1D_0004C9;   /* jl 0x04C9 */
//     goto L_fn_11C1D_00065C;                  /* jmp 0x065C */
// L_fn_11C1D_0004C9:;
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
//     if (cc_g(cpu)) goto L_fn_11C1D_0004E5;   /* jg 0x04E5 */
//     goto L_fn_11C1D_000574;                  /* jmp 0x0574 */
// L_fn_11C1D_0004E5:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_000551;  /* jne 0x0551 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA418), 0x0); /* cmp word ds:[0xA418], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0004F5;  /* jne 0x04F5 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_0004F5:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
//     if (cc_l(cpu)) goto L_fn_11C1D_000507;   /* jl 0x0507 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* sub word ds:[0xA418], ax */
//     goto L_fn_11C1D_00050D;                  /* jmp 0x050D */
// L_fn_11C1D_000507:;
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(0x0)); /* mov word ds:[0xA418], 0x0 */
// L_fn_11C1D_00050D:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x0B9E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_000551:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x42D5)); /* mov word ss:[bp+-0x10], 0x42D5 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0569; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_11C1D_000608;                  /* jmp 0x0608 */
// L_fn_11C1D_000574:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0005E2;  /* jne 0x05E2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA418)); /* cmp ax, word ds:[0xA418] */
//     if (cc_g(cpu)) goto L_fn_11C1D_000587;   /* jg 0x0587 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_000587:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov dx, word ds:[0xA414] */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
//     if (cc_g(cpu)) goto L_fn_11C1D_0005A4;   /* jg 0x05A4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
//     mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* add word ds:[0xA418], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
// L_fn_11C1D_0005A4:;
//     mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x0B9E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_0005E2:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0xE], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x42D7)); /* mov word ss:[bp+-0x10], 0x42D7 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
//     cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0600; recomp_div0("idiv16"); } } /* idiv bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_11C1D_000608:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x1); /* cmp word ss:[bp+0xA], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_000615;  /* jne 0x0615 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xFB)); /* mov word ss:[bp+-0x6], 0xFB */
//     goto L_fn_11C1D_00061A;                  /* jmp 0x061A */
// L_fn_11C1D_000615:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x6], 0xF9 */
// L_fn_11C1D_00061A:;
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06A12(cpu);                           /* call 0693:00E2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->dx))); /* add word ss:[bp+-0x4], dx */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* push word ss:[bp+-0x10] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1101A(cpu);                           /* call 0xF3FD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0006BF;  /* jne 0x06BF */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_06939(cpu);                           /* call 0693:0009 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_00065C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
//     if (cc_ne(cpu)) goto L_fn_11C1D_0006BF;  /* jne 0x06BF */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* sub ax, word es:[bx+0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x066E; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov dx, word ds:[0xA418] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->dx)); /* mov word ds:[0xA416], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
//     if (cc_l(cpu)) goto L_fn_11C1D_00068B;   /* jl 0x068B */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
// L_fn_11C1D_00068B:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_135BA(cpu);                           /* call 0x199D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_127BB(cpu);                           /* call 0x0B9E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     goto L_fn_11C1D_0006BF;                  /* jmp 0x06BF */
// L_fn_11C1D_0006BF:;
//     { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Message 0x3C (redraw), also reached from 0x35. */
static void list_redraw(CPU *cpu)
{
    far_call(cpu, SEG_10AE, fn_06A12);
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
    if (cc_g(cpu)) {
        /* More items than fit: draw the up/down arrow column and mark it shown. */
        cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 0xD)); /* sub di, 0xD */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
        push16(cpu, cpu->di);                    /* push di */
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
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0246; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
        cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x42D5);            /* mov ax, 0x42D5 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_1101A);
        pop_args(cpu, 0xC); /* add sp, 0xC */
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
        push16(cpu, cpu->di);                    /* push di */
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
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
        cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x02B5; recomp_div0("idiv16"); } } /* idiv bx */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x4)); /* add dx, 0x4 */
        cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->ds);                    /* push ds */
        cpu->ax = (uint16_t)(0x42D7);            /* mov ax, 0x42D7 */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_1101A);
        pop_args(cpu, 0xC); /* add sp, 0xC */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
        { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->bx);                    /* push bx */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(bp16(cpu, 0x6)); /* mov bx, word ss:[bp+0x6] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
        /* nop */                                /* nop */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_135BA);
        pop_args(cpu, 0x8); /* add sp, 0x8 */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
        cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
        cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
        cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->dx);                    /* push dx */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
        { uint16_t _r = cpu->bx | cpu->ax; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, ax */
        cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
        { uint16_t _r = cpu->ax | cpu->dx; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->bx);                    /* push bx */
        cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->bx = (uint16_t)(bp16(cpu, 0x6)); /* mov bx, word ss:[bp+0x6] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
        /* nop */                                /* nop */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_135BA);
        pop_args(cpu, 0x8); /* add sp, 0x8 */
        mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x1)); /* mov word ds:[0xA420], 0x1 */
    }
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)))); /* sub ax, word es:[bx+0x4] */
    set_bp16(cpu, -0xC, cpu->ax); /* mov word ss:[bp+-0xC], ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_12E9A);
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
    set_bp16(cpu, -0xA, cpu->ax); /* mov word ss:[bp+-0xA], ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
    if (!cc_le(cpu)) {
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
        set_bp16(cpu, -0xA, cpu->ax); /* mov word ss:[bp+-0xA], ax */
    }
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov si, word ds:[0xA418] */
    for (;;) {                               /* draw visible rows top .. end - 1 */
    flags_cmp16(cpu, cpu->si, bp16(cpu, -0xA)); /* cmp si, word ss:[bp+-0xA] */
        if (cc_ge(cpu))
            break;
    RECOMP_TICK(cpu);
    set_bp16(cpu, -0x6, 0xF9); /* mov word ss:[bp+-0x6], 0xF9 */
    flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA416)); /* cmp si, word ds:[0xA416] */
    if (!cc_ne(cpu)) {
        cpu->al = (uint8_t)(bp8(cpu, -0x6)); /* mov al, byte ss:[bp+-0x6] */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, bp16(cpu, -0x8)); /* push word ss:[bp+-0x8] */
        cpu->ax = (uint16_t)(bp16(cpu, -0xC)); /* mov ax, word ss:[bp+-0xC] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFFD)); /* add ax, 0xFFFD */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->ax = (uint16_t)(bp16(cpu, -0x2)); /* mov ax, word ss:[bp+-0x2] */
        { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
        push16(cpu, cpu->ax);                    /* push ax */
        cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
        push16(cpu, cpu->ax);                    /* push ax */
        far_call(cpu, SEG_10AE, fn_0FA1E);
        pop_args(cpu, 0xC); /* add sp, 0xC */
        set_bp16(cpu, -0x6, 0xF7); /* mov word ss:[bp+-0x6], 0xF7 */
    }
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_05E79);
    pop_args(cpu, 0x8); /* add sp, 0x8 */
        for (;;) {                           /* trim trailing characters until the text fits the row width */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_10FD9);
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    cpu->dx = (uint16_t)(bp16(cpu, -0xC)); /* mov dx, word ss:[bp+-0xC] */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0xFFFC)); /* add dx, 0xFFFC */
    flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
    RECOMP_TICK(cpu);
            if (!cc_g(cpu))
                break;
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_10AE, fn_05EE3);
    pop_args(cpu, 0x4); /* add sp, 0x4 */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea dx, word ss:[bp+-0x74] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write8(cpu, cpu->ss, cpu->bx, (uint8_t)(0x0)); /* mov byte ss:[bx], 0x0 */
        }
    cpu->al = (uint8_t)(bp8(cpu, -0x6)); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
    push16(cpu, bp16(cpu, -0x2)); /* push word ss:[bp+-0x2] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74)); /* lea ax, word ss:[bp+-0x74] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_1101A);
    pop_args(cpu, 0xC); /* add sp, 0xC */
    cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
    set_bp16(cpu, -0x4, flags_add16(cpu, bp16(cpu, -0x4), cpu->ax)); /* add word ss:[bp+-0x4], ax */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    }
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
    if (cc_e(cpu)) {
        far_call(cpu, SEG_10AE, fn_06939);
    }
}

/* Messages 1 and 2 on an arrow: redraw that arrow glyph in the pressed (0xFB) or normal (0xF9) colour. */
static void list_arrow_redraw(CPU *cpu)
{
    flags_cmp16(cpu, bp16(cpu, 0xA), 0x1); /* cmp word ss:[bp+0xA], 0x1 */
    if (!cc_ne(cpu)) {
        set_bp16(cpu, -0x6, 0xFB); /* mov word ss:[bp+-0x6], 0xFB */
    } else {
        set_bp16(cpu, -0x6, 0xF9); /* mov word ss:[bp+-0x6], 0xF9 */
    }
    far_call(cpu, SEG_10AE, fn_06A12);
    cpu->ax = (uint16_t)(bp16(cpu, -0x8)); /* mov ax, word ss:[bp+-0x8] */
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
    cpu->ax = sar16(cpu, cpu->ax, 0x1); /* sar ax, 0x1 */
    cpu->dx = (uint16_t)(0x4);               /* mov dx, 0x4 */
    cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
    set_bp16(cpu, -0x4, flags_add16(cpu, bp16(cpu, -0x4), cpu->dx)); /* add word ss:[bp+-0x4], dx */
    cpu->al = (uint8_t)(bp8(cpu, -0x6)); /* mov al, byte ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0x4)); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x3)); /* add ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, -0xE)); /* push word ss:[bp+-0xE] */
    push16(cpu, bp16(cpu, -0x10)); /* push word ss:[bp+-0x10] */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_1101A);
    pop_args(cpu, 0xC); /* add sp, 0xC */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x42A4), 0x0); /* cmp word ds:[0x42A4], 0x0 */
    if (!cc_ne(cpu)) {
        far_call(cpu, SEG_10AE, fn_06939);
    }
}

/* Messages 1, 2 and 3 (mouse press, release, click): arrow column scrolling or row selection. */
static void list_mouse(CPU *cpu)
{
    cpu->ax = (uint16_t)(bp16(cpu, 0xC)); /* mov ax, word ss:[bp+0xC] */
    set_bp16(cpu, -0x2, cpu->ax); /* mov word ss:[bp+-0x2], ax */
    { uint16_t _r = cpu->ax & 0x0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x0 */
    cpu->ax = (uint16_t)(bp16(cpu, 0xE)); /* mov ax, word ss:[bp+0xE] */
    set_bp16(cpu, -0x4, cpu->ax); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA420), 0x0); /* cmp word ds:[0xA420], 0x0 */
    if (cc_ne(cpu)) {
        cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF8)); /* add ax, 0xFFF8 */
        flags_cmp16(cpu, cpu->ax, bp16(cpu, -0x2)); /* cmp ax, word ss:[bp+-0x2] */
        if (cc_l(cpu)) {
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
            if (cc_g(cpu)) {
                /* Up arrow half. */
                flags_cmp16(cpu, bp16(cpu, 0xA), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
                if (!cc_ne(cpu)) {
                    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA418), 0x0); /* cmp word ds:[0xA418], 0x0 */
                    if (cc_ne(cpu)) {
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                        flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A)); /* cmp ax, word ds:[0xA41A] */
                        if (cc_l(cpu)) {
                            mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(0x0)); /* mov word ds:[0xA418], 0x0 */
                        } else {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
                            mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* sub word ds:[0xA418], ax */
                        }
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                        mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
                        mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
                        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        push16(cpu, cpu->dx);                    /* push dx */
                        cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                        /* nop */                                /* nop */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_135BA);
                        pop_args(cpu, 0x8); /* add sp, 0x8 */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                        /* nop */                                /* nop */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_127BB);
                        pop_args(cpu, 0x8); /* add sp, 0x8 */
                    }
                } else {
                    set_bp16(cpu, -0xE, cpu->ds); /* mov word ss:[bp+-0xE], ds */
                    set_bp16(cpu, -0x10, 0x42D5); /* mov word ss:[bp+-0x10], 0x42D5 */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0569; recomp_div0("idiv16"); } } /* idiv bx */
                    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                    set_bp16(cpu, -0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
                    list_arrow_redraw(cpu);
                }
            } else {
                /* Down arrow half. */
                flags_cmp16(cpu, bp16(cpu, 0xA), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
                if (!cc_ne(cpu)) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA418)); /* cmp ax, word ds:[0xA418] */
                    if (cc_g(cpu)) {
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
                        cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov dx, word ds:[0xA414] */
                        { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
                        flags_cmp16(cpu, cpu->ax, cpu->dx);      /* cmp ax, dx */
                        if (!cc_g(cpu)) {
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA41A)); /* mov ax, word ds:[0xA41A] */
                            mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xA418), cpu->ax))); /* add word ds:[0xA418], ax */
                            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                            mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
                        }
                        mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(0x1)); /* mov word ds:[0x9ABB], 0x1 */
                        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        push16(cpu, cpu->dx);                    /* push dx */
                        cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                        /* nop */                                /* nop */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_135BA);
                        pop_args(cpu, 0x8); /* add sp, 0x8 */
                        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
                        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                        push16(cpu, cpu->dx);                    /* push dx */
                        push16(cpu, cpu->ax);                    /* push ax */
                        cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
                        push16(cpu, cpu->ax);                    /* push ax */
                        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                        /* nop */                                /* nop */
                        push16(cpu, SEG_10AE);                   /* push cs */
                        near_call(cpu, fn_127BB);
                        pop_args(cpu, 0x8); /* add sp, 0x8 */
                    }
                } else {
                    set_bp16(cpu, -0xE, cpu->ds); /* mov word ss:[bp+-0xE], ds */
                    set_bp16(cpu, -0x10, 0x42D7); /* mov word ss:[bp+-0x10], 0x42D7 */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
                    push16(cpu, cpu->ax);                    /* push ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
                    cpu->ax = shl16(cpu, cpu->ax, 0x1); /* shl ax, 0x1 */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add ax, word es:[bx+0xA] */
                    cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0600; recomp_div0("idiv16"); } } /* idiv bx */
                    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
                    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                    set_bp16(cpu, -0x4, cpu->dx); /* mov word ss:[bp+-0x4], dx */
                    list_arrow_redraw(cpu);
                }
            }
        } else {
            flags_cmp16(cpu, bp16(cpu, 0xA), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
            if (!cc_ne(cpu)) {
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
                cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* sub ax, word es:[bx+0x6] */
                { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)bp16(cpu, -0x8); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x066E; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
                cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov dx, word ds:[0xA418] */
                cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
                mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->dx)); /* mov word ds:[0xA416], dx */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
                flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
                if (!cc_l(cpu)) {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
                    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
                }
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                push16(cpu, cpu->ax);                    /* push ax */
                push16(cpu, cpu->dx);                    /* push dx */
                cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_135BA);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
                cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                push16(cpu, cpu->dx);                    /* push dx */
                push16(cpu, cpu->ax);                    /* push ax */
                cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
                push16(cpu, cpu->ax);                    /* push ax */
                { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                /* nop */                                /* nop */
                push16(cpu, SEG_10AE);                   /* push cs */
                near_call(cpu, fn_127BB);
                pop_args(cpu, 0x8); /* add sp, 0x8 */
            }
        }
    } else {
        flags_cmp16(cpu, bp16(cpu, 0xA), 0x3); /* cmp word ss:[bp+0xA], 0x3 */
        if (!cc_ne(cpu)) {
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            cpu->ax = (uint16_t)(bp16(cpu, -0x4)); /* mov ax, word ss:[bp+-0x4] */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6)))); /* sub ax, word es:[bx+0x6] */
            { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)bp16(cpu, -0x8); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x066E; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
            cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov dx, word ds:[0xA418] */
            cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
            mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->dx)); /* mov word ds:[0xA416], dx */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
            flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA414)); /* cmp ax, word ds:[0xA414] */
            if (!cc_l(cpu)) {
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA414)); /* mov ax, word ds:[0xA414] */
                { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
                mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
            }
            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
            cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
            push16(cpu, cpu->ax);                    /* push ax */
            push16(cpu, cpu->dx);                    /* push dx */
            cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            /* nop */                                /* nop */
            push16(cpu, SEG_10AE);                   /* push cs */
            near_call(cpu, fn_135BA);
            pop_args(cpu, 0x8); /* add sp, 0x8 */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA416)); /* mov ax, word ds:[0xA416] */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            push16(cpu, cpu->dx);                    /* push dx */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(0x36);              /* mov ax, 0x36 */
            push16(cpu, cpu->ax);                    /* push ax */
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
            /* nop */                                /* nop */
            push16(cpu, SEG_10AE);                   /* push cs */
            near_call(cpu, fn_127BB);
            pop_args(cpu, 0x8); /* add sp, 0x8 */
        }
    }
}

/* Linear 0x11C1D. */
void list_control_handler(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_11C1D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x74)); /* sub sp, 0x74 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (!cc_a(cpu)) {
        far_call(cpu, SEG_10AE, fn_031FF);
    }
    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, fn_10F4A);
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
    set_bp16(cpu, -0x8, cpu->ax); /* mov word ss:[bp+-0x8], ax */
    cpu->ax = (uint16_t)(bp16(cpu, 0xA)); /* mov ax, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    /* Message dispatch (signed compare tree): 0x32 init/paint, 1/2/3 mouse, 0x35 set items, 0x36 set selection, 0x3C redraw. */
    if (cc_e(cpu)) {
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
        mem_write16(cpu, cpu->ds, 0xA412, (uint16_t)(cpu->ax)); /* mov word ds:[0xA412], ax */
        mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(0x0)); /* mov word ds:[0xA414], 0x0 */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
        mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
        mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(0x0)); /* mov word ds:[0xA41E], 0x0 */
        mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(0x0)); /* mov word ds:[0xA41C], 0x0 */
        mem_write16(cpu, cpu->ds, 0xA420, (uint16_t)(0x0)); /* mov word ds:[0xA420], 0x0 */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* sub word es:[bx+0xA], 0x2 */
        for (;;) {                               /* shrink h - 2 until it is a multiple of the row height */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)bp16(cpu, -0x8); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00AD; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
        { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
        RECOMP_TICK(cpu);
            if (!cc_ne(cpu))
                break;
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0xA] */
        }
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* mov ax, word es:[bx+0xA] */
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)bp16(cpu, -0x8); long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00B9; recomp_div0("idiv16"); } } /* idiv word ss:[bp+-0x8] */
        mem_write16(cpu, cpu->ds, 0xA41A, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41A], ax */
        mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)), 0x2))); /* add word es:[bx+0xA], 0x2 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
        if (!cc_e(cpu)) {
            /* Mode X driver: align x down to a multiple of 4 ... */
            for (;;) {
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
            cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x00DF; recomp_div0("idiv16"); } } /* idiv bx */
            { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
            RECOMP_TICK(cpu);
                    if (!cc_ne(cpu))
                        break;
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x4] */
                 }
            cpu->bx = (uint16_t)(bp16(cpu, 0x6)); /* mov bx, word ss:[bp+0x6] */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)))); /* add ax, word es:[bx+0x8] */
            cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF3)); /* add ax, 0xFFF3 */
            cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
            /* ... and the arrow column left edge DI down to a multiple of 4, shrinking w. */
            for (;;) {
            cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
            cpu->bx = (uint16_t)(0x4);               /* mov bx, 0x4 */
            cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
            { int32_t _n = (int32_t)(((uint32_t)cpu->dx << 16) | cpu->ax); int16_t _d = (int16_t)cpu->bx; long long _q = _d ? (long long)_n / _d : 0; if (_d && _q >= -32768 && _q <= 32767) { cpu->ax = (uint16_t)(int16_t)_q; cpu->dx = (uint16_t)(int16_t)((long long)_n % _d); } else { cpu->cs = SEG_10AE; cpu->ip = 0x0105; recomp_div0("idiv16"); } } /* idiv bx */
            { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
            RECOMP_TICK(cpu);
                    if (!cc_ne(cpu))
                        break;
            { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
            { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
            { int _cf = cf(cpu); mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word es:[bx+0x8] */
                 }
        }
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov ax, word es:[bx+0x12] */
        { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x14] */
        if (!cc_e(cpu)) {
            cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
            push16(cpu, cpu->ax);                    /* push ax */
            cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
            cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, bp16(cpu, -0x8))); /* sub ax, word ss:[bp+-0x8] */
            push16(cpu, cpu->ax);                    /* push ax */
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
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
        push16(cpu, cpu->ax);                    /* push ax */
        push16(cpu, cpu->dx);                    /* push dx */
        cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
        push16(cpu, cpu->ax);                    /* push ax */
        { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
        /* nop */                                /* nop */
        push16(cpu, SEG_10AE);                   /* push cs */
        near_call(cpu, fn_135BA);
        pop_args(cpu, 0x8); /* add sp, 0x8 */
    } else {
        if (cc_g(cpu)) {
            flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
            if (!cc_ne(cpu)) {
                far_call(cpu, SEG_10AE, fn_06A12);
                cpu->ax = (uint16_t)(bp16(cpu, 0xE)); /* mov ax, word ss:[bp+0xE] */
                cpu->dx = (uint16_t)(bp16(cpu, 0xC)); /* mov dx, word ss:[bp+0xC] */
                mem_write16(cpu, cpu->ds, 0xA41E, (uint16_t)(cpu->ax)); /* mov word ds:[0xA41E], ax */
                mem_write16(cpu, cpu->ds, 0xA41C, (uint16_t)(cpu->dx)); /* mov word ds:[0xA41C], dx */
                { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
                for (;;) {                               /* count items until the 0:0 terminator */
                cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
                cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
                cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
                { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA41C); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA41C + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA41C] */
                cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
                cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
                { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word es:[bx+0x2] */
                RECOMP_TICK(cpu);
                    if (!cc_ne(cpu))
                        break;
                { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
                  }
                mem_write16(cpu, cpu->ds, 0xA414, (uint16_t)(cpu->si)); /* mov word ds:[0xA414], si */
                cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
                mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
                list_redraw(cpu);                       /* falls into the 0x3C redraw */
            } else {
                flags_cmp16(cpu, cpu->ax, 0x36);         /* cmp ax, 0x36 */
                if (!cc_ne(cpu)) {
                    cpu->ax = (uint16_t)(bp16(cpu, 0xC)); /* mov ax, word ss:[bp+0xC] */
                    mem_write16(cpu, cpu->ds, 0xA416, (uint16_t)(cpu->ax)); /* mov word ds:[0xA416], ax */
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    flags_cmp16(cpu, cpu->dx, bp16(cpu, 0xE)); /* cmp dx, word ss:[bp+0xE] */
                    int below_top;                           /* 1 when the selection is above the visible window */
                    if (cc_g(cpu)) {
                        below_top = 1;
                    } else {
                        below_top = 0;
                        if (!cc_ne(cpu)) {
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, 0xC)); /* cmp ax, word ss:[bp+0xC] */
                            if (cc_a(cpu))
                                below_top = 1;
                        }
                    }
                    if (below_top) {
                    cpu->ax = (uint16_t)(bp16(cpu, 0xC)); /* mov ax, word ss:[bp+0xC] */
                    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
                    } else {
                    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA418)); /* mov ax, word ds:[0xA418] */
                    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA41A))); /* add ax, word ds:[0xA41A] */
                    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
                    flags_cmp16(cpu, cpu->dx, bp16(cpu, 0xE)); /* cmp dx, word ss:[bp+0xE] */
                        int past_end;
                        if (cc_g(cpu)) {
                            past_end = 0;
                        } else {
                            past_end = 1;
                            if (!cc_ne(cpu)) {
                    flags_cmp16(cpu, cpu->ax, bp16(cpu, 0xC)); /* cmp ax, word ss:[bp+0xC] */
                                if (cc_a(cpu))
                                    past_end = 0;
                            }
                        }
                        if (past_end) {
                    cpu->ax = (uint16_t)(bp16(cpu, 0xC)); /* mov ax, word ss:[bp+0xC] */
                    mem_write16(cpu, cpu->ds, 0xA418, (uint16_t)(cpu->ax)); /* mov word ds:[0xA418], ax */
                        }
                    }
                    cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
                    cpu->dx = logic16(cpu, (uint16_t)(cpu->dx ^ cpu->dx)); /* xor dx, dx */
                    push16(cpu, cpu->ax);                    /* push ax */
                    push16(cpu, cpu->dx);                    /* push dx */
                    cpu->ax = (uint16_t)(0x3C);              /* mov ax, 0x3C */
                    push16(cpu, cpu->ax);                    /* push ax */
                    { uint16_t _o = bp16(cpu, 0x6); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
                    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
                    /* nop */                                /* nop */
                    push16(cpu, SEG_10AE);                   /* push cs */
                    near_call(cpu, fn_135BA);
                    pop_args(cpu, 0x8); /* add sp, 0x8 */
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x3C);         /* cmp ax, 0x3C */
                    if (!cc_ne(cpu)) {
                        list_redraw(cpu);
                    }
                }
            }
        } else {
            flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
            if (!cc_ne(cpu)) {
                list_mouse(cpu);
            } else {
                flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
                if (!cc_ne(cpu)) {
                    list_mouse(cpu);
                } else {
                    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
                    if (!cc_ne(cpu)) {
                        list_mouse(cpu);
                    }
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

/* 0x11C1D: address shim for existing call sites. */
void fn_11C1D(CPU *cpu) { list_control_handler(cpu); }
