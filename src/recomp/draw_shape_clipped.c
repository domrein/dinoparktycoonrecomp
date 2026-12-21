/*
 * draw_shape_clipped.c - cleaned body of fn_10224 (linear 0x10224).
 *
 * Far, C convention. Entry 0F0B:1174. Arguments: [bp+6] shape index (SI),
 * [bp+8] mode, [bp+0xA] x (DI), [bp+0xC] y, [bp+0xE] mirror flag. No value
 * returned (AX is whatever the unlock call leaves).
 *
 * Shapes are 0x19-byte records in the far table DG_FONT (ds:[0x97F9]):
 * +0 width (word), +2 height (byte), +3 / +5 left / right extent (words),
 * +8 bottom extent (byte), +9 and +0xD far data pointers (written here),
 * +0x11 data offset (word), +0x15 far resource handle.
 *
 * Clip rectangle (signed): ds:[0xA282] top, ds:[0xA284] left, ds:[0xA286]
 * bottom, ds:[0xA288] right. Mode 2 first sets the right edge to 0x27F (639,
 * world right edge); only the Mode X path puts 0x13F (319, screen right
 * edge) back afterwards, with set_plane_stride(0x140). The no-driver path
 * leaves 0x27F in place; kept as in the image.
 *
 * Fully outside the rectangle: nothing else happens (no lock, no draw).
 * Otherwise the resource is locked (fn_2F498; its DX:AX goes to +9 and +0xD,
 * then +0xD += +0x11), the shape is drawn by one of four far slots
 * (Mode X: ds:[0xA29A] clipped / ds:[0xA25C] whole; buffer: ds:[0xA2B6]
 * clipped / ds:[0xA260] whole) and unlocked (fn_2F5A7).
 *
 * The name draw_shape_clipped is inferred from behavior (no symbols or debug info).
 * fn_10224 is a one-line shim.
 *
 * src/recomp/fn_10224_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#ifdef DINO_DYNAMIC_VGA
#include "wide_wings.h"
#endif

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10224(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10224");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10224_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10224_000019:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0x0)); /* mov word ss:[bp+-0x6], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(0x0)); /* mov word ss:[bp+-0x8], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x0)); /* mov word ss:[bp+-0x16], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x12], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* mov al, byte es:[bx+0x8] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x14], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp ax, word ds:[0xA282] */
//     if (cc_ge(cpu)) goto L_fn_10224_00007E;  /* jge 0x007E */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_00007E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
//     if (cc_le(cpu)) goto L_fn_10224_00008A;  /* jle 0x008A */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_00008A:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x12))); /* mov ax, word ss:[bp+-0x12] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA282)); /* cmp ax, word ds:[0xA282] */
//     if (cc_ge(cpu)) goto L_fn_10224_0000A1;  /* jge 0x00A1 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA282)); /* mov ax, word ds:[0xA282] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* sub ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
// L_fn_10224_0000A1:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x14))); /* mov ax, word ss:[bp+-0x14] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA286)); /* cmp ax, word ds:[0xA286] */
//     if (cc_le(cpu)) goto L_fn_10224_0000B8;  /* jle 0x00B8 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA286)); /* mov ax, word ds:[0xA286] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* sub ax, word ss:[bp+0xC] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
// L_fn_10224_0000B8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x2); /* cmp word ss:[bp+0x8], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_10224_0000C4;  /* jne 0x00C4 */
//     mem_write16(cpu, cpu->ds, 0xA288, (uint16_t)(0x27F)); /* mov word ds:[0xA288], 0x27F */
// L_fn_10224_0000C4:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)), 0x0); /* cmp word ss:[bp+0xE], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10224_000141;  /* jne 0x0141 */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)))); /* add ax, word es:[bx+0x3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5)))); /* add ax, word es:[bx+0x5] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10224_0000FF;  /* jge 0x00FF */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_0000FF:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10224_00010B;  /* jle 0x010B */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_00010B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10224_000121;  /* jge 0x0121 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA284)); /* mov ax, word ds:[0xA284] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
// L_fn_10224_000121:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_g(cpu)) goto L_fn_10224_00012D;   /* jg 0x012D */
//     goto L_fn_10224_0001C3;                  /* jmp 0x01C3 */
// L_fn_10224_00012D:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA288)); /* mov ax, word ds:[0xA288] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->di)); /* sub ax, di */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     goto L_fn_10224_0001C3;                  /* jmp 0x01C3 */
//     goto L_fn_10224_0001C3;                  /* jmp 0x01C3 */
// L_fn_10224_000141:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x5)))); /* sub ax, word es:[bx+0x5] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xE], ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x3)))); /* sub ax, word es:[bx+0x3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x10], ax */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10224_000182;  /* jge 0x0182 */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_000182:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10224_00018E;  /* jle 0x018E */
//     goto L_fn_10224_0003DC;                  /* jmp 0x03DC */
// L_fn_10224_00018E:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x10))); /* mov ax, word ss:[bp+-0x10] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288)); /* cmp ax, word ds:[0xA288] */
//     if (cc_le(cpu)) goto L_fn_10224_0001A9;  /* jle 0x01A9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA288))); /* sub ax, word ds:[0xA288] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
// L_fn_10224_0001A9:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov ax, word ss:[bp+-0xE] */
//     flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284)); /* cmp ax, word ds:[0xA284] */
//     if (cc_ge(cpu)) goto L_fn_10224_0001C3;  /* jge 0x01C3 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16), (uint16_t)(0x1)); /* mov word ss:[bp+-0x16], 0x1 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)))); /* add ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xA284))); /* sub ax, word ds:[0xA284] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
// L_fn_10224_0001C3:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F498(cpu);                           /* call 2EE1:0688 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0xF], ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xD], dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->bx = (uint16_t)(0x19);              /* mov bx, 0x19 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), (uint16_t)(cpu->dx)); /* mov word es:[bx+0xB], dx */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x9], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x11))); /* mov ax, word es:[bx+0x11] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD)), cpu->ax))); /* add word es:[bx+0xD], ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA27E), 0x0); /* cmp word ds:[0xA27E], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10224_000240;  /* jne 0x0240 */
//     goto L_fn_10224_000319;                  /* jmp 0x0319 */
// L_fn_10224_000240:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov ax, word ss:[bp+0x8] */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_10224_000253;   /* je 0x0253 */
//     flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
//     if (cc_e(cpu)) goto L_fn_10224_00026C;   /* je 0x026C */
//     flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
//     if (cc_e(cpu)) goto L_fn_10224_00025D;   /* je 0x025D */
//     goto L_fn_10224_00027F;                  /* jmp 0x027F */
// L_fn_10224_000253:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     goto L_fn_10224_00028C;                  /* jmp 0x028C */
// L_fn_10224_00025D:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
//     goto L_fn_10224_00028C;                  /* jmp 0x028C */
// L_fn_10224_00026C:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(0x2)); /* mov word ss:[bp+-0x18], 0x2 */
//     cpu->ax = (uint16_t)(0x280);             /* mov ax, 0x280 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     goto L_fn_10224_00028C;                  /* jmp 0x028C */
// L_fn_10224_00027F:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x18], ax */
// L_fn_10224_00028C:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10224_0002C6;   /* je 0x02C6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* push word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x97FB)); /* push word ds:[0x97FB] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0xA29A; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA29A] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x16)); /* add sp, 0x16 */
//     goto L_fn_10224_0002F8;                  /* jmp 0x02F8 */
// L_fn_10224_0002C6:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x18))); /* push word ss:[bp+-0x18] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x97FB)); /* push word ds:[0x97FB] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0xA25C; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA25C] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x16)); /* add sp, 0x16 */
// L_fn_10224_0002F8:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x2); /* cmp word ss:[bp+0x8], 0x2 */
//     if (cc_e(cpu)) goto L_fn_10224_000301;   /* je 0x0301 */
//     goto L_fn_10224_0003BF;                  /* jmp 0x03BF */
// L_fn_10224_000301:;
//     cpu->ax = (uint16_t)(0x140);             /* mov ax, 0x140 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B099(cpu);                           /* call 091D:1EC9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ds, 0xA288, (uint16_t)(0x13F)); /* mov word ds:[0xA288], 0x13F */
//     goto L_fn_10224_0003BF;                  /* jmp 0x03BF */
//     goto L_fn_10224_0003BF;                  /* jmp 0x03BF */
// L_fn_10224_000319:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_ne(cpu)) goto L_fn_10224_00032B;  /* jne 0x032B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x0)); /* mov word ss:[bp+-0x2], 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0x0)); /* mov word ss:[bp+-0x4], 0x0 */
//     goto L_fn_10224_00034D;                  /* jmp 0x034D */
// L_fn_10224_00032B:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x2); /* cmp word ss:[bp+0x8], 0x2 */
//     if (cc_ne(cpu)) goto L_fn_10224_000340;  /* jne 0x0340 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C1)); /* mov ax, word ds:[0xA0C1] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0BF)); /* mov dx, word ds:[0xA0BF] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     goto L_fn_10224_00034D;                  /* jmp 0x034D */
// L_fn_10224_000340:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C5)); /* mov ax, word ds:[0xA0C5] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA0C3)); /* mov dx, word ds:[0xA0C3] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
// L_fn_10224_00034D:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x16)), 0x0); /* cmp word ss:[bp+-0x16], 0x0 */
//     if (cc_e(cpu)) goto L_fn_10224_00038A;   /* je 0x038A */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x97FB)); /* push word ds:[0x97FB] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0xA2B6; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA2B6] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
//     goto L_fn_10224_0003BF;                  /* jmp 0x03BF */
// L_fn_10224_00038A:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* push word ss:[bp+-0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* push word ss:[bp+-0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x97FB)); /* push word ds:[0x97FB] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { uint16_t _o=0xA260; uint16_t _s=cpu->ds; push16(cpu,SEG_0F0B); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0xA260] */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x18)); /* add sp, 0x18 */
// L_fn_10224_0003BF:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x17))); /* push word es:[bx+0x17] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x15))); /* push word es:[bx+0x15] */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_2F5A7(cpu);                           /* call 2EE1:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
// L_fn_10224_0003DC:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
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
#define DG_CLIP_TOP     0xA282
#define DG_CLIP_LEFT    0xA284
#define DG_CLIP_BOTTOM  0xA286
#define DG_CLIP_RIGHT   0xA288
#define SHAPE_SIZE      0x19      /* bytes per DG_FONT record */


/* Locals (negative bp offsets). */
#define L_BUF_SEG   0x2
#define L_BUF_OFF   0x4
#define L_SKIP_X    0x6
#define L_SKIP_Y    0x8
#define L_WIDTH     0xA
#define L_HEIGHT    0xC
#define L_X0        0xE
#define L_X1        0x10
#define L_Y0        0x12
#define L_Y1        0x14
#define L_CLIPPED   0x16
#define L_WINDOW    0x18

static uint16_t local16(CPU *cpu, uint16_t neg)
{
    return mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg));
}

static void set_local16(CPU *cpu, uint16_t neg, uint16_t v)
{
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - neg), v);
}

static uint16_t dsw(CPU *cpu, uint16_t off) { return mem_read16(cpu, cpu->ds, off); }

/* imul r16: DX:AX = AX * by (signed); CF = OF = high word significant. */
static void imul_ax(CPU *cpu, uint16_t by)
{
    int32_t r = (int32_t)(int16_t)cpu->ax * (int16_t)by;
    cpu->ax = (uint16_t)r;
    cpu->dx = (uint16_t)((uint32_t)r >> 16);
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
        ((uint32_t)r != (uint32_t)(int32_t)(int16_t)r ? (FLAG_CF | FLAG_OF) : 0));
}

/* mov ax, si; mov dx, 0x19; imul dx; les bx, DG_FONT; add bx, ax */
static void les_shape(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = SHAPE_SIZE;
    imul_ax(cpu, cpu->dx);
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->es = dsw(cpu, DG_FONT + 2);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
}

/* Same with mov bx, DG_FONT (ES as already loaded). */
static void bx_shape(CPU *cpu)
{
    cpu->ax = cpu->si;
    cpu->dx = SHAPE_SIZE;
    imul_ax(cpu, cpu->dx);
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
}

static uint16_t shape16(CPU *cpu, uint16_t field) { return mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + field)); }
static uint16_t shape8(CPU *cpu, uint16_t field) { return mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + field)); }

static void call_set_plane_stride(CPU *cpu, uint16_t stride)
{
    cpu->ax = stride;
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_0B099(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 2);
}

/* Push (0, mirror, height, skip y, width, skip x, y, x). */
static void push_draw_args(CPU *cpu)
{
    cpu->ax = 0;
    flags_logic16(cpu, 0);
    push16(cpu, cpu->ax);
    push16(cpu, arg16(cpu, 0xE));
    push16(cpu, local16(cpu, L_HEIGHT));
    push16(cpu, local16(cpu, L_SKIP_Y));
    push16(cpu, local16(cpu, L_WIDTH));
    push16(cpu, local16(cpu, L_SKIP_X));
    push16(cpu, arg16(cpu, 0xC));
    push16(cpu, cpu->di);
}

/* Push the record's far address (DG_FONT segment : offset + 0x19 * SI)
 * and call the far slot at ds:[slot]; drop nbytes. */
static void call_draw_slot(CPU *cpu, uint16_t slot, uint16_t nbytes)
{
    cpu->ax = cpu->si;
    cpu->dx = SHAPE_SIZE;
    imul_ax(cpu, cpu->dx);
    cpu->dx = dsw(cpu, DG_FONT);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
    push16(cpu, dsw(cpu, DG_FONT + 2));
    push16(cpu, cpu->dx);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu, dsw(cpu, (uint16_t)(slot + 2)), dsw(cpu, slot));
    cpu->sp = flags_add16(cpu, cpu->sp, nbytes);
}

/* mov al, ds:[0x4292]; mov ah, 0; neg ax; sbb ax, ax; inc ax */
static void other_window(CPU *cpu)
{
    cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
    cpu->ah = 0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);
    cpu->ax = (uint16_t)flags_sbb(cpu, cpu->ax, cpu->ax, 16);
    cpu->ax = inc16(cpu, cpu->ax);
}

#ifdef DINO_DYNAMIC_VGA
static void draw_shape_wings_locked(CPU *cpu, int wing_page)
{
    if (wing_page != 0 && wing_page != 1) return;
    les_shape(cpu);
    wide_wings_draw_rle_sprite(cpu, wing_page,
        shape16(cpu, 0x0),
        shape16(cpu, 0xB), shape16(cpu, 0x9),
        shape16(cpu, 0xF), shape16(cpu, 0xD),
        (int16_t)cpu->di, (int16_t)arg16(cpu, 0xC), arg16(cpu, 0xE) != 0,
        (int16_t)dsw(cpu, DG_CLIP_LEFT), (int16_t)dsw(cpu, DG_CLIP_RIGHT),
        (int16_t)dsw(cpu, DG_CLIP_TOP), (int16_t)dsw(cpu, DG_CLIP_BOTTOM));
}

static void maybe_draw_shape_wings_only(CPU *cpu)
{
    if (!wide_wings_active() || arg16(cpu, 0x8) == 2 || dsw(cpu, DG_MODEX_DRIVER) == 0)
        return;
    int16_t x0 = (int16_t)local16(cpu, L_X0);
    int16_t x1 = (int16_t)local16(cpu, L_X1);
    if (x1 < -WIDE_WING_W || x0 >= VGA_MIN_W + WIDE_WING_W) return;
    int sel = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL) != 0 ? 1 : 0;
    int wing_page = (arg16(cpu, 0x8) == 0) ? sel : (sel ^ 1);
    les_shape(cpu);
    uint16_t width = shape16(cpu, 0x0);
    uint16_t pix_delta = shape16(cpu, 0x11);
    uint16_t h_hi = shape16(cpu, 0x17);
    uint16_t h_lo = shape16(cpu, 0x15);
    push16(cpu, h_hi);
    push16(cpu, h_lo);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_2F498(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
    uint16_t cmd_seg = cpu->dx;
    uint16_t cmd_off = cpu->ax;
    wide_wings_draw_rle_sprite(cpu, wing_page, width,
        cmd_seg, cmd_off, cmd_seg, (uint16_t)(cmd_off + pix_delta),
        (int16_t)cpu->di, (int16_t)arg16(cpu, 0xC), arg16(cpu, 0xE) != 0,
        (int16_t)dsw(cpu, DG_CLIP_LEFT), (int16_t)dsw(cpu, DG_CLIP_RIGHT),
        (int16_t)dsw(cpu, DG_CLIP_TOP), (int16_t)dsw(cpu, DG_CLIP_BOTTOM));
    push16(cpu, h_hi);
    push16(cpu, h_lo);
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_2F5A7(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
}
#endif

static void finish(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void draw_shape_clipped(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("draw_shape_clipped");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x18);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = arg16(cpu, 0x6);                  /* shape index */
    cpu->di = arg16(cpu, 0xA);                  /* x */
    stack_check(cpu, SEG_0F0B);

    les_shape(cpu);
    cpu->ax = shape16(cpu, 0x0);
    set_local16(cpu, L_WIDTH, cpu->ax);
    bx_shape(cpu);
    cpu->al = (uint8_t)shape8(cpu, 0x2);
    cpu->ah = 0;
    set_local16(cpu, L_HEIGHT, cpu->ax);
    set_local16(cpu, L_SKIP_X, 0);
    set_local16(cpu, L_SKIP_Y, 0);
    set_local16(cpu, L_CLIPPED, 0);
    cpu->ax = arg16(cpu, 0xC);
    set_local16(cpu, L_Y0, cpu->ax);
    bx_shape(cpu);
    cpu->al = (uint8_t)shape8(cpu, 0x8);
    cpu->ah = 0;
    cpu->dx = flags_add16(cpu, arg16(cpu, 0xC), cpu->ax);
    set_local16(cpu, L_Y1, cpu->dx);

    /* Vertical clip. */
    cpu->ax = local16(cpu, L_Y1);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_TOP));
    if (!cc_ge(cpu)) { finish(cpu); return; }
    cpu->ax = local16(cpu, L_Y0);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_BOTTOM));
    if (!cc_le(cpu)) { finish(cpu); return; }
    cpu->ax = local16(cpu, L_Y0);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_TOP));
    if (!cc_ge(cpu)) {
        set_local16(cpu, L_CLIPPED, 1);
        cpu->ax = flags_sub16(cpu, dsw(cpu, DG_CLIP_TOP), arg16(cpu, 0xC));
        set_local16(cpu, L_SKIP_Y, cpu->ax);
    }
    cpu->ax = local16(cpu, L_Y1);
    flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_BOTTOM));
    if (!cc_le(cpu)) {
        set_local16(cpu, L_CLIPPED, 1);
        cpu->ax = flags_sub16(cpu, dsw(cpu, DG_CLIP_BOTTOM), arg16(cpu, 0xC));
        set_local16(cpu, L_HEIGHT, cpu->ax);
    }

    /* Mode 2 draws into the 640-wide world: widen the right edge. */
    flags_cmp16(cpu, arg16(cpu, 0x8), 2);
    if (arg16(cpu, 0x8) == 2)
        mem_write16(cpu, cpu->ds, DG_CLIP_RIGHT, WORLD_RIGHT);

    /* Horizontal clip. */
    flags_cmp16(cpu, arg16(cpu, 0xE), 0);
    if (arg16(cpu, 0xE) == 0) {
        les_shape(cpu);
        cpu->ax = flags_add16(cpu, cpu->di, shape16(cpu, 0x3));
        set_local16(cpu, L_X0, cpu->ax);
        bx_shape(cpu);
        cpu->ax = flags_add16(cpu, cpu->di, shape16(cpu, 0x5));
        set_local16(cpu, L_X1, cpu->ax);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_LEFT));
        if (!cc_ge(cpu)) {
#ifdef DINO_DYNAMIC_VGA
            maybe_draw_shape_wings_only(cpu);
#endif
            finish(cpu); return;
        }
        cpu->ax = local16(cpu, L_X0);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_RIGHT));
        if (!cc_le(cpu)) {
#ifdef DINO_DYNAMIC_VGA
            maybe_draw_shape_wings_only(cpu);
#endif
            finish(cpu); return;
        }
        cpu->ax = local16(cpu, L_X0);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_LEFT));
        if (!cc_ge(cpu)) {
            set_local16(cpu, L_CLIPPED, 1);
            cpu->ax = flags_sub16(cpu, dsw(cpu, DG_CLIP_LEFT), cpu->di);
            set_local16(cpu, L_SKIP_X, cpu->ax);
        }
        cpu->ax = local16(cpu, L_X1);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_RIGHT));
        if (cc_g(cpu)) {
            set_local16(cpu, L_CLIPPED, 1);
            cpu->ax = flags_sub16(cpu, dsw(cpu, DG_CLIP_RIGHT), cpu->di);
            cpu->ax = inc16(cpu, cpu->ax);
            set_local16(cpu, L_WIDTH, cpu->ax);
        }
    } else {
        /* Mirrored: extents measured from the right end, x + width - 1. */
        cpu->ax = flags_add16(cpu, cpu->di, local16(cpu, L_WIDTH));
        cpu->ax = dec16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        les_shape(cpu);
        cpu->ax = pop16(cpu);
        cpu->ax = flags_sub16(cpu, cpu->ax, shape16(cpu, 0x5));
        set_local16(cpu, L_X0, cpu->ax);
        cpu->ax = flags_add16(cpu, cpu->di, local16(cpu, L_WIDTH));
        cpu->ax = dec16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        bx_shape(cpu);
        cpu->ax = pop16(cpu);
        cpu->ax = flags_sub16(cpu, cpu->ax, shape16(cpu, 0x3));
        set_local16(cpu, L_X1, cpu->ax);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_LEFT));
        if (!cc_ge(cpu)) {
#ifdef DINO_DYNAMIC_VGA
            maybe_draw_shape_wings_only(cpu);
#endif
            finish(cpu); return;
        }
        cpu->ax = local16(cpu, L_X0);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_RIGHT));
        if (!cc_le(cpu)) {
#ifdef DINO_DYNAMIC_VGA
            maybe_draw_shape_wings_only(cpu);
#endif
            finish(cpu); return;
        }
        cpu->ax = local16(cpu, L_X1);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_RIGHT));
        if (!cc_le(cpu)) {
            set_local16(cpu, L_CLIPPED, 1);
            cpu->ax = flags_add16(cpu, cpu->di, local16(cpu, L_WIDTH));
            cpu->ax = flags_sub16(cpu, cpu->ax, dsw(cpu, DG_CLIP_RIGHT));
            cpu->ax = dec16(cpu, cpu->ax);
            set_local16(cpu, L_SKIP_X, cpu->ax);
        }
        cpu->ax = local16(cpu, L_X0);
        flags_cmp16(cpu, cpu->ax, dsw(cpu, DG_CLIP_LEFT));
        if (!cc_ge(cpu)) {
            set_local16(cpu, L_CLIPPED, 1);
            cpu->ax = flags_add16(cpu, cpu->di, local16(cpu, L_WIDTH));
            cpu->ax = flags_sub16(cpu, cpu->ax, dsw(cpu, DG_CLIP_LEFT));
            set_local16(cpu, L_WIDTH, cpu->ax);
        }
    }

    /* Lock the shape's data: DX:AX to +0xD and +9, then +0xD += +0x11. */
    les_shape(cpu);
    push16(cpu, shape16(cpu, 0x17));
    push16(cpu, shape16(cpu, 0x15));
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_2F498(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
    push16(cpu, cpu->ax);
    cpu->ax = cpu->si;
    cpu->bx = SHAPE_SIZE;
    push16(cpu, cpu->dx);
    imul_ax(cpu, cpu->bx);
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->es = dsw(cpu, DG_FONT + 2);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->ax = pop16(cpu);                       /* the lock's DX */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xF), cpu->ax);
    cpu->dx = pop16(cpu);                       /* the lock's AX */
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD), cpu->dx);
    push16(cpu, cpu->ax);
    cpu->ax = cpu->si;
    cpu->bx = SHAPE_SIZE;
    push16(cpu, cpu->dx);
    imul_ax(cpu, cpu->bx);
    cpu->bx = dsw(cpu, DG_FONT);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    cpu->ax = pop16(cpu);
    cpu->dx = pop16(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xB), cpu->dx);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x9), cpu->ax);
    bx_shape(cpu);
    cpu->ax = shape16(cpu, 0x11);
    push16(cpu, cpu->ax);
    bx_shape(cpu);
    cpu->ax = pop16(cpu);
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xD),
                flags_add16(cpu, shape16(cpu, 0xD), cpu->ax));

    flags_cmp16(cpu, dsw(cpu, DG_MODEX_DRIVER), 0);
    if (dsw(cpu, DG_MODEX_DRIVER) != 0) {
        /* Window: 0 -> selected, 2 -> 2 (640-wide world), others -> the other. */
        cpu->ax = arg16(cpu, 0x8);
        flags_logic16(cpu, cpu->ax);
        if (cpu->ax == 0) {
            cpu->al = mem_read8(cpu, cpu->ds, DG_WINDOW_SEL);
            cpu->ah = 0;
            set_local16(cpu, L_WINDOW, cpu->ax);
        } else {
            flags_cmp16(cpu, cpu->ax, 2);
            if (cpu->ax == 2) {
                set_local16(cpu, L_WINDOW, 2);
                call_set_plane_stride(cpu, WORLD_STRIDE);
            } else {
                flags_cmp16(cpu, cpu->ax, 3);
                other_window(cpu);              /* mode 3 and any other mode */
                set_local16(cpu, L_WINDOW, cpu->ax);
            }
        }
        flags_cmp16(cpu, local16(cpu, L_CLIPPED), 0);
        push_draw_args(cpu);
        push16(cpu, local16(cpu, L_WINDOW));
        if (local16(cpu, L_CLIPPED) != 0)
            call_draw_slot(cpu, 0xA29A, 0x16);
        else
            call_draw_slot(cpu, 0xA25C, 0x16);
#ifdef DINO_DYNAMIC_VGA
        if (wide_wings_active() && arg16(cpu, 0x8) != 2
            && ((int16_t)local16(cpu, L_X0) < 0 || (int16_t)local16(cpu, L_X1) >= VGA_MIN_W))
            draw_shape_wings_locked(cpu, (int)local16(cpu, L_WINDOW));
#endif
        flags_cmp16(cpu, arg16(cpu, 0x8), 2);
        if (arg16(cpu, 0x8) == 2) {
            call_set_plane_stride(cpu, SCREEN_STRIDE);
            mem_write16(cpu, cpu->ds, DG_CLIP_RIGHT, SCREEN_RIGHT);
        }
    } else {
        /* Buffer: 0 -> 0:0, 2 -> ds:[0xA0BF], others -> ds:[0xA0C3]. */
        flags_cmp16(cpu, arg16(cpu, 0x8), 0);
        if (arg16(cpu, 0x8) == 0) {
            set_local16(cpu, L_BUF_SEG, 0);
            set_local16(cpu, L_BUF_OFF, 0);
        } else {
            flags_cmp16(cpu, arg16(cpu, 0x8), 2);
            if (arg16(cpu, 0x8) == 2) {
                cpu->ax = dsw(cpu, 0xA0C1);
                cpu->dx = dsw(cpu, 0xA0BF);
            } else {
                cpu->ax = dsw(cpu, 0xA0C5);
                cpu->dx = dsw(cpu, 0xA0C3);
            }
            set_local16(cpu, L_BUF_SEG, cpu->ax);
            set_local16(cpu, L_BUF_OFF, cpu->dx);
        }
        flags_cmp16(cpu, local16(cpu, L_CLIPPED), 0);
        push_draw_args(cpu);
        push16(cpu, local16(cpu, L_BUF_SEG));
        push16(cpu, local16(cpu, L_BUF_OFF));
        if (local16(cpu, L_CLIPPED) != 0)
            call_draw_slot(cpu, 0xA2B6, 0x18);
        else
            call_draw_slot(cpu, 0xA260, 0x18);
    }

    les_shape(cpu);
    push16(cpu, shape16(cpu, 0x17));
    push16(cpu, shape16(cpu, 0x15));
    push16(cpu, SEG_0F0B);
    push16(cpu, 0xFFFF);
    fn_2F5A7(cpu);
    cpu->sp = flags_add16(cpu, cpu->sp, 4);
    finish(cpu);
}

void fn_10224(CPU *cpu) { draw_shape_clipped(cpu); }
