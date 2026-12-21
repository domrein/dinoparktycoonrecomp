/*
 * draw_bottom_cash_caption.c - cleaned body of fn_1D14B (linear 0x1D14B).
 *
 * Far (SEG_1D0A), entry 1D0A:00AB. No arguments, no frame. Called from
 * fn_1BDA2 (the mall animation loop), update_pen_dinos and
 * update_title_intro_frame.
 *
 *   push_font(ds:[0x9AAB])
 *   draw_shape_and_mark_dirty(8, 3, ds:[0x3DEE] + 2, 0xB4, 0)
 *   pop_font()
 *   draw_centered_caption(3, 5, 0xB8, 0x46, 0xC, 0)  (push cs / near call)
 *
 * draw_centered_caption formats ds:[0xBAD4] (working cash), so this draws
 * the cash caption near the bottom left (inferred).
 *
 * The name draw_bottom_cash_caption is inferred from behavior. fn_1D14B is kept as a one-line shim.
 *
 * src/recomp/fn_1D14B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "dgroup.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1D14B(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1D14B");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1D14B_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1D14B_00000B:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB4);              /* mov ax, 0xB4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x2)); /* add ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C392(cpu);                           /* call 0B29:1102 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x46);              /* mov ax, 0x46 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xB8);              /* mov ax, 0xB8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E47D(cpu);                           /* call 0x1332 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* DGROUP globals (DG_FONT_ID ds:0x9AAB and DG_SCROLL ds:0x3DEE from dgroup.h) */
#define SHAPE_PANEL         0x8         /* shape drawn behind the caption */
#define SHAPE_MAP           0x3
#define SHAPE_X_OFFSET      0x2         /* shape x = DG_SCROLL + 2 */
#define SHAPE_Y             0xB4

/* Caption arguments (inferred from draw_centered_caption, fn_1E47D) */
#define CASH_CAPTION_MODE   0x3
#define CASH_CAPTION_X      0x5
#define CASH_CAPTION_Y      0xB8
#define CASH_CAPTION_SPAN   0x46
#define CASH_CAPTION_ARG5   0xC

/* Linear 0x1D14B. */
void draw_bottom_cash_caption(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1D14B");
    stack_check(cpu, SEG_1D0A);

    /* Select the widget font, draw shape 8 at (scroll + 2, 0xB4), restore the font. */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_FONT_ID)); /* push word ds:[0x9AAB] */
    far_call(cpu, SEG_1D0A, fn_0DC3F);       /* call 0D88:03BF */
    pop_args(cpu, 0x2);

    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, SHAPE_Y);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_SCROLL);
    cpu->ax = flags_add16(cpu, cpu->ax, SHAPE_X_OFFSET);
    push16(cpu, cpu->ax);
    cpu->al = SHAPE_MAP;
    push16(cpu, cpu->ax);
    push16(cpu, SHAPE_PANEL);
    far_call(cpu, SEG_1D0A, fn_0C392);       /* call 0B29:1102 */
    pop_args(cpu, 0xA);
    far_call(cpu, SEG_1D0A, fn_0DC76);       /* call 0D88:03F6 */

    /* draw_centered_caption(3, 5, 0xB8, 0x46, 0xC, 0). */
    cpu->ax = logic16(cpu, 0); /* xor ax, ax */
    push16(cpu, cpu->ax);
    push16(cpu, CASH_CAPTION_ARG5);
    push16(cpu, CASH_CAPTION_SPAN);
    push16(cpu, CASH_CAPTION_Y);
    push16(cpu, CASH_CAPTION_X);
    push16(cpu, CASH_CAPTION_MODE);
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                            /* near call return addr */
    fn_1E47D(cpu);                                         /* call 0x1332 */
    pop_args(cpu, 0xC);
    far_return(cpu);
}

/* 0x1D14B: address shim for existing call sites. */
void fn_1D14B(CPU *cpu) { draw_bottom_cash_caption(cpu); }
