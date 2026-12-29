/*
 * draw_quarterly_admission_columns.c - cleaned body of fn_21A8F (linear 0x21A8F, 202C:17CF).
 *
 * Far, no arguments. Frame of 0x2A bytes. SI and DI saved. Stack check.
 * Called near from office_screen_handler (fn_2220C) for pages 4 and 5
 * (page 3 skips it) and from office_report_handler (fn_22A6D) when the
 * office page ds:[0x6254] < 7.
 *
 *   mask = ds:0xBAEC[ds:[0x6254]] (word table, index * 2)
 *   si = index of the lowest set bit of mask, scanning bits 0..4; 5 if none
 *   page 4: ptr A = ds:0xCA13 + si*0x18, ptr B = ds:0xC99B + si*0x18, flag 0
 *   else:   ptr A = ds:0xC99B + si*0x18, ptr B = ds:0xCA13 + si*0x18, flag 1
 *   ptr C = ds:0xCA8B + si*0x18; saved index [bp-0x2A] = si
 *   x = 0x188, y = 0x2D, h = 9; select_font(0); di = 0
 *   for column = 0; column < 4; column++:
 *     value = 0; total = 0
 *     for k = 0; k < 3; k++:
 *       if saved index == 0 and di > ds:[0xCCFE] (signed): stop
 *       value = *ptr A
 *       total = fn_2BA4A(flag, value, *ptr B, *ptr C)
 *       ptr A, ptr B, ptr C += 2; di++; 
 *     width = 0x20
 *     mark_dirty_rect_both(x, width, y, 0x14)
 *     fill_rect_on_page(2, x, width, y, h, 0x9F)   (AL = 2, AH as left)
 *     sprintf(buf, "%d", value); draw centered in the box, color 0xF9, mode 2
 *     width = 0x2C
 *     fill_rect_on_page(2, x, width, y, h, 0x9F)
 *     sprintf(buf, "%d", total); draw centered; x += 0x30
 *   Centering: x + y/2 - width/2, halves by cwd/sub/sar (toward zero).
 *
 * The name draw_quarterly_admission_columns is inferred from behavior.
 * fn_21A8F is a one-line shim.
 *
 * src/recomp/fn_21A8F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_21A8F(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_21A8F");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2A)); /* sub sp, 0x2A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_21A8F_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_21A8F_000013:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov bx, word ds:[0x6254] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514))); /* mov ax, word ds:[bx+-0x4514] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(0x1)); /* mov word ss:[bp+-0x10], 0x1 */
//     goto L_fn_21A8F_000035;                  /* jmp 0x0035 */
// L_fn_21A8F_000029:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)) & cpu->ax); /* test word ss:[bp+-0x4], ax */
//     if (cc_ne(cpu)) goto L_fn_21A8F_00003A;  /* jne 0x003A */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
//     { uint16_t _v = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10)); uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(_r)); } } /* shl word ss:[bp+-0x10], 0x1 */
// L_fn_21A8F_000035:;
//     flags_cmp16(cpu, cpu->si, 0x5);          /* cmp si, 0x5 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_21A8F_000029;   /* jl 0x0029 */
// L_fn_21A8F_00003A:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x4); /* cmp word ds:[0x6254], 0x4 */
//     if (cc_ne(cpu)) goto L_fn_21A8F_000068;  /* jne 0x0068 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCA13)); /* add ax, 0xCA13 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x14], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC99B)); /* add ax, 0xC99B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x1C], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x0)); /* mov word ss:[bp+-0x12], 0x0 */
//     goto L_fn_21A8F_00008D;                  /* jmp 0x008D */
// L_fn_21A8F_000068:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xC99B)); /* add ax, 0xC99B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x14], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x16], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCA13)); /* add ax, 0xCA13 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1C), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x1C], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1E], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(0x1)); /* mov word ss:[bp+-0x12], 0x1 */
// L_fn_21A8F_00008D:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A), (uint16_t)(cpu->si)); /* mov word ss:[bp+-0x2A], si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A))); /* mov ax, word ss:[bp+-0x2A] */
//     cpu->dx = (uint16_t)(0x18);              /* mov dx, 0x18 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xCA8B)); /* add ax, 0xCA8B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x18], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x1A], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x188)); /* mov word ss:[bp+-0x2], 0x188 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x2D)); /* mov word ss:[bp+-0x6], 0x2D */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x9)); /* mov word ss:[bp+-0x8], 0x9 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(0x0)); /* mov word ss:[bp+-0xA], 0x0 */
//     goto L_fn_21A8F_00020E;                  /* jmp 0x020E */
// L_fn_21A8F_0000C5:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_21A8F_00010F;                  /* jmp 0x010F */
// L_fn_21A8F_0000D1:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2A)), 0x0); /* cmp word ss:[bp+-0x2A], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_21A8F_0000DD;  /* jne 0x00DD */
//     flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, 0xCCFE)); /* cmp di, word ds:[0xCCFE] */
//     if (cc_g(cpu)) goto L_fn_21A8F_000114;   /* jg 0x0114 */
// L_fn_21A8F_0000DD:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x16) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x16] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1A) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1A] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x1E) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x1E] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* push word ss:[bp+-0x12] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2BA4A(cpu);                           /* call 28FF:2A5A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x2))); /* add word ss:[bp+-0x16], 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1E)), 0x2))); /* add word ss:[bp+-0x1E], 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x1A)), 0x2))); /* add word ss:[bp+-0x1A], 0x2 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_21A8F_00010F:;
//     flags_cmp16(cpu, cpu->si, 0x3);          /* cmp si, 0x3 */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_21A8F_0000D1;   /* jl 0x00D1 */
// L_fn_21A8F_000114:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x20)); /* mov word ss:[bp+-0x4], 0x20 */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x2C)); /* mov word ss:[bp+-0x4], 0x2C */
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* push word ss:[bp+-0xE] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6499);            /* mov ax, 0x6499 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov ax, word ss:[bp+-0x6] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov dx, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28)); /* lea ax, word ss:[bp+-0x28] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x30))); /* add word ss:[bp+-0x2], 0x30 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ss:[bp+-0xA] */
// L_fn_21A8F_00020E:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)), 0x4); /* cmp word ss:[bp+-0xA], 0x4 */
//     if (cc_ge(cpu)) goto L_fn_21A8F_000217;  /* jge 0x0217 */
//     RECOMP_TICK(cpu);
//     goto L_fn_21A8F_0000C5;                  /* jmp 0x00C5 */
// L_fn_21A8F_000217:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PAGE_MASKS     (-0x4514) /* ds:0xBAEC */
#define TABLE_C99B     0xC99B
#define TABLE_CA13     0xCA13
#define TABLE_CA8B     0xCA8B
#define REPORT_PAGE    0x6254
#define MONTH          0xCCFE
#define FMT_D          0x6499   /* "%d" */

#define L_X        (-0x2)
#define L_WIDTH    (-0x4)
#define L_Y        (-0x6)
#define L_H        (-0x8)
#define L_COL      (-0xA)
#define L_VALUE    (-0xC)
#define L_TOTAL    (-0xE)
#define L_BIT      (-0x10)
#define L_FLAG     (-0x12)
#define L_A_SEG    (-0x14)
#define L_A_OFF    (-0x16)
#define L_C_SEG    (-0x18)
#define L_C_OFF    (-0x1A)
#define L_B_SEG    (-0x1C)
#define L_B_OFF    (-0x1E)
#define L_TEXT     (-0x28)
#define L_INDEX    (-0x2A)

#define PUSH_LOCAL(off) push16(cpu, cpu->ss); cpu->ax = (uint16_t)(cpu->bp + (off)); push16(cpu, cpu->ax)
#define LES_LOCAL(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }
#define CWD_AX() (cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000)

/* ptr = ds:(base + si * 0x18), stored as seg [bp+seg_off], off [bp+off_off]. */
static void set_row_ptr(CPU *cpu, uint16_t base, int seg_off, int off_off)
{
    cpu->ax = cpu->si;
    cpu->dx = 0x18;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, base);
    set_bp16(cpu, seg_off, cpu->ds);
    set_bp16(cpu, off_off, cpu->ax);
}

/* Fill, format and draw one centered number in the current box. */
static void draw_centered_number(CPU *cpu, int value_off)
{
    cpu->al = 0x9F;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, L_H));
    push16(cpu, bp16(cpu, L_Y));
    push16(cpu, bp16(cpu, L_WIDTH));
    push16(cpu, bp16(cpu, L_X));
    cpu->al = 0x2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0FA1E);        /* fill_rect_on_page */
    pop_args(cpu, 0xC);
    push16(cpu, bp16(cpu, value_off));
    push16(cpu, cpu->ds);
    cpu->ax = FMT_D;
    push16(cpu, cpu->ax);
    PUSH_LOCAL(L_TEXT);
    far_call(cpu, SEG_202C, fn_05BE8);        /* sprintf */
    pop_args(cpu, 0xA);
    cpu->al = 0xF9;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, L_WIDTH));
    PUSH_LOCAL(L_TEXT);
    far_call(cpu, SEG_202C, fn_10FD9);        /* string_pixel_width */
    pop_args(cpu, 0x4);
    CWD_AX();
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16(cpu, cpu->ax, 0x1);
    push16(cpu, cpu->ax);
    cpu->ax = bp16(cpu, L_Y);
    CWD_AX();
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16(cpu, cpu->ax, 0x1);
    cpu->dx = bp16(cpu, L_X);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
    cpu->ax = pop16(cpu);
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    push16(cpu, cpu->dx);
    PUSH_LOCAL(L_TEXT);
    far_call(cpu, SEG_202C, fn_1101A);        /* draw_string */
    pop_args(cpu, 0xC);
}

/* Linear 0x21A8F. */
void draw_quarterly_admission_columns(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21A8F");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x2A);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_202C);

    cpu->bx = mem_read16(cpu, cpu->ds, REPORT_PAGE);
    cpu->bx = shl16(cpu, cpu->bx, 0x1);
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PAGE_MASKS));
    set_bp16(cpu, L_WIDTH, cpu->ax);
    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    set_bp16(cpu, L_BIT, 0x1);
    for (;;) {
        flags_cmp16(cpu, cpu->si, 0x5);
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        cpu->ax = bp16(cpu, L_BIT);
        flags_logic16(cpu, bp16(cpu, L_WIDTH) & cpu->ax);
        if (!cc_e(cpu))
            break;
        cpu->si = inc16(cpu, cpu->si);
        set_bp16(cpu, L_BIT, shl16(cpu, bp16(cpu, L_BIT), 0x1));
    }

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, REPORT_PAGE), 0x4);
    if (cc_e(cpu)) {
        set_row_ptr(cpu, TABLE_CA13, L_A_SEG, L_A_OFF);
        set_row_ptr(cpu, TABLE_C99B, L_B_SEG, L_B_OFF);
        set_bp16(cpu, L_FLAG, 0x0);
    } else {
        set_row_ptr(cpu, TABLE_C99B, L_A_SEG, L_A_OFF);
        set_row_ptr(cpu, TABLE_CA13, L_B_SEG, L_B_OFF);
        set_bp16(cpu, L_FLAG, 0x1);
    }
    set_bp16(cpu, L_INDEX, cpu->si);
    cpu->ax = bp16(cpu, L_INDEX);
    cpu->dx = 0x18;
    imul16(cpu, cpu->dx);
    cpu->ax = flags_add16(cpu, cpu->ax, TABLE_CA8B);
    set_bp16(cpu, L_C_SEG, cpu->ds);
    set_bp16(cpu, L_C_OFF, cpu->ax);
    set_bp16(cpu, L_X, 0x188);
    set_bp16(cpu, L_Y, 0x2D);
    set_bp16(cpu, L_H, 0x9);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10F17);        /* select_font(0) */
    pop_args(cpu, 0x2);
    cpu->di = logic16(cpu, cpu->di ^ cpu->di);
    set_bp16(cpu, L_COL, 0x0);

    for (;;) {
        flags_cmp16(cpu, bp16(cpu, L_COL), 0x4);
        if (cc_ge(cpu))
            break;
        RECOMP_TICK(cpu);

        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        set_bp16(cpu, L_TOTAL, cpu->ax);
        set_bp16(cpu, L_VALUE, cpu->ax);
        cpu->si = logic16(cpu, cpu->si ^ cpu->si);
        for (;;) {
            flags_cmp16(cpu, cpu->si, 0x3);
            RECOMP_TICK(cpu);
            if (!cc_l(cpu))
                break;
            flags_cmp16(cpu, bp16(cpu, L_INDEX), 0x0);
            if (cc_e(cpu)) {
                flags_cmp16(cpu, cpu->di, mem_read16(cpu, cpu->ds, MONTH));
                if (cc_g(cpu))
                    break;
            }
            LES_LOCAL(L_A_OFF);
            cpu->ax = mem_read16(cpu, cpu->es, cpu->bx);
            set_bp16(cpu, L_VALUE, cpu->ax);
            LES_LOCAL(L_C_OFF);
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
            LES_LOCAL(L_B_OFF);
            push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
            push16(cpu, cpu->ax);
            push16(cpu, bp16(cpu, L_FLAG));
            far_call(cpu, SEG_202C, fn_2BA4A);
            pop_args(cpu, 0x8);
            set_bp16(cpu, L_TOTAL, cpu->ax);
            set_bp16(cpu, L_A_OFF, flags_add16(cpu, bp16(cpu, L_A_OFF), 0x2));
            set_bp16(cpu, L_B_OFF, flags_add16(cpu, bp16(cpu, L_B_OFF), 0x2));
            set_bp16(cpu, L_C_OFF, flags_add16(cpu, bp16(cpu, L_C_OFF), 0x2));
            cpu->di = inc16(cpu, cpu->di);
            cpu->si = inc16(cpu, cpu->si);
        }

        set_bp16(cpu, L_WIDTH, 0x20);
        cpu->ax = 0x14;
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, L_Y));
        push16(cpu, bp16(cpu, L_WIDTH));
        push16(cpu, bp16(cpu, L_X));
        far_call(cpu, SEG_202C, fn_0C33E);    /* mark_dirty_rect_both */
        pop_args(cpu, 0x8);
        draw_centered_number(cpu, L_VALUE);
        set_bp16(cpu, L_WIDTH, 0x2C);
        draw_centered_number(cpu, L_TOTAL);
        set_bp16(cpu, L_X, flags_add16(cpu, bp16(cpu, L_X), 0x30));
        set_bp16(cpu, L_COL, inc16(cpu, bp16(cpu, L_COL)));
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x21A8F: address shim for existing call sites. */
void fn_21A8F(CPU *cpu) { draw_quarterly_admission_columns(cpu); }
