#include "recomp_all.h"
#include "screen.h"




/* draw_brush_mode_x (fn_09C8E), linear 0x09C8E, is in draw_brush_mode_x.c. */

/* draw_mode_x_run, linear 0x09DC7, is cleaned in draw_mode_x_run.c. */

/* fn_0A207, the clipped bitmap blit into segment 0xA000, is in blit_bitmap_clipped.c. */

/* clear_linear_window_rows (fn_0A561), linear 0x0A561, is cleaned in clear_linear_window_rows.c. */


/* copy_linear_window_rect (fn_0AA8F), linear 0x0AA8F, is cleaned in copy_linear_window_rect.c. */

/* copy_window_rect_nowrap (fn_0AB68), linear 0x0AB68, is cleaned in copy_window_rect_nowrap.c. */

/* init_linear_window (fn_0ABE8), linear 0x0ABE8, is cleaned in init_linear_window.c. */

/* copy_linear_block (fn_0AC38), linear 0x0AC38, is cleaned in copy_linear_block.c. */

/* copy_far_bytes (fn_0ACC7), linear 0x0ACC7, is cleaned in copy_far_bytes.c. */

void fn_0ACEC(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_0ACEC");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xA) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xA] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
    cpu->ax = (uint16_t)(cpu->cx);           /* mov ax, cx */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, 0x1 */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, cpu->ax)); /* add cx, ax */
    cpu->dx = (uint16_t)(0x3DA);             /* mov dx, 0x3DA */
L_fn_0ACEC_00001D:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_00001D;  /* jne 0x001D */
L_fn_0ACEC_000022:;
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    flags_logic8(cpu, cpu->al & 0x8);        /* test al, 0x8 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0ACEC_000022;   /* je 0x0022 */
    cpu->dx = (uint16_t)(0x3C8);             /* mov dx, 0x3C8 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    cpu->flags &= ~FLAG_IF;                  /* cli */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
L_fn_0ACEC_000030:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000030; /* loop 0x0030 */
    cpu->flags |= FLAG_IF;                   /* sti */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, cpu->bh)); /* add al, bh */
    mem_write8(cpu, cpu->ds, 0x800, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, 0x800), cpu->al))); /* add byte ds:[0x800], al */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->cl))); /* add byte ds:[bx], cl */
    mem_write8(cpu, cpu->ds, cpu->bx, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->bx), cpu->al))); /* add byte ds:[bx], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cl))); /* add byte ds:[bx+si], cl */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dl))); /* add byte ds:[bx+si], dl */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->al))); /* add byte ds:[si], al */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cl))); /* add byte ds:[bx+si], cl */
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75), (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, (uint16_t)(cpu->di - 0x75)), cpu->dl))); /* add byte ds:[di+-0x75], dl */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0xC] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov ax, word ss:[bp+0xA] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x18))); /* mov bx, word ss:[bp+0x18] */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    { uint16_t _r = cpu->ax & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B57)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word cs:[bx+0x1B57] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5B))); /* mov cx, word cs:[bx+0x1B5B] */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    { uint16_t _r = cpu->di & mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B5F)); flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, word cs:[bx+0x1B5F] */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
    flags_cmp16(cpu, cpu->bx, 0x0);          /* cmp bx, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000088;   /* je 0x0088 */
    { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, 0x1 */
L_fn_0ACEC_000088:;
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->si = _o; cpu->ds = _s; } /* lds si, word ss:[bp+0x6] */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, cpu->di)); /* add si, di */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0xC) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->cx)); /* mov word cs:[0x1C], cx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
    cpu->ax = (uint16_t)(cpu->es);           /* mov ax, es */
    flags_cmp16(cpu, cpu->ax, 0x0);          /* cmp ax, 0x0 */
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000B7;  /* jne 0x00B7 */
    mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(0x140)); /* mov word cs:[0x1C], 0x140 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0x0);               /* mov di, 0x0 */
L_fn_0ACEC_0000B7:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x12))); /* mov ax, word ss:[bp+0x12] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
    { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
    { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000C8;  /* jne 0x00C8 */
    goto L_fn_0ACEC_0000D0;                  /* jmp 0x00D0 */
    /* nop */                                /* nop */
L_fn_0ACEC_0000C8:;
    cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
    cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
L_fn_0ACEC_0000D0:;
    cpu->cx = (uint16_t)(cpu->di);           /* mov cx, di */
    cpu->cx = (uint16_t)(flags_add16(cpu, cpu->cx, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10)))); /* add cx, word ss:[bp+0x10] */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax & 0xFFF0; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0xFFF0 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->bx)); /* add ax, bx */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    { uint16_t _r = cpu->di & 0xF; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0xF */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->cx)); /* add di, cx */
    cpu->dx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B63))); /* mov dx, word cs:[bx+0x1B63] */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x1); /* test word ss:[bp+0x14], 0x1 */
    if (cc_ne(cpu)) goto L_fn_0ACEC_00012F;  /* jne 0x012F */
L_fn_0ACEC_0000FD:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
    if (cc_e(cpu)) goto L_fn_0ACEC_00011B;   /* je 0x011B */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
L_fn_0ACEC_00010D:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000115;   /* je 0x0115 */
    mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
L_fn_0ACEC_000115:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_00010D; /* loop 0x010D */
    goto L_fn_0ACEC_00011D;                  /* jmp 0x011D */
    /* nop */                                /* nop */
L_fn_0ACEC_00011B:;
    while (cpu->cx != 0) { cpu->cx--;        /* rep movsw */
        mem_write16(cpu, cpu->es, cpu->di, mem_read16(cpu, cpu->ds, cpu->si)); cpu->si += df(cpu) ? -2 : 2; cpu->di += df(cpu) ? -2 : 2; /* movsw */
    }
L_fn_0ACEC_00011D:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_0000FD;  /* jne 0x00FD */
    goto L_fn_0ACEC_000162;                  /* jmp 0x0162 */
    /* nop */                                /* nop */
L_fn_0ACEC_00012F:;
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x1B67))); /* mov cx, word cs:[bx+0x1B67] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shl cx, 0x1 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
L_fn_0ACEC_000138:;
    cpu->al = mem_read8(cpu, cpu->ds, cpu->si); cpu->si += df(cpu) ? -1 : 1; /* lodsb */
    flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
    if (cc_e(cpu)) goto L_fn_0ACEC_000149;   /* je 0x0149 */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
L_fn_0ACEC_000140:;
    { uint16_t _r = cpu->ax & mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x16)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, word ss:[bp+0x16] */
    mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000138; /* loop 0x0138 */
    goto L_fn_0ACEC_000153;                  /* jmp 0x0153 */
    /* nop */                                /* nop */
L_fn_0ACEC_000149:;
    flags_logic16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x14)) & 0x2); /* test word ss:[bp+0x14], 0x2 */
    RECOMP_TICK(cpu);
    if (cc_e(cpu)) goto L_fn_0ACEC_000140;   /* je 0x0140 */
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_0ACEC_000138; /* loop 0x0138 */
L_fn_0ACEC_000153:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 0x80)); /* add si, 0x80 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0x1C))); /* add di, word cs:[0x1C] */
    { int _cf = cf(cpu); cpu->dl = (uint8_t)(flags_sub8(cpu, cpu->dl, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dl */
    RECOMP_TICK(cpu);
    if (cc_ne(cpu)) goto L_fn_0ACEC_00012F;  /* jne 0x012F */
L_fn_0ACEC_000162:;
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}




/* init_view_entry (fn_0B2D4), linear 0x0B2D4, is cleaned in init_view_entry.c. */

/* noop_far_return (fn_0B332), linear 0x0B332, is cleaned in noop_far_return.c. */

/* start_month_widget_animation (fn_0B342), linear 0x0B342, is cleaned in start_month_widget_animation.c. */

/* set_month_widget, linear 0x0B354, is cleaned in set_month_widget.c. */

/* draw_month_widget, linear 0x0B37E, is cleaned in draw_month_widget.c. */

/* animate_view_flyby (fn_0B40A), linear 0x0B40A, is cleaned in animate_view_flyby.c. */

/* ctrl_key_down, linear 0x0B4CC, is cleaned in ctrl_key_down.c. */

/* handle_ctrl_hotkeys, linear 0x0B4E7, is cleaned in handle_ctrl_hotkeys.c. */

/* play_demo_record, linear 0x0B5A0, is cleaned in play_demo_record.c. */

/* play_view_music, linear 0x0B666, is cleaned in play_view_music.c. */

/* redraw_view_page (fn_0B6CD), linear 0x0B6CD, is cleaned in redraw_view_page.c. */

/* run_view_event_loop (fn_0B73A), linear 0x0B73A, is in run_view_event_loop.c. */

/* add_hotspot, linear 0x0B977, is cleaned in add_hotspot.c. */

/* remove_hotspot_by_id (fn_0B9EE), linear 0x0B9EE, is cleaned in remove_hotspot_by_id.c. */

/* update_hotspot, linear 0x0BA53, is cleaned in update_hotspot.c. */

/* find_object_by_id, linear 0x0BACC, is cleaned in find_object_by_id.c. */

/* reset_object_tables, linear 0x0BB0B, is cleaned in reset_object_tables.c. */

/* find_hotspot_at, linear 0x0BB29, is cleaned in find_hotspot_at.c. */

/* find_park_item_index, linear 0x0BBB0, is cleaned in find_park_item_index.c. */

/* add_bottom_bar_icon (fn_0BBF0), linear 0x0BBF0, is cleaned in add_bottom_bar_icon.c. */



/* get_icon_state (fn_0BEB6), linear 0x0BEB6, is cleaned in get_icon_state.c. */

/* enable_dragged_icons (fn_0BEEA), linear 0x0BEEA, is cleaned in enable_dragged_icons.c. */

/* set_icon_state, linear 0x0BF31, is cleaned in set_icon_state.c. */

/* scroll_bottom_icon_bar, linear 0x0C029, is cleaned in scroll_bottom_icon_bar.c. */

/* save_screen_tables (fn_0C0D9), linear 0x0C0D9, is cleaned in save_screen_tables.c. */

/* restore_screen_tables (fn_0C15D), linear 0x0C15D, is cleaned in restore_screen_tables.c. */

/* invalidate_window_scrolls, linear 0x0C1E1, is cleaned in invalidate_window_scrolls.c. */
