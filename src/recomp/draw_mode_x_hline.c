/*
 * draw_mode_x_hline.c - cleaned body of fn_09570 (linear 0x09570).
 *
 * Far, entry 091D:03A0 (driver slot ds:[0xA258]). Arguments:
 *   ss:[bp+0x6]  window index (selects the window segment cs:[0x2E + 2*index])
 *   ss:[bp+0x8]  x0
 *   ss:[bp+0xA]  x1
 *   ss:[bp+0xC]  y
 *   ss:[bp+0xE]  color (low byte)
 * ES, SI, DI and DS are saved.
 *
 * Mode X horizontal line from x0 to x1 (inclusive, either order) on row y:
 *   - map mask 0x0F (all planes); graphics mode register read and its
 *     write-mode bits 0..1 cleared;
 *   - row offset cs:[0xA] = low word of y * plane stride cs:[0x2C]; ES = the
 *     window segment, +0x1000 when the high word of that product is 1;
 *   - the two endpoints are ordered (unsigned); when they are swapped the
 *     lower one is stored back to ss:[bp+0x8];
 *   - leading pixels up to the next 4-pixel boundary are written one plane
 *     at a time (one plane per pixel), then the full groups of 4 pixels with
 *     all planes (rep stosb of span/4 bytes), then the trailing pixels.
 *
 * The name draw_mode_x_hline is inferred from behavior. fn_09570 is a
 * one-line shim.
 *
 * src/recomp/fn_09570_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define CS_ROW_OFFSET   0x0A     /* cs:[0xA]: low word of y * stride */
#define CS_PLANE_STRIDE 0x2C     /* cs:[0x2C]: plane stride */
#define CS_WINDOW_SEGS  0x2E     /* cs:[0x2E + 2*window]: window segment */
#define ARG_WINDOW      0x6
#define ARG_X0          0x8
#define ARG_X1          0xA
#define ARG_Y           0xC
#define ARG_COLOR       0xE
#define SEQ_INDEX       0x3C4    /* sequencer: index 2 = map mask */
#define GC_INDEX        0x3CE    /* graphics controller: index 5 = mode */

// Old lifted code (src/recomp/gen/recomp_005.c), kept for review:
//
// void fn_09570(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_09570");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->dx = (uint16_t)(0x3CE);             /* mov dx, 0x3CE */
//     cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc dx */
//     cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
//     { uint8_t _r = cpu->al & 0xFC; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* and al, 0xFC */
//     port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2C)); /* mov cx, word cs:[0x2C] */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     mem_write16(cpu, SEG_091D, 0xA, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + 0x2E))); /* mov ax, word cs:[bx+0x2E] */
//     flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
//     if (cc_ne(cpu)) goto L_fn_09570_000040;  /* jne 0x0040 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
// L_fn_09570_000040:;
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
//     if (cc_b(cpu)) goto L_fn_09570_000055;   /* jb 0x0055 */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8), (uint16_t)(cpu->di)); /* mov word ss:[bp+0x8], di */
// L_fn_09570_000055:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
//     { uint16_t _v = cpu->di; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shr di, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, 0xA))); /* add di, word cs:[0xA] */
//     cpu->dx = (uint16_t)(0x3C4);             /* mov dx, 0x3C4 */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov cx, word ss:[bp+0x8] */
//     { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_09570_000088;   /* je 0x0088 */
//     cpu->ch = (uint8_t)(0x4);                /* mov ch, 0x4 */
//     cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
//     cpu->cl = (uint8_t)(cpu->ch);            /* mov cl, ch */
//     cpu->ch = (uint8_t)(0x0);                /* mov ch, 0x0 */
// L_fn_09570_000074:;
//     cpu->ax = (uint16_t)(0x1000);            /* mov ax, 0x1000 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, cl */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec bx */
//     if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0 && !zf(cpu)) goto L_fn_09570_000074; /* loopnz 0x0074 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_09570_000088:;
//     cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
//     cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     while (cpu->cx != 0) { cpu->cx--;        /* rep stosb */
//         mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     }
//     cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
//     { uint16_t _r = cpu->cx & 0x3; flags_logic16(cpu, _r); cpu->cx = (uint16_t)(_r); } /* and cx, 0x3 */
//     if (cc_e(cpu)) goto L_fn_09570_0000AC;   /* je 0x00AC */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
//     mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
// L_fn_09570_0000AC:;
//     cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
//     port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void draw_mode_x_hline(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("fn_09570");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
    cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */

    /* Sequencer: map mask = 0x0F (write all planes). */
    cpu->dx = (uint16_t)(SEQ_INDEX);         /* mov dx, 0x3C4 */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    /* Graphics controller mode register: clear the write-mode bits. */
    cpu->dx = (uint16_t)(GC_INDEX);          /* mov dx, 0x3CE */
    cpu->al = (uint8_t)(0x5);                /* mov al, 0x5 */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */
    cpu->dx = inc16(cpu, cpu->dx);           /* inc dx */
    cpu->al = (uint8_t)(port_in8(cpu, cpu->dx)); /* in al, dx */
    cpu->al = and8(cpu, cpu->al, 0xFC);      /* and al, 0xFC */
    port_out8(cpu, cpu->dx, cpu->al);        /* out dx, al */

    /* Row offset = low word of y * plane stride; DX keeps the high word. */
    cpu->ax = (uint16_t)(bp16(cpu, ARG_Y));  /* mov ax, word ss:[bp+0xC] */
    cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, CS_PLANE_STRIDE)); /* mov cx, word cs:[0x2C] */
    mul16(cpu, cpu->cx);                     /* mul cx */
    mem_write16(cpu, SEG_091D, CS_ROW_OFFSET, (uint16_t)(cpu->ax)); /* mov word cs:[0xA], ax */

    /* ES = window segment; +0x1000 when the product overflowed into 1. */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_WINDOW)); /* mov bx, word ss:[bp+0x6] */
    cpu->bx = shl16(cpu, cpu->bx, 0x1);      /* shl bx, 0x1 */
    cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, (uint16_t)(cpu->bx + CS_WINDOW_SEGS))); /* mov ax, word cs:[bx+0x2E] */
    flags_cmp16(cpu, cpu->dx, 0x1);          /* cmp dx, 0x1 */
    if (cc_e(cpu))
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x1000)); /* add ax, 0x1000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */

    /* Order the endpoints (unsigned): DI = lower, BX = higher. When x0 is
     * above x1 the lower one is stored back to ss:[bp+0x8]. */
    cpu->di = (uint16_t)(bp16(cpu, ARG_X0)); /* mov di, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(bp16(cpu, ARG_X1)); /* mov bx, word ss:[bp+0xA] */
    flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
    if (!cc_b(cpu)) {
        cpu->di = (uint16_t)(bp16(cpu, ARG_X1)); /* mov di, word ss:[bp+0xA] */
        cpu->bx = (uint16_t)(bp16(cpu, ARG_X0)); /* mov bx, word ss:[bp+0x8] */
        set_bp16(cpu, ARG_X0, (uint16_t)(cpu->di)); /* mov word ss:[bp+0x8], di */
    }
    /* BX = inclusive span; DI = byte offset of the lower x plus the row. */
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
    cpu->bx = inc16(cpu, cpu->bx);           /* inc bx */
    cpu->di = shr16(cpu, cpu->di, 0x1);      /* shr di, 0x1 */
    cpu->di = shr16(cpu, cpu->di, 0x1);      /* shr di, 0x1 */
    cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, mem_read16(cpu, SEG_091D, CS_ROW_OFFSET))); /* add di, word cs:[0xA] */
    cpu->dx = (uint16_t)(SEQ_INDEX);         /* mov dx, 0x3C4 */

    /* done: the span ran out inside the leading pixels. */
    int done = 0;
    cpu->cx = (uint16_t)(bp16(cpu, ARG_X0)); /* mov cx, word ss:[bp+0x8] */
    cpu->cx = and16(cpu, cpu->cx, 0x3);      /* and cx, 0x3 */
    if (cc_ne(cpu)) {
        /* Leading pixels: one plane per pixel until the next 4-pixel boundary. */
        cpu->ch = (uint8_t)(0x4);            /* mov ch, 0x4 */
        cpu->ch = (uint8_t)(flags_sub8(cpu, cpu->ch, cpu->cl)); /* sub ch, cl */
        cpu->cl = (uint8_t)(cpu->ch);        /* mov cl, ch */
        cpu->ch = (uint8_t)(0x0);            /* mov ch, 0x0 */
        for (;;) {
            cpu->ax = (uint16_t)(0x1000);    /* mov ax, 0x1000 */
            cpu->ax = shr16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shr ax, cl */
            cpu->al = (uint8_t)(0x2);        /* mov al, 0x2 */
            port_out16(cpu, cpu->dx, cpu->ax); /* out dx, ax */
            cpu->al = (uint8_t)(bp8(cpu, ARG_COLOR)); /* mov al, byte ss:[bp+0xE] */
            mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
            cpu->bx = dec16(cpu, cpu->bx);   /* dec bx */
            if (cc_e(cpu)) {                 /* je end */
                done = 1;
                break;
            }
            RECOMP_TICK(cpu);
            cpu->cx--;                       /* loopnz */
            if (!(cpu->cx != 0 && !zf(cpu)))
                break;
        }
        if (!done)
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
    }

    if (!done) {
        /* Full groups of 4 pixels: all planes, span/4 bytes. */
        cpu->cx = (uint16_t)(cpu->bx);       /* mov cx, bx */
        cpu->cx = shr16(cpu, cpu->cx, 0x1);  /* shr cx, 0x1 */
        cpu->cx = shr16(cpu, cpu->cx, 0x1);  /* shr cx, 0x1 */
        cpu->ax = (uint16_t)(0xF02);         /* mov ax, 0xF02 */
        port_out16(cpu, cpu->dx, cpu->ax);   /* out dx, ax */
        cpu->al = (uint8_t)(bp8(cpu, ARG_COLOR)); /* mov al, byte ss:[bp+0xE] */
        while (cpu->cx != 0) { cpu->cx--;    /* rep stosb */
            mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
        }
        /* Trailing pixels: the first (span & 3) planes of the next byte. */
        cpu->cx = (uint16_t)(cpu->bx);       /* mov cx, bx */
        cpu->cx = and16(cpu, cpu->cx, 0x3);  /* and cx, 0x3 */
        if (cc_ne(cpu)) {
            cpu->ax = (uint16_t)(0xF0);      /* mov ax, 0xF0 */
            cpu->ax = shl16(cpu, cpu->ax, (uint8_t)(cpu->cl)); /* shl ax, cl */
            cpu->al = (uint8_t)(0x2);        /* mov al, 0x2 */
            port_out16(cpu, cpu->dx, cpu->ax); /* out dx, ax */
            cpu->al = (uint8_t)(bp8(cpu, ARG_COLOR)); /* mov al, byte ss:[bp+0xE] */
            mem_write8(cpu, cpu->es, cpu->di, (uint8_t)(cpu->al)); /* mov byte es:[di], al */
        }
    }

    /* Restore the all-planes map mask and the saved registers. */
    cpu->ax = (uint16_t)(0xF02);             /* mov ax, 0xF02 */
    port_out16(cpu, cpu->dx, cpu->ax);       /* out dx, ax */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_09570(CPU *cpu) { draw_mode_x_hline(cpu); }
