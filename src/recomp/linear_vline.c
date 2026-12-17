/*
 * linear_vline.c - cleaned body of fn_0A4C0 (linear 0x0A4C0).
 *
 * Far. Six words, last push is bp+6. Draws a vertical run of the color in
 * bp+0x10 (stosb of AL; AH stays in AX). The two Y words are bp+0xC and
 * bp+0xE. The run length is the unsigned distance between them, plus one.
 * A distance of 0xFFFF wraps the length to 0, and `loop` then runs 65536
 * times. X is bp+0xA.
 *
 * bp+8 == 0 is the screen path. The start row is the unsigned minimum Y,
 * the address is that Y times 0x140 plus X (low 16 bits; a carry out of
 * the add stays out of DX), ES is the word at cs:[0x2E], and each row
 * steps by 0x13F after stosb. Those two immediates are the image's.
 *
 * bp+8 != 0 is a bitmap. ES:DI is the far pointer at bp+6. The word there
 * is the row width. The start Y is bp+0xC itself, not the minimum. A
 * nonzero high word of Y * width adds 0x1000 to ES once, then the low 16
 * bits are normalized by 16. It does not add 0x1000 again when the high
 * word is 2 or more. The row step after stosb is width - 1. The length is
 * stored at cs:[0x1C] and read back as CX.
 *
 * The image loads DS and ES with 0x3020 after saving them. Nothing reads
 * DS after that, and both paths overwrite ES before stosb, so those two
 * moves are omitted. The pushes and pops stay: exit DS, ES, SI, DI, and BP
 * are the caller's, and the stack slots hold the saved words.
 *
 * CS stays SEG_091D. retf does not write cpu->cs. DF is whatever the caller
 * left; stosb follows it. The one caller is fn_0F7E9, on its mode-0 path,
 * and it drops the six words with add sp, 0xC.
 *
 * src/recomp/fn_0A4C0_test.c runs a verbatim lifted copy beside this body.
 *
 * The name linear_vline is inferred from behavior (a stosb column; the
 * screen path steps 0x140 and the bitmap path steps the width word).
 * fn_0A4C0 stays as a one-line shim; the dispatch entry for 0x0A4C0 points
 * at linear_vline.
 */
#include "gen/recomp_all.h"
#include "screen.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0A4C0(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0A4C0");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov bx, word ss:[bp+0xE] */
//     flags_cmp16(cpu, cpu->di, cpu->bx);      /* cmp di, bx */
//     if (cc_b(cpu)) goto L_fn_0A4C0_00001A;   /* jb 0x001A */
//     { uint16_t _t = cpu->bx; cpu->bx = (uint16_t)(cpu->di); cpu->di = (uint16_t)(_t); } /* xchg bx, di */
// L_fn_0A4C0_00001A:;
//     cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, cpu->di)); /* sub bx, di */
//     { int _cf = cf(cpu); cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc bx */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_0A4C0_00007C;   /* je 0x007C */
//     mem_write16(cpu, SEG_091D, 0x1C, (uint16_t)(cpu->bx)); /* mov word cs:[0x1C], bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov bx, word ss:[bp+0xA] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov ax, word ss:[bp+0xC] */
//     cpu->cx = (uint16_t)(mem_read16(cpu, cpu->es, cpu->di)); /* mov cx, word es:[di] */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 0x4)); /* add di, 0x4 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     { uint16_t _r = cpu->dx | cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* or dx, dx */
//     if (cc_ne(cpu)) goto L_fn_0A4C0_000040;  /* jne 0x0040 */
//     goto L_fn_0A4C0_000048;                  /* jmp 0x0048 */
//     /* nop */                                /* nop */
// L_fn_0A4C0_000040:;
//     cpu->dx = (uint16_t)(cpu->es);           /* mov dx, es */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x1000)); /* add dx, 0x1000 */
//     cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
// L_fn_0A4C0_000048:;
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->di)); /* add bx, di */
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
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
//     cpu->dx = (uint16_t)(cpu->cx);           /* mov dx, cx */
//     { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
//     cpu->cx = (uint16_t)(mem_read16(cpu, SEG_091D, 0x1C)); /* mov cx, word cs:[0x1C] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
// L_fn_0A4C0_000071:;
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->dx)); /* add di, dx */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0A4C0_000071; /* loop 0x0071 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// L_fn_0A4C0_00007C:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cx = (uint16_t)(0x140);             /* mov cx, 0x140 */
//     { uint32_t _r = (uint32_t)cpu->ax * cpu->cx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)(_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | (cpu->dx ? FLAG_CF|FLAG_OF : 0); } /* mul cx */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)))); /* add ax, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, SEG_091D, 0x2E)); /* mov ax, word cs:[0x2E] */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->cx = (uint16_t)(cpu->bx);           /* mov cx, bx */
//     cpu->bx = (uint16_t)(0x13F);             /* mov bx, 0x13F */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
// L_fn_0A4C0_000096:;
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->bx)); /* add di, bx */
//     RECOMP_TICK(cpu);
//     cpu->cx--; if (cpu->cx != 0) goto L_fn_0A4C0_000096; /* loop 0x0096 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

static uint16_t inc16(CPU *cpu, uint16_t value)
{
    int carry = cf(cpu);
    value = flags_add16(cpu, value, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
    return value;
}

static uint16_t dec16(CPU *cpu, uint16_t value)
{
    int carry = cf(cpu);
    value = flags_sub16(cpu, value, 1);
    if (carry)
        cpu->flags |= FLAG_CF;
    else
        cpu->flags &= ~FLAG_CF;
    return value;
}

/* stosb, then add the row step. `loop` runs 65536 times when rows is 0.
 * Exit flags are the last add. */
static void column(CPU *cpu, uint16_t rows, uint16_t step)
{
    cpu->cx = rows;
    do {
        mem_write8(cpu, cpu->es, cpu->di, cpu->al);
        cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
        cpu->di = flags_add16(cpu, cpu->di, step);
        RECOMP_TICK(cpu);
        cpu->cx--;
    } while (cpu->cx != 0);
}

static void retf_no_cs(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void linear_vline(CPU *cpu)
{
    uint16_t y_lo, y_hi, span;
    uint16_t x, color, dest_seg;

    cpu->cs = SEG_091D;
    RECOMP_ENTER("linear_vline");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    y_lo = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
    y_hi = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE));
    flags_cmp16(cpu, y_lo, y_hi);            /* jb: unsigned below */
    if (!cc_b(cpu)) {
        uint16_t tmp = y_lo;
        y_lo = y_hi;
        y_hi = tmp;
    }
    span = inc16(cpu, flags_sub16(cpu, y_hi, y_lo));

    x = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA));
    color = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10));
    dest_seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8));
    flags_cmp16(cpu, dest_seg, 0);
    if (cc_e(cpu)) {
        /* Screen. Start at the lower Y. Stride 0x140, step 0x13F. */
        uint32_t prod = (uint32_t)y_lo * 0x140u;
        cpu->dx = (uint16_t)(prod >> 16);
        cpu->ax = flags_add16(cpu, (uint16_t)prod, x);
        cpu->di = cpu->ax;
        cpu->ax = mem_read16(cpu, SEG_091D, 0x2E);
        cpu->es = cpu->ax;
        cpu->ax = color;
        cpu->bx = (SCREEN_W - 1);
        column(cpu, span, SCREEN_W - 1);
    } else {
        /* Bitmap. Anchor Y is bp+0xC, even when that is the higher one. */
        uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6));
        uint16_t y_arg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC));
        uint16_t width, prod_low, paras;
        uint32_t prod;

        mem_write16(cpu, SEG_091D, 0x1C, span);
        cpu->es = dest_seg;
        cpu->di = off;
        width = mem_read16(cpu, cpu->es, cpu->di);
        cpu->di = flags_add16(cpu, cpu->di, 4);
        prod = (uint32_t)y_arg * width;
        prod_low = (uint16_t)prod;
        if ((prod >> 16) != 0) {
            cpu->es = flags_add16(cpu, cpu->es, 0x1000);
        }
        cpu->bx = flags_add16(cpu, x, cpu->di);
        /* push bx / pop bx: the word stays in the stack slot. BX is the
         * temporary for ES in the image, then the pop brings this sum back. */
        push16(cpu, cpu->bx);
        paras = (uint16_t)((prod_low & 0xFFF0u) >> 4);
        cpu->es = flags_add16(cpu, paras, cpu->es);
        cpu->di = (uint16_t)(prod_low & 0xF);
        cpu->bx = pop16(cpu);
        cpu->di = flags_add16(cpu, cpu->di, cpu->bx);
        cpu->dx = dec16(cpu, width);
        cpu->ax = color;
        column(cpu, span, cpu->dx);
    }

    cpu->ds = pop16(cpu);
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->es = pop16(cpu);
    cpu->bp = pop16(cpu);
    retf_no_cs(cpu);
}

/* 0x0A4C0: the address symbol, a one-line shim for the existing call sites. */
void fn_0A4C0(CPU *cpu) { linear_vline(cpu); }
