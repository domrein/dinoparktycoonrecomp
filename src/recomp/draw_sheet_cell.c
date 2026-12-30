/*
 * draw_sheet_cell.c - cleaned body of fn_0AE54 (linear 0x0AE54).
 *
 * Far, entry 091D:1C84. No direct caller, no far call in the image and no
 * slot store of 091D:1C84 were found; it is reached only through the
 * dispatch table so far.
 *
 * Arguments:
 *   [bp+6]/[bp+8]   far pointer to the sheet (128 bytes per row)
 *   [bp+0xA]        cell index
 *   [bp+0xC]/[bp+0xE] destination bitmap far pointer; first word = stride,
 *                   pixels 4 bytes in. Segment 0 means the screen: stride
 *                   0x140, ES = window 0 segment cs:[0x2E], offset 0
 *   [bp+0x10] x     [bp+0x12] y
 *   [bp+0x14]       mode: bit 0 = fill (nonzero pixels become 0xFF & colour),
 *                   bit 1 = transparent (0 pixels skipped) / byte copy
 *   [bp+0x16]       colour mask for the fill mode
 *   [bp+0x18]       cell size class k, indexing the word tables at cs:
 *                   0x1B57 index mask (0xF0, 0xF8)   0x1B5B shift (6, 8)
 *                   0x1B5F column mask (0x0F, 0x07)  0x1B63 rows (8, 16)
 *                   0x1B67 width in words (4, 8)
 * The source cell is ((index & mask) << shift) + ((index & column mask) <<
 * 3, or << 4 when k != 0) + 4. Each row advances the source by 0x80 and
 * the destination by the stride.
 *
 * The opening lds si, [bp+0xC] is overwritten by lds si, [bp+6] before DS
 * or SI is used, and mov ds/es, 0x3020 before either is used, so the
 * cleaned body does not repeat them. The two instructions the lift decodes
 * past the final retf (the padding before fn_0AF6F) are unreachable and
 * are not kept.
 *
 * The name draw_sheet_cell is inferred from behavior (no symbols or debug info).
 * fn_0AE54 is a one-line shim. The same 281 bytes also sit at linear 0x0AD3B
 * (091D:1B6B), the glyph routine draw_text uses for bitmap modes -1 and -2.
 *
 * src/recomp/fn_0AE54_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0AE54(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0AE54");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xC] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     { uint16_t _r = cpu->ax & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B57)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word cs:[bx+0x1B57] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5B))); /* mov cx, word cs:[bx+0x1B5B] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     { uint16_t _r = cpu->di & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5F)); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, word cs:[bx+0x1B5F] */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
//     flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
//     if (cc_e(cpu)) goto L_fn_0AE54_000039;   /* je 0x0039 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
// L_fn_0AE54_000039:;
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xC] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
//     flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
//     if (cc_ne(cpu)) goto L_fn_0AE54_000068;  /* jne 0x0068 */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(0x140)); /* mov word cs:[0x1C], 0x140 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(0x0);               /* mov di, 0x0 */
// L_fn_0AE54_000068:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0AE54_000079;  /* jne 0x0079 */
//     goto L_fn_0AE54_000081;                  /* jmp 0x0081 */
//     /* nop */                                /* nop */
// L_fn_0AE54_000079:;
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_0AE54_000081:;
//     cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
//     cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)))); /* add cx, word ss:[bp+0x10] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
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
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->cx)); /* add di, cx */
//     cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov dx, word cs:[bx+0x1B63] */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x1); /* test word ss:[bp+0x14], 0x1 */
//     if (cc_ne(cpu)) goto L_fn_0AE54_0000E0;  /* jne 0x00E0 */
// L_fn_0AE54_0000AE:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
//     if (cc_e(cpu)) goto L_fn_0AE54_0000CC;   /* je 0x00CC */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
// L_fn_0AE54_0000BE:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
//     if (cc_e(cpu)) goto L_fn_0AE54_0000C6;   /* je 0x00C6 */
//     mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
// L_fn_0AE54_0000C6:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0AE54_0000BE; /* loop 0x00BE */
//     goto L_fn_0AE54_0000CE;                  /* jmp 0x00CE */
//     /* nop */                                /* nop */
// L_fn_0AE54_0000CC:;
//     while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
//         mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
//     }
// L_fn_0AE54_0000CE:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
//     { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0AE54_0000AE;  /* jne 0x00AE */
//     goto L_fn_0AE54_000113;                  /* jmp 0x0113 */
//     /* nop */                                /* nop */
// L_fn_0AE54_0000E0:;
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
// L_fn_0AE54_0000E9:;
//     cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
//     flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
//     if (cc_e(cpu)) goto L_fn_0AE54_0000FA;   /* je 0x00FA */
//     cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
// L_fn_0AE54_0000F1:;
//     { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+0x16] */
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0AE54_0000E9; /* loop 0x00E9 */
//     goto L_fn_0AE54_000104;                  /* jmp 0x0104 */
//     /* nop */                                /* nop */
// L_fn_0AE54_0000FA:;
//     flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_0AE54_0000F1;   /* je 0x00F1 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0AE54_0000E9; /* loop 0x00E9 */
// L_fn_0AE54_000104:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
//     { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_0AE54_0000E0;  /* jne 0x00E0 */
// L_fn_0AE54_000113:;
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->al))); /* add byte ds:[bx+si], al */
//     fn_0AF6F(cpu); return;                   /* fallthrough 0x00AF6F */
// }

/* pop ds, di, si, es, bp; retf. */
static void leave_far(CPU *cpu)
{
    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* Next row: source + 0x80, destination + stride, dl rows left. */
static void next_row(CPU *cpu)
{
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->si = flags_add16(cpu, cpu->si, 0x80);
    cpu->di = flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C));
    cpu->dl = dec8(cpu, cpu->dl);
    RECOMP_TICK(cpu);
}

void draw_sheet_cell(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("draw_sheet_cell");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    /* Source offset of the cell inside the sheet. */
    cpu->ax = bp16(cpu, 0xA);                  /* cell index */
    cpu->di = cpu->ax;
    cpu->bx = bp16(cpu, 0x18);                 /* size class */
    cpu->bx = shl16(cpu, cpu->bx, 1);
    cpu->ax = and16(cpu, cpu->ax, mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B57)));
    cpu->cx = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5B));
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);    /* cell row * rows * 128 */
    cpu->di = and16(cpu, cpu->di, mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5F)));
    for (int k = 0; k < 3; k++)
        cpu->di = shl16(cpu, cpu->di, 1);
    flags_cmp16(cpu, cpu->bx, 0x0);
    if (!cc_e(cpu))
        cpu->di = shl16(cpu, cpu->di, 1);      /* 16-wide cells */
    cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
    cpu->di = flags_add16(cpu, cpu->di, 0x4);
    cpu->si = bp16(cpu, 0x6);
    cpu->ds = bp16(cpu, 0x8);
    cpu->si = flags_add16(cpu, cpu->si, cpu->di);

    /* Destination bitmap; segment 0 means the screen window. */
    cpu->di = bp16(cpu, 0xC);
    cpu->es = bp16(cpu, 0xE);
    cpu->cx = mem_read16(cpu, cpu->es, cpu->di);
    mem_write16(cpu, SEG_091D, 0x1C, cpu->cx);
    cpu->di = flags_add16(cpu, cpu->di, 0x4);
    cpu->ax = cpu->es;
    flags_cmp16(cpu, cpu->ax, 0x0);
    if (cc_e(cpu)) {
        mem_write16(cpu, SEG_091D, 0x1C, 0x140);
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2E);
        cpu->es = cpu->ax;
        cpu->di = 0x0;
    }
    cpu->ax = bp16(cpu, 0x12);                 /* y * stride */
    cpu->cx = mem_read16(cpu, SEG_091D, 0x1C);
    mul16(cpu, cpu->cx);
    flags_logic16(cpu, cpu->dx);
    if (cpu->dx != 0) {
        cpu->dx = flags_add16(cpu, cpu->es, 0x1000);
        cpu->es = cpu->dx;
    }
    cpu->cx = cpu->di;
    cpu->cx = flags_add16(cpu, cpu->cx, bp16(cpu, 0x10));   /* + x */
    cpu->di = cpu->ax;
    push16(cpu, cpu->bx);
    cpu->ax = and16(cpu, cpu->di, 0xFFF0);     /* normalize ES:DI */
    for (int k = 0; k < 4; k++)
        cpu->ax = shr16(cpu, cpu->ax, 1);
    cpu->bx = cpu->es;
    cpu->ax = flags_add16(cpu, cpu->ax, cpu->bx);
    cpu->es = cpu->ax;
    cpu->di = and16(cpu, cpu->di, 0xF);
    cpu->bx = pop16(cpu);
    cpu->di = flags_add16(cpu, cpu->di, cpu->cx);
    cpu->dx = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63));   /* DL = rows */

    flags_logic16(cpu, bp16(cpu, 0x14) & 0x1);
    if (cc_e(cpu)) {
        /* Copy mode. */
        do {
            cpu->cx = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67));
            push16(cpu, cpu->si);
            push16(cpu, cpu->di);
            flags_logic16(cpu, bp16(cpu, 0x14) & 0x2);
            if (!cc_e(cpu)) {
                /* Transparent: bytes, 0 skipped. */
                cpu->cx = shl16(cpu, cpu->cx, 1);
                do {
                    cpu->al = mem_read8(cpu, cpu->ds, cpu->si);   /* lodsb */
                    cpu->si += df(cpu) ? -1 : 1;
                    flags_cmp8(cpu, cpu->al, 0x0);
                    if (!cc_e(cpu))
                        mem_write8(cpu, cpu->es, cpu->di, cpu->al);
                    cpu->di = inc16(cpu, cpu->di);
                    RECOMP_TICK(cpu);
                } while (--cpu->cx != 0);                         /* loop */
            } else {
                while (cpu->cx != 0) {                            /* rep movsw */
                    cpu->cx--;
                    movsw(cpu);
                }
            }
            next_row(cpu);
        } while (cc_ne(cpu));
    } else {
        /* Fill mode: nonzero pixels become 0xFF & colour. */
        do {
            cpu->cx = mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67));
            cpu->cx = shl16(cpu, cpu->cx, 1);
            push16(cpu, cpu->si);
            push16(cpu, cpu->di);
            do {
                cpu->al = mem_read8(cpu, cpu->ds, cpu->si);       /* lodsb */
                cpu->si += df(cpu) ? -1 : 1;
                flags_cmp8(cpu, cpu->al, 0x0);
                if (!cc_e(cpu)) {
                    cpu->ax = 0xFF;
                } else {
                    flags_logic16(cpu, bp16(cpu, 0x14) & 0x2);
                    RECOMP_TICK(cpu);
                    if (!cc_e(cpu)) {
                        cpu->di = inc16(cpu, cpu->di);            /* transparent 0 */
                        RECOMP_TICK(cpu);
                        continue;
                    }
                    /* opaque 0: AL stays 0, AH as it was */
                }
                cpu->ax = and16(cpu, cpu->ax, bp16(cpu, 0x16));
                mem_write8(cpu, cpu->es, cpu->di, cpu->al);       /* stosb */
                cpu->di += df(cpu) ? -1 : 1;
                RECOMP_TICK(cpu);
            } while (--cpu->cx != 0);                             /* loop */
            next_row(cpu);
        } while (cc_ne(cpu));
    }
    leave_far(cpu);
}

void fn_0AE54(CPU *cpu) { draw_sheet_cell(cpu); }

/* 0x0AD3B (091D:1B6B): the bitmap glyph routine. The 281 image bytes match
 * draw_sheet_cell exactly. Mode -1 and mode -2 text, including the mall
 * blimp ticker, call this entry. */
void fn_0AD3B(CPU *cpu) { draw_sheet_cell(cpu); }
