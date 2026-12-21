/*
 * draw_left_cash_caption.c - cleaned body of fn_1E440 (linear 0x1E440).
 *
 * Far (SEG_1D0A), entry 1D0A:13A0. No arguments. Frame of 4 bytes: x at
 * [bp-4], mode at [bp-2]. Called from animate_land_screen (when
 * DG_SCROLL == 0), animate_auction_scene, blink_store_selection,
 * dinomart_screen_handler, food_purchase_affordability and
 * store_screen_handler.
 *
 *   [bp-4] = 0xB9; [bp-2] = 3
 *   draw_centered_caption(3, [bp-4], 0x1B, 0x2B, 9, 0x4C) (push cs / near)
 *
 * The counterpart of draw_right_cash_caption (fn_1D11F), which
 * animate_land_screen calls when DG_SCROLL == SCROLL_MAX. The x immediate
 * keeps the lift's widescreen hook 0xB9 + ((SCREEN_W - 320) >> 1).
 *
 * The name draw_left_cash_caption is inferred from behavior. fn_1E440 is kept as a one-line shim.
 *
 * src/recomp/fn_1E440_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_011.c (verbatim): */
// void fn_1E440(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1E440");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1E440_000011;   /* ja 0x0011 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1E440_000011:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(0xB9 + ((SCREEN_W - 320) >> 1))); /* mov word ss:[bp+-0x4], 0xB9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(0x3)); /* mov word ss:[bp+-0x2], 0x3 */
//     cpu->ax = (uint16_t)(0x4C);              /* mov ax, 0x4C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2B);              /* mov ax, 0x2B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x1B);              /* mov ax, 0x1B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_1D0A);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_1E47D(cpu);                           /* call 0x003D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Frame slots */
#define LOCAL_X             (-0x4)      /* caption left x */
#define LOCAL_MODE          (-0x2)      /* caption mode */
#define FRAME_LOCALS        0x4

/* Caption arguments (inferred from draw_centered_caption, fn_1E47D) */
#define CASH_CAPTION_X      0xB9        /* 185; widescreen hook adds (SCREEN_W - 320) / 2 */
#define CASH_CAPTION_MODE   0x3
#define CASH_CAPTION_Y      0x1B
#define CASH_CAPTION_SPAN   0x2B
#define CASH_CAPTION_ARG5   0x9
#define CASH_CAPTION_ARG6   0x4C

/* Linear 0x1E440. */
void draw_left_cash_caption(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1E440");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    stack_check(cpu, SEG_1D0A);

    /* Locals hold x and mode. The x immediate keeps its widescreen hook. */
    set_bp16(cpu, LOCAL_X, (uint16_t)(CASH_CAPTION_X + ((SCREEN_W - 320) >> 1)));
    set_bp16(cpu, LOCAL_MODE, CASH_CAPTION_MODE);

    /* draw_centered_caption(mode, x, y, span, arg5, arg6): arguments pushed right to left. */
    push16(cpu, CASH_CAPTION_ARG6);
    push16(cpu, CASH_CAPTION_ARG5);
    push16(cpu, CASH_CAPTION_SPAN);
    push16(cpu, CASH_CAPTION_Y);
    push16(cpu, bp16(cpu, LOCAL_X));
    push16(cpu, bp16(cpu, LOCAL_MODE));
    /* nop */                                /* nop */
    push16(cpu, SEG_1D0A);                   /* push cs */
    push16(cpu, 0xFFFF);                            /* near call return addr */
    fn_1E47D(cpu);                                         /* call 0x003D */
    pop_args(cpu, 0xC);

    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x1E440: address shim for existing call sites. */
void fn_1E440(CPU *cpu) { draw_left_cash_caption(cpu); }
