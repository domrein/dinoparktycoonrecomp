/*
 * show_message_box.c - cleaned body of fn_13336 (linear 0x13336).
 *
 * Far, entry 10AE:2856. About 40 far call sites (escape_menu, recomp_006.c
 * to recomp_011.c) plus the dispatch table; the test compares everything.
 *
 * Builds and runs a centred message box:
 *   [bp+6]/[bp+8]   message text (far); copied to a 0x200-byte local
 *                   buffer at [bp-0x428] with fn_05E79, then word-wrapped
 *                   there by fn_1127F (wrap_text_lines) with the default
 *                   width (the in/out width word starts at 0)
 *   [bp+0xA]/[bp+0xC] far pointer stored in the dialog header
 *   [bp+0xE]        non-zero: two buttons instead of one
 * If ds:[0x96] is non-zero it returns 0 at once. Otherwise fn_10F17(0)
 * runs first (font select; argument 0).
 *
 * Layout (all centring is around the 320x200 screen centre):
 *   line height  h1 = fn_10F4A()
 *   box height   (lines + 2) * (h1 + 2) + 0x10           (IMUL)
 *   box width    widest line + 8, at least 0x64 (100)
 *   box x        0xA0 - width / 2,  box y  0x64 - height / 2
 *   (signed halving: cwd / sub ax, dx / sar ax, 1)
 *   each text line: an item of type 0, width fn_10F77(line), x =
 *   0xA0 - width / 2, y advancing by h1 + 2 from box y + 4
 *   buttons (type 6, size ds:[0x95F7] x ds:[0x95F5]): x starts at
 *   0xA0 - (ds:[0x95F7] / 2) * n for n = 1 or 2 buttons; the optional
 *   first one has id 4, the last always id 2; y is after the text plus
 *   h1 / 2.
 * Dialog header at [bp-0x228]: item count (lines + flag + 1), the far
 * pointer argument, x, y, width, height; items (0x16 bytes each) follow
 * at [bp-0x21A]. [bp-0x62] gets the far pointer 10AE:2818. Then
 * run_dialog(&header); its AX is stored in ds:[0x42A6] and returned.
 *
 * Widescreen: the box, every text line and the buttons are centred on the
 * literal x 0xA0 (160) and the box on y 0x64 (100), the centre of
 * 320x200. Minimum width 0x64 is a size, not a position. All unchanged.
 *
 * src/recomp/fn_13336_test.c runs a verbatim lifted copy beside this body
 * with every callee stubbed and recorded.
 *
 * The name show_message_box is inferred from behavior. fn_13336 is a
 * one-line shim.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_13336(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_13336");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x428)); /* sub sp, 0x428 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_13336_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_13336_000014:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
//     if (cc_e(cpu)) goto L_fn_13336_000023;   /* je 0x0023 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_13336_000023:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F17(cpu);                           /* call 0xDBE1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x428)); /* lea ax, word ss:[bp+-0x428] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8)); /* lea ax, word ss:[bp+-0x8] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4)); /* lea ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5E)); /* lea ax, word ss:[bp+-0x5E] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea ax, word ss:[bp+-0x36] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x428)); /* lea ax, word ss:[bp+-0x428] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1127F(cpu);                           /* call 0xDF49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xDC14 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x8))); /* add word ss:[bp+-0x4], 0x8 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x64); /* cmp word ss:[bp+-0x4], 0x64 */
//     if (cc_ge(cpu)) goto L_fn_13336_000096;  /* jge 0x0096 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x64)); /* mov word ss:[bp+-0x4], 0x64 */
// L_fn_13336_000096:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x222), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x222], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x220), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x220], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x21E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x21E], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x21C), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x21C], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x228), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x228], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x224), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x224], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x226), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x226], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x60), (uint16_t)(0x10AE)); /* mov word ss:[bp+-0x60], 0x10AE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(0x2818)); /* mov word ss:[bp+-0x62], 0x2818 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_13336_00018B;                  /* jmp 0x018B */
// L_fn_13336_0000F9:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21A)); /* lea dx, word ss:[bp+-0x21A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xC], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5E)); /* lea ax, word ss:[bp+-0x5E] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea ax, word ss:[bp+-0x36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x428)); /* lea dx, word ss:[bp+-0x428] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xDC41 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x4], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->di)); /* mov word es:[bx+0x6], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36)); /* lea ax, word ss:[bp+-0x36] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x428)); /* lea dx, word ss:[bp+-0x428] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ss)); /* mov word es:[bx+0x14], ss */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_13336_00018B:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp si, word ss:[bp+-0x8] */
//     if (cc_ge(cpu)) goto L_fn_13336_000193;  /* jge 0x0193 */
//     RECOMP_TICK(cpu);
//     goto L_fn_13336_0000F9;                  /* jmp 0x00F9 */
// L_fn_13336_000193:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp word ss:[bp+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_13336_0001AA;   /* je 0x01AA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x2)); /* mov word ss:[bp+-0x2], 0x2 */
//     goto L_fn_13336_0001AF;                  /* jmp 0x01AF */
// L_fn_13336_0001AA:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x1)); /* mov word ss:[bp+-0x2], 0x1 */
// L_fn_13336_0001AF:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp word ss:[bp+0xE], 0x0 */
//     if (cc_e(cpu)) goto L_fn_13336_000217;   /* je 0x0217 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21A)); /* lea dx, word ss:[bp+-0x21A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xC], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x4)); /* mov word es:[bx+0x2], 0x4 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->di)); /* mov word es:[bx+0x6], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), cpu->ax))); /* add word ss:[bp+-0x2], ax */
// L_fn_13336_000217:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21A)); /* lea dx, word ss:[bp+-0x21A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xC], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xE) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xE] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x6)); /* mov word es:[bx], 0x6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x2)); /* mov word es:[bx+0x2], 0x2 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(0x0)); /* mov word es:[bx+0x14], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(0x0)); /* mov word es:[bx+0x12], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x4], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->di)); /* mov word es:[bx+0x6], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F5)); /* mov ax, word ds:[0x95F5] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x228)); /* lea ax, word ss:[bp+-0x228] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     run_dialog(cpu);                           /* call 0xF697 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x42A6, (uint16_t)(cpu->ax)); /* mov word ds:[0x42A6], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

enum {
    BOX_X = -0x2, BOX_W = -0x4, BOX_H = -0x6, NLINES = -0x8, LINE_H = -0xA,
    ITEM_SEG = -0xC, ITEM_OFF = -0xE,
    STARTS = -0x36, LENGTHS = -0x5E, CALLBACK_OFF = -0x62, CALLBACK_SEG = -0x60,
    ITEMS = -0x21A,
    HDR_COUNT = -0x228, HDR_PTR_OFF = -0x226, HDR_PTR_SEG = -0x224,
    HDR_X = -0x222, HDR_Y = -0x220, HDR_W = -0x21E, HDR_H = -0x21C,
    TEXT = -0x428
};

static uint16_t local(CPU *cpu, int off) { return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + off)); }
static void set_local(CPU *cpu, int off, uint16_t v) { mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + off), v); }
static uint16_t addr_of(CPU *cpu, int off) { return (uint16_t)(cpu->bp + off); }

/* INC: ADD 1 with CF kept. */
static uint16_t inc16(CPU *cpu, uint16_t v)
{
    int carry = cf(cpu);
    v = flags_add16(cpu, v, 1);
    cpu->flags = (uint16_t)(carry ? (cpu->flags | FLAG_CF) : (cpu->flags & ~FLAG_CF));
    return v;
}

static void imul16(CPU *cpu, uint16_t by)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)by;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? FLAG_CF | FLAG_OF : 0));
}

/* AX = AX / 2 rounded toward 0: cwd / sub ax, dx / sar ax, 1. */
static void half(CPU *cpu)
{
    int16_t v;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    v = (int16_t)cpu->ax;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | ((v & 1) ? FLAG_CF : 0));
    flags_shift16(cpu, (uint16_t)(v >> 1));
    cpu->ax = (uint16_t)(v >> 1);
}

/* DX = centre - AX / 2 */
static void centre_on(CPU *cpu, uint16_t centre)
{
    half(cpu);
    cpu->dx = flags_sub16(cpu, centre, cpu->ax);
}

/* BX = &array[si] for a word array at [bp+off] (shl / lea / add). */
static void slot_bx(CPU *cpu, int off)
{
    uint16_t v = cpu->si, r = (uint16_t)(v << 1);
    int carry = (v >> 15) & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) | (carry ? FLAG_CF : 0) |
        ((((r >> 15) & 1) ^ carry) ? FLAG_OF : 0));
    flags_shift16(cpu, r);
    cpu->bx = r;
    cpu->ax = addr_of(cpu, off);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
}

/* AX = TEXT + starts[si] (the line's address in the local buffer). */
static void line_addr(CPU *cpu)
{
    slot_bx(cpu, STARTS);
    cpu->ax = mem_read16(cpu, cpu->ss, cpu->bx);
    cpu->dx = addr_of(cpu, TEXT);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
}

/* [bp-0xE] = &items[si] (far, in SS). */
static void item_ptr(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = 0x16;
    imul16(cpu, cpu->dx);
    cpu->dx = addr_of(cpu, ITEMS);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    set_local(cpu, ITEM_SEG, cpu->ss);
    set_local(cpu, ITEM_OFF, cpu->ax);
}

/* les bx, [bp-0xE] */
static void les_item(CPU *cpu)
{
    cpu->bx = local(cpu, ITEM_OFF);
    cpu->es = local(cpu, ITEM_SEG);
}

static void item_w(CPU *cpu, uint16_t off, uint16_t v) { mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + off), v); }

static void push_ptr(CPU *cpu, int off)
{
    push16(cpu, cpu->ss);
    cpu->ax = addr_of(cpu, off);
    push16(cpu, cpu->ax);
}

static void near_call(CPU *cpu, void (*fn)(CPU *))
{
    push16(cpu, SEG_10AE);                         /* push cs */
    push16(cpu, 0xFFFF);
    fn(cpu);
}

/* A button item of type 6 with the given id at x = [bp-2]. */
static void add_button(CPU *cpu, uint16_t id)
{
    item_ptr(cpu);
    cpu->si = inc16(cpu, cpu->si);
    les_item(cpu);
    item_w(cpu, 0, 6);
    item_w(cpu, 2, id);
    item_w(cpu, 0x14, 0);
    item_w(cpu, 0x12, 0);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x95F7);    /* button width */
    item_w(cpu, 8, cpu->ax);
    cpu->ax = local(cpu, BOX_X);
    item_w(cpu, 4, cpu->ax);
    item_w(cpu, 6, cpu->di);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x95F5);    /* button height */
    item_w(cpu, 0xA, cpu->ax);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void show_message_box(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("show_message_box");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x428);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0);
    if (!zf(cpu)) {
        cpu->ax = 0;
        flags_logic16(cpu, cpu->ax);
        goto out;
    }

    /* fn_10F17(0) */
    cpu->ax = 0;
    flags_logic16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    near_call(cpu, fn_10F17);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);

    /* Copy the message into the local buffer. */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)));
    push_ptr(cpu, TEXT);
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_05E79(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 8);

    /* Wrap it: wrap_text_lines(text, starts, lengths, &width, &height, &lines). */
    set_local(cpu, BOX_W, 0);
    push_ptr(cpu, NLINES);
    push_ptr(cpu, BOX_H);
    push_ptr(cpu, BOX_W);
    push_ptr(cpu, LENGTHS);
    push_ptr(cpu, STARTS);
    push_ptr(cpu, TEXT);
    near_call(cpu, fn_1127F);
    cpu->sp = flags_add16(cpu, cpu->sp, 0x18);

    near_call(cpu, fn_10F4A);                      /* line height */
    set_local(cpu, LINE_H, cpu->ax);

    /* Box size: height (lines + 2) * (h + 2) + 16, width widest + 8, min 100. */
    cpu->ax = flags_add16(cpu, local(cpu, NLINES), 2);
    cpu->dx = flags_add16(cpu, local(cpu, LINE_H), 2);
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x10);
    set_local(cpu, BOX_H, cpu->ax);
    set_local(cpu, BOX_W, flags_add16(cpu, local(cpu, BOX_W), 8));
    flags_cmp16(cpu, local(cpu, BOX_W), 0x64);
    if (!cc_ge(cpu))
        set_local(cpu, BOX_W, 0x64);

    /* Centre on (160, 100). */
    cpu->ax = local(cpu, BOX_W);
    centre_on(cpu, SCREEN_CX);
    set_local(cpu, BOX_X, cpu->dx);
    cpu->ax = local(cpu, BOX_H);
    centre_on(cpu, SCREEN_CY);
    cpu->di = cpu->dx;

    /* Dialog header. */
    cpu->ax = local(cpu, BOX_X);
    set_local(cpu, HDR_X, cpu->ax);
    set_local(cpu, HDR_Y, cpu->di);
    cpu->ax = local(cpu, BOX_W);
    set_local(cpu, HDR_W, cpu->ax);
    cpu->ax = local(cpu, BOX_H);
    set_local(cpu, HDR_H, cpu->ax);
    cpu->ax = flags_add16(cpu, local(cpu, NLINES), mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)));
    cpu->ax = inc16(cpu, cpu->ax);
    set_local(cpu, HDR_COUNT, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    cpu->dx = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    set_local(cpu, HDR_PTR_SEG, cpu->ax);
    set_local(cpu, HDR_PTR_OFF, cpu->dx);
    set_local(cpu, CALLBACK_SEG, 0x10AE);
    set_local(cpu, CALLBACK_OFF, 0x2818);

    /* One centred text item per line. */
    cpu->di = flags_add16(cpu, cpu->di, 4);
    cpu->si = 0;
    flags_logic16(cpu, cpu->si);
    for (;;) {
        flags_cmp16(cpu, cpu->si, local(cpu, NLINES));
        if (cc_ge(cpu))
            break;
        item_ptr(cpu);
        les_item(cpu);
        item_w(cpu, 0, 0);
        item_w(cpu, 2, 0);
        slot_bx(cpu, LENGTHS);
        push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx));
        line_addr(cpu);
        push16(cpu, cpu->ss);
        push16(cpu, cpu->ax);
        near_call(cpu, fn_10F77);                  /* line width in pixels */
        cpu->sp = flags_add16(cpu, cpu->sp, 6);
        les_item(cpu);
        item_w(cpu, 8, cpu->ax);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 8));
        centre_on(cpu, SCREEN_CX);
        item_w(cpu, 4, cpu->dx);
        item_w(cpu, 6, cpu->di);
        cpu->ax = local(cpu, LINE_H);
        item_w(cpu, 0xA, cpu->ax);
        line_addr(cpu);
        cpu->bx = local(cpu, ITEM_OFF);
        item_w(cpu, 0x14, cpu->ss);
        item_w(cpu, 0x12, cpu->ax);
        cpu->ax = flags_add16(cpu, local(cpu, LINE_H), 2);
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
        cpu->si = inc16(cpu, cpu->si);
    }

    /* Buttons: half a line below the text, centred on x 160. */
    cpu->ax = local(cpu, LINE_H);
    half(cpu);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0);
    set_local(cpu, BOX_X, zf(cpu) ? 1 : 2);        /* button count */
    cpu->ax = mem_read16(cpu, cpu->ds, 0x95F7);
    half(cpu);
    imul16(cpu, local(cpu, BOX_X));
    cpu->dx = flags_sub16(cpu, SCREEN_CX, cpu->ax);
    set_local(cpu, BOX_X, cpu->dx);
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0);
    if (!zf(cpu)) {
        add_button(cpu, 4);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 8));
        cpu->ax = inc16(cpu, cpu->ax);
        set_local(cpu, BOX_X, flags_add16(cpu, local(cpu, BOX_X), cpu->ax));
    }
    add_button(cpu, 2);

    push_ptr(cpu, HDR_COUNT);
    near_call(cpu, run_dialog);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
    mem_write16(cpu, cpu->ds, 0x42A6, cpu->ax);

out:
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

void fn_13336(CPU *cpu) { show_message_box(cpu); }
