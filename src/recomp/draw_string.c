/*
 * draw_string.c - cleaned body of fn_1101A (linear 0x1101A).
 *
 * Far, entry 10AE:053A. Arguments: [bp+6]:[bp+8] far string, [bp+0xA] x,
 * [bp+0xC] y, [bp+0xE] mode, [bp+0x10] style byte. No locals.
 *
 * Draws a whole string: calls draw_text (fn_11049) with the same string,
 * x, y, mode and style byte, and maximum count 0xFFFF (no limit). The
 * style byte is loaded with `mov al`, so AH stays 0xFF from the 0xFFFF
 * pushed just before. Used by the dialog text controls and captions.
 *
 * The name draw_string is inferred from behavior. fn_1101A is a one-line
 * shim.
 *
 * src/recomp/fn_1101A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_STR_OFF  0x6    /* far pointer to the string */
#define ARG_STR_SEG  0x8
#define ARG_X        0xA
#define ARG_Y        0xC
#define ARG_MODE     0xE
#define ARG_STYLE    0x10   /* style byte */


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_1101A(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_1101A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1101A_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1101A_00000E:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov al, byte ss:[bp+0x10] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* push word ss:[bp+0xE] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_11049(cpu);                           /* call 0x002F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xE)); /* add sp, 0xE */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_string(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_1101A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_10AE);

    /* draw_text(string, x, y, mode, style, 0xFFFF) */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(bp8(cpu, ARG_STYLE)); /* mov al, byte ss:[bp+0x10] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, ARG_MODE)); /* push word ss:[bp+0xE] */
    push16(cpu, bp16(cpu, ARG_Y)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, ARG_X)); /* push word ss:[bp+0xA] */
    push16(cpu, bp16(cpu, ARG_STR_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_STR_OFF)); /* push word ss:[bp+0x6] */
    /* nop */                                /* nop */
    far_call(cpu, SEG_10AE, fn_11049); /* push cs / call near 0x002F */
    pop_args(cpu, 0xE); /* add sp, 0xE */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_1101A(CPU *cpu) { draw_string(cpu); }
