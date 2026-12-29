/*
 * plot_pixel (inferred) - linear 0x10903 (0F0B:1853).
 *
 * Far call. Arguments: page byte ss:[bp+0x6], x ss:[bp+0x8] (SI),
 * y ss:[bp+0xA], colour byte ss:[bp+0xC]. BP and SI saved. Stack check.
 * draw_line (fn_10942) calls it (near call with CS pushed) to plot each
 * point of a line: "plot (x1, y1) with fn_10903(page, x, y, colour)".
 *
 * Calls fill_rect_rows fn_0F905(page, x, x, y, colour): a horizontal span
 * from x to x, drawn for ds:[0x4293] rows starting at y. The byte
 * arguments are pushed with `mov al`, so AH is kept.
 */
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_008.c (verbatim): */
// void fn_10903(CPU *cpu)
// {
//     cpu->cs = SEG_0F0B;
//     RECOMP_ENTER("fn_10903");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov si, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10903_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10903_000012:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov al, byte ss:[bp+0xC] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0F0B);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0F905(cpu);                           /* call 0xF002 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x10903. */
void plot_pixel(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_10903");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->si);
    cpu->si = bp16(cpu, 0x8);
    stack_check(cpu, SEG_0F0B);

    cpu->al = bp8(cpu, 0xC);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, 0xA));
    push16(cpu, cpu->si);
    push16(cpu, cpu->si);
    cpu->al = bp8(cpu, 0x6);
    push16(cpu, cpu->ax);
    push16(cpu, SEG_0F0B);                   /* push cs */
    near_call(cpu, fn_0F905);
    pop_args(cpu, 0xA);

    cpu->si = pop16(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x10903: address shim for existing call sites. */
void fn_10903(CPU *cpu) { plot_pixel(cpu); }
