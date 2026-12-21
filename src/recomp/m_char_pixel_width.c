/*
 * m_char_pixel_width.c - cleaned body of fn_10F5E (linear 0x10F5E).
 *
 * Far, entry 10AE:048E; also reached by near calls that push CS and
 * 0xFFFF. No arguments. Stack check.
 *
 * Returns in AX the pixel width of the string ds:0x42D3 ("M"):
 *   string_pixel_width(ds:0x42D3)   (fn_10FD9, near)
 * Callers use it as the width of one character cell: draw_text_control
 * (0x123D6) adds it to the measured text width, and
 * text_control_handler (0x125DA) uses it + 1 times the control width.
 * The same routine appears a second time past select_font's retf in
 * the lifted select_font copy.
 *
 * The name m_char_pixel_width is inferred from behavior. fn_10F5E is a
 * one-line shim.
 *
 * src/recomp/fn_10F5E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_M_STRING  0x42D3  /* "M" in DGROUP */


// Old lifted code (src/recomp/gen/recomp_008.c), kept for review:
//
// void fn_10F5E(CPU *cpu)
// {
//     cpu->cs = SEG_10AE;
//     RECOMP_ENTER("fn_10F5E");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_10F5E_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_10F5E_00000B:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x42D3);            /* mov ax, 0x42D3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_10AE);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_10FD9(cpu);                           /* call 0x007B */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void m_char_pixel_width(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F5E");
    stack_check(cpu, SEG_10AE);

    /* string_pixel_width(ds:0x42D3 "M") */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(DG_M_STRING);       /* mov ax, 0x42D3 */
    push16(cpu, cpu->ax);                    /* push ax */
    /* nop */                                /* nop */
    push16(cpu, SEG_10AE);                   /* push cs */
    near_call(cpu, string_pixel_width);      /* call 0x007B */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    far_return(cpu);                         /* retf */
}

void fn_10F5E(CPU *cpu) { m_char_pixel_width(cpu); }
