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
        cpu->bx = 0x13F;
        column(cpu, span, 0x13F);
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
