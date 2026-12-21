/*
 * char_pixel_width.c - cleaned body of fn_10FFA (linear 0x10FFA).
 *
 * Far, entry 10AE:052A; reached by near calls that push CS and 0xFFFF.
 * One byte argument: the character at ss:[bp+6]. BP saved.
 *
 * Returns in AX the width of the character in the current text font:
 *   AX = byte far ds:[0xA2DA][0x12 + (signed char) c]
 * (the width table starts at +0x12 of the font record). Called by the
 * string width routine fn_10F77 for each character.
 *
 * The name char_pixel_width is inferred from behavior. fn_10FFA is a
 * one-line shim.
 *
 * src/recomp/fn_10FFA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_CHAR       0x6    /* character (byte) */
#define DG_TEXT_FONT   0xA2DA /* far pointer: current font record */
#define FONT_WIDTHS    0x12   /* byte offset of the width table in the record */


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10FFA(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10FFA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10FFA_00000E;   /* ja 0x000E */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10FFA_00000E:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2DA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2DA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov al, byte es:[bx+0x12] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void char_pixel_width(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10FFA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    stack_check(cpu, SEG_10AE);

    /* AX = sign-extended character */
    cpu->al = bp8(cpu, ARG_CHAR);            /* mov al, byte ss:[bp+0x6] */
    cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */

    /* AX = font[0x12 + AX] */
    { uint16_t _o = mem_read16(cpu, cpu->ds, DG_TEXT_FONT); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(DG_TEXT_FONT + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax); /* add bx, ax */
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + FONT_WIDTHS)); /* mov al, byte es:[bx+0x12] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_10FFA(CPU *cpu) { char_pixel_width(cpu); }
