/*
 * string_pixel_width.c - cleaned body of fn_10FD9 (linear 0x10FD9).
 *
 * Far, entry 10AE:04F9. Argument: far pointer to a string at
 * ss:[bp+6]:[bp+8]. No locals.
 *
 * Returns in AX the pixel width of the whole string: calls the near
 * fn_10F77(string, 0xFFFF), which sums the glyph widths (+1 spacing) of
 * the string's characters, clamped to the length when the length is not
 * 0xFFFF. Used to centre and size dialog rows and captions.
 *
 * The name string_pixel_width is inferred from behavior. fn_10FD9 is a one-line
 * shim.
 *
 * src/recomp/fn_10FD9_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_STR_OFF  0x6    /* far pointer to the string */
#define ARG_STR_SEG  0x8

// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10FD9(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10FD9");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10FD9_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10FD9_00000E:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10F77(cpu);                           /* call 0xFF9E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x6)); /* add sp, 0x6 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void string_pixel_width(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10FD9");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_10AE);

    /* fn_10F77(string, 0xFFFF): width of every character */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, ARG_STR_SEG)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_STR_OFF)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_10AE, fn_10F77); /* push cs / call near 0xFF9E */
    pop_args(cpu, 0x6); /* add sp, 0x6 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_10FD9(CPU *cpu) { string_pixel_width(cpu); }
