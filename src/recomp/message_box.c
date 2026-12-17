/*
 * message_box.c - cleaned body of fn_130A0 (linear 0x130A0).
 *
 * Far, entry 10AE:25C0. One caller: fn_1834F (one call far 10AE:25C0 in
 * the image).
 *
 * Arguments: [bp+6]/[bp+8] far message text, [bp+0xA]/[bp+0xC] far button
 * label, [bp+0xE] the button's +0xC word (hotkey or id). Returns AX from
 * run_dialog.
 *
 * Locals (frame 0x42A bytes):
 *   [bp-0x42A] text buffer           [bp-0x22A] dialog header (7 words)
 *   [bp-0x21C] items, 0x16 bytes     [bp-0x64]  far callback 10AE:255B
 *   [bp-0x60]  line lengths          [bp-0x38]  line offsets in the buffer
 *   [bp-0x10]  far pointer to the current item
 *   [bp-0xC] dialog result  [bp-0xA] line height  [bp-8] line count
 *   [bp-6] box height  [bp-4] box width  [bp-2] picture x
 * Dialog header: +0 item count, +2 0, +4 0, +6 x, +8 y, +0xA width,
 * +0xC height. Item: +0 type, +2 word, +4 x, +6 y, +8 width, +0xA height,
 * +0xC word, +0x12/+0x14 far text.
 *
 * Steps: fn_10F17(0); fn_05E79 copies the text into the buffer; fn_1127F
 * wraps it (offsets, lengths, width, height, count); line height =
 * fn_10F4A(). Height = (count + 2) * (line height + 2) + 16, width += 8,
 * top = 100 - height / 2 (signed halving). Each text line is an item of
 * type 0 centred on x = 160 - width / 2. Then the button (type 7, word
 * 0xC8, the label, width = box width - 10, centred on 160) and a type 6
 * item (word 2, no text, size ds:[0x95F7] x ds:[0x95F5], centred on 160).
 * The box is centred on x 160; its height is the bottom minus the top + 10.
 * The calls through push cs / call near are the lift's far calls into this
 * segment; they are written as far_call here.
 *
 * The name message_box is inferred from behavior (no symbols or debug info).
 * fn_130A0 is a one-line shim.
 *
 * src/recomp/fn_130A0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_130A0(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_130A0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x42A)); /* sub sp, 0x42A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_130A0_000014;   /* ja 0x0014 */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_130A0_000014:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F17(cpu);                           /* call 0xDE77 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42A)); /* lea ax, word ss:[bp+-0x42A] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea ax, word ss:[bp+-0x38] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42A)); /* lea ax, word ss:[bp+-0x42A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1127F(cpu);                           /* call 0xE1DF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xDEAA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x2)); /* add dx, 0x2 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x10)); /* add ax, 0x10 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x8))); /* add word ss:[bp+-0x4], 0x8 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0x64);              /* mov dx, 0x64 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->di = (uint16_t)(cpu->dx);           /* mov di, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x222), (uint16_t)(cpu->di)); /* mov word ss:[bp+-0x222], di */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov ax, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x22A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x22A], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x226), (uint16_t)(0x0)); /* mov word ss:[bp+-0x226], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x228), (uint16_t)(0x0)); /* mov word ss:[bp+-0x228], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x62), (uint16_t)(0x10AE)); /* mov word ss:[bp+-0x62], 0x10AE */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x64), (uint16_t)(0x255B)); /* mov word ss:[bp+-0x64], 0x255B */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_130A0_000146;                  /* jmp 0x0146 */
// L_fn_130A0_0000B4:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21C)); /* lea dx, word ss:[bp+-0x21C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x0)); /* mov word es:[bx], 0x0 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0x0)); /* mov word es:[bx+0x2], 0x0 */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60)); /* lea ax, word ss:[bp+-0x60] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, cpu->bx)); /* push word ss:[bx] */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea ax, word ss:[bp+-0x38] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x42A)); /* lea dx, word ss:[bp+-0x42A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xDED7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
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
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38)); /* lea ax, word ss:[bp+-0x38] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, cpu->bx)); /* mov ax, word ss:[bx] */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x42A)); /* lea dx, word ss:[bp+-0x42A] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ss)); /* mov word es:[bx+0x14], ss */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x12], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_130A0_000146:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* cmp si, word ss:[bp+-0x8] */
//     if (cc_ge(cpu)) goto L_fn_130A0_00014E;  /* jge 0x014E */
//     RECOMP_TICK(cpu);
//     goto L_fn_130A0_0000B4;                  /* jmp 0x00B4 */
// L_fn_130A0_00014E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21C)); /* lea dx, word ss:[bp+-0x21C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, cpu->bx, (uint16_t)(0x7)); /* mov word es:[bx], 0x7 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2), (uint16_t)(0xC8)); /* mov word es:[bx+0x2], 0xC8 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov dx, word ss:[bp+0xA] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x14], ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x12], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFFF6)); /* add ax, 0xFFF6 */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x8], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov ax, word es:[bx+0x8] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4), (uint16_t)(cpu->dx)); /* mov word es:[bx+0x4], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6), (uint16_t)(cpu->di)); /* mov word es:[bx+0x6], di */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xDEAA */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xC], ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F4A(cpu);                           /* call 0xDEAA */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x95F7)); /* mov ax, word ds:[0x95F7] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x16);              /* mov dx, 0x16 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)((uint16_t)(cpu->bp - 0x21C)); /* lea dx, word ss:[bp+-0x21C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ss)); /* mov word ss:[bp+-0xE], ss */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x10) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x10] */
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
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA)))); /* add di, word es:[bx+0xA] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x220), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x220], ax */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(0xA0);              /* mov dx, 0xA0 */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x224), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x224], dx */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x222)))); /* sub ax, word ss:[bp+-0x222] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xA)); /* add ax, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x21E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x21E], ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22A)); /* lea ax, word ss:[bp+-0x22A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     run_dialog(cpu);                           /* call 0xF92D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define DIALOG   (-0x22A)   /* dialog header in the frame */
#define ITEMS    (-0x21C)   /* first item */
#define TEXTBUF  (-0x42A)   /* copied message text */
#define LINE_LEN (-0x60)    /* word per line */
#define LINE_OFF (-0x38)    /* word per line, offset into TEXTBUF */

/* (v / 2, rounded toward 0) taken from mid: cwd; sub ax, dx; sar ax, 1;
 * mov dx, mid; sub dx, ax. Returns DX. */
static uint16_t centre(CPU *cpu, uint16_t v, uint16_t mid)
{
    cpu->ax = v;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16(cpu, cpu->ax, 1);
    cpu->dx = mid;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    return cpu->dx;
}

/* [bp-0x10] = far pointer to item SI (imul si, 0x16). */
static void select_item(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = 0x16;
    imul16(cpu, cpu->dx);
    cpu->dx = (uint16_t)(cpu->bp + ITEMS);
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
    set_bp16(cpu, -0xE, cpu->ss);
    set_bp16(cpu, -0x10, cpu->ax);
}

/* les bx, [bp-0x10] */
static void load_item(CPU *cpu)
{
    cpu->bx = bp16(cpu, -0x10);
    cpu->es = bp16(cpu, -0xE);
}

static void set_item(CPU *cpu, uint16_t field, uint16_t v)
{
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + field), v);
}

static uint16_t item(CPU *cpu, uint16_t field)
{
    return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + field));
}

/* word ss:[(bp + array) + 2 * SI], computed in BX as the lift does. */
static uint16_t line_word(CPU *cpu, int array)
{
    cpu->bx = cpu->si;
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = (uint16_t)(cpu->bp + array);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    return mem_read16(cpu, cpu->ss, cpu->bx);
}

void message_box(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("message_box");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x42A);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_10AE);

    /* fn_10F17(0) */
    cpu->ax = and16(cpu, cpu->ax, 0);                  /* xor ax, ax */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_10AE, fn_10F17);
    pop_args(cpu, 0x2);
    /* fn_05E79(text buffer, message): copy the message. */
    push16(cpu, bp16(cpu, 0x8));
    push16(cpu, bp16(cpu, 0x6));
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + TEXTBUF);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_10AE, fn_05E79);
    pop_args(cpu, 0x8);
    /* fn_1127F(buffer, offsets, lengths, &width, &height, &count): wrap. */
    set_bp16(cpu, -0x4, 0x0);
    static const int16_t wrap_out[] = { -0x8, -0x6, -0x4, LINE_LEN, LINE_OFF, TEXTBUF };
    for (int k = 0; k < 6; k++) {
        push16(cpu, cpu->ss);
        cpu->ax = (uint16_t)(cpu->bp + wrap_out[k]);
        push16(cpu, cpu->ax);
    }
    far_call(cpu, SEG_10AE, fn_1127F);
    pop_args(cpu, 0x18);
    far_call(cpu, SEG_10AE, fn_10F4A);                  /* line height */
    set_bp16(cpu, -0xA, cpu->ax);

    /* Box size and top, centred on y 100. */
    cpu->ax = bp16(cpu, -0x8);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
    cpu->dx = bp16(cpu, -0xA);
    cpu->dx = flags_add16(cpu, cpu->dx, 0x2);
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x10);
    set_bp16(cpu, -0x6, cpu->ax);                       /* height */
    set_bp16(cpu, -0x4, flags_add16(cpu, bp16(cpu, -0x4), 0x8));   /* width */
    cpu->di = centre(cpu, cpu->ax, SCREEN_CY);            /* screen: SCREEN_CY 100, vertical centering */
    set_bp16(cpu, DIALOG + 0x8, cpu->di);
    cpu->ax = bp16(cpu, -0x8);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
    set_bp16(cpu, DIALOG + 0x0, cpu->ax);               /* item count */
    set_bp16(cpu, DIALOG + 0x4, 0x0);
    set_bp16(cpu, DIALOG + 0x2, 0x0);
    set_bp16(cpu, -0x62, 0x10AE);                       /* callback 10AE:255B */
    set_bp16(cpu, -0x64, 0x255B);
    cpu->di = flags_add16(cpu, cpu->di, 0x4);

    /* One type-0 item per text line, centred on x 160. */
    for (cpu->si = and16(cpu, cpu->si, 0);; cpu->si = inc16(cpu, cpu->si)) {
        flags_cmp16(cpu, cpu->si, bp16(cpu, -0x8));
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);
        select_item(cpu);
        load_item(cpu);
        set_item(cpu, 0x0, 0x0);
        set_item(cpu, 0x2, 0x0);
        push16(cpu, line_word(cpu, LINE_LEN));
        cpu->ax = line_word(cpu, LINE_OFF);
        cpu->dx = (uint16_t)(cpu->bp + TEXTBUF);
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
        push16(cpu, cpu->ss);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_10AE, fn_10F77);              /* text width */
        pop_args(cpu, 0x6);
        load_item(cpu);
        set_item(cpu, 0x8, cpu->ax);
        set_item(cpu, 0x4, centre(cpu, item(cpu, 0x8), SCREEN_CX)); /* screen: SCREEN_CX 160, horizontal centering */
        set_item(cpu, 0x6, cpu->di);
        cpu->ax = bp16(cpu, -0xA);
        set_item(cpu, 0xA, cpu->ax);
        cpu->ax = line_word(cpu, LINE_OFF);
        cpu->dx = (uint16_t)(cpu->bp + TEXTBUF);
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx);
        cpu->bx = bp16(cpu, -0x10);
        set_item(cpu, 0x14, cpu->ss);
        set_item(cpu, 0x12, cpu->ax);
        cpu->ax = bp16(cpu, -0xA);
        cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    }

    /* Button: type 7, word 0xC8, the label, box width - 10, centred. */
    cpu->ax = bp16(cpu, -0xA);
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16(cpu, cpu->ax, 1);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);       /* half a line gap */
    select_item(cpu);
    cpu->si = inc16(cpu, cpu->si);
    load_item(cpu);
    set_item(cpu, 0x0, 0x7);
    set_item(cpu, 0x2, 0xC8);                        /* screen: item +2 word, not a screen size */
    cpu->ax = bp16(cpu, 0xC);
    cpu->dx = bp16(cpu, 0xA);
    set_item(cpu, 0x14, cpu->ax);
    set_item(cpu, 0x12, cpu->dx);
    cpu->ax = bp16(cpu, -0x4);
    cpu->ax = flags_add16(cpu, cpu->ax, 0xFFF6);
    set_item(cpu, 0x8, cpu->ax);
    set_item(cpu, 0x4, centre(cpu, item(cpu, 0x8), SCREEN_CX)); /* screen: SCREEN_CX 160, horizontal centering */
    set_item(cpu, 0x6, cpu->di);
    far_call(cpu, SEG_10AE, fn_10F4A);
    cpu->ax = flags_add16(cpu, cpu->ax, 0x2);
    load_item(cpu);
    set_item(cpu, 0xA, cpu->ax);
    cpu->ax = bp16(cpu, 0xE);
    set_item(cpu, 0xC, cpu->ax);
    far_call(cpu, SEG_10AE, fn_10F4A);
    cpu->ax = shl16(cpu, cpu->ax, 1);
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);

    /* Type-6 item: word 2, no text, ds:[0x95F7] x ds:[0x95F5], centred. */
    set_bp16(cpu, -0x2, centre(cpu, mem_read16(cpu, cpu->ds, 0x95F7), SCREEN_CX)); /* screen: SCREEN_CX 160, horizontal centering */
    select_item(cpu);
    cpu->si = inc16(cpu, cpu->si);
    load_item(cpu);
    set_item(cpu, 0x0, 0x6);
    set_item(cpu, 0x2, 0x2);
    set_item(cpu, 0x14, 0x0);
    set_item(cpu, 0x12, 0x0);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x95F7);
    set_item(cpu, 0x8, cpu->ax);
    cpu->ax = bp16(cpu, -0x2);
    set_item(cpu, 0x4, cpu->ax);
    set_item(cpu, 0x6, cpu->di);
    cpu->ax = mem_read16(cpu, cpu->ds, 0x95F5);
    set_item(cpu, 0xA, cpu->ax);
    cpu->di = flags_add16(cpu, cpu->di, item(cpu, 0xA));

    /* The box: width, x centred on 160, height = bottom - top + 10. */
    cpu->ax = bp16(cpu, -0x4);
    set_bp16(cpu, DIALOG + 0xA, cpu->ax);
    set_bp16(cpu, DIALOG + 0x6, centre(cpu, cpu->ax, SCREEN_CX)); /* screen: SCREEN_CX 160, horizontal centering */
    cpu->ax = cpu->di;
    cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, DIALOG + 0x8));
    cpu->ax = flags_add16(cpu, cpu->ax, 0xA);
    set_bp16(cpu, DIALOG + 0xC, cpu->ax);

    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + DIALOG);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_10AE, run_dialog);
    pop_args(cpu, 0x4);
    set_bp16(cpu, -0xC, cpu->ax);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_130A0(CPU *cpu) { message_box(cpu); }
