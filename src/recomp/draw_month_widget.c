/*
 * draw_month_widget.c - cleaned body of fn_0B37E (linear 0x0B37E).
 *
 * Far, entry 0B29:00EE; also reached by a near call that pushes CS and
 * 0xFFFF (fn_0C029). No arguments. SI is saved. Stack check.
 *
 * Draws the optional leading month widget of the bottom icon bar, if
 * byte ds:[0x3C68] (month widget shown) != 0:
 *   sprite SI = month ds:[0xCCFE] + 0x27; if SI > 0x32 (signed): SI = 0x27
 *   push_font fn_0DC3F(ds:[0x9AAB])
 *   draw_shape_and_mark_dirty fn_0C392(SI, 3, DG_SCROLL + ds:[0x95ED],
 *                                     ds:[0x95EB], 0)
 *   if word ds:[0x3C6F] != -1 (an animation frame):
 *     fn_0C392(ds:[0x3C6F] + 0x21, 3, DG_SCROLL + ds:[0x95ED],
 *              ds:[0x95EB], 0)
 *     ds:[0x3C6F]++; if ds:[0x3C6F] >= 6 (signed): ds:[0x3C6F] = -1
 *   pop_font fn_0DC76()
 * ds:[0x3DEE] is DG_SCROLL, ds:[0x95ED] / ds:[0x95EB] the widget's x
 * offset / y (layout_bottom_icon_bar).
 *
 * The name draw_month_widget is inferred from behavior. fn_0B37E is a
 * one-line shim.
 *
 * src/recomp/fn_0B37E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B37E(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B37E");
//     push16(cpu, cpu->si);                    /* push si */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B37E_00000C;   /* ja 0x000C */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B37E_00000C:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3C68)); /* mov al, byte ds:[0x3C68] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_0B37E_00008A;   /* je 0x008A */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFE)); /* mov ax, word ds:[0xCCFE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x27)); /* add ax, 0x27 */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
//     if (cc_le(cpu)) goto L_fn_0B37E_000025;  /* jle 0x0025 */
//     cpu->si = (uint16_t)(0x27);              /* mov si, 0x27 */
// L_fn_0B37E_000025:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x1014 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0xFFFF); /* cmp word ds:[0x3C6F], 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0B37E_000085;   /* je 0x0085 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x95EB)); /* push word ds:[0x95EB] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3DEE)); /* mov ax, word ds:[0x3DEE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x95ED))); /* add ax, word ds:[0x95ED] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C6F)); /* mov ax, word ds:[0x3C6F] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x21)); /* add ax, 0x21 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     /* nop */                                /* nop */
//     push16(cpu, SEG_0B29);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0C392(cpu);                           /* call 0x1014 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3C6F] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C6F), 0x6); /* cmp word ds:[0x3C6F], 0x6 */
//     if (cc_l(cpu)) goto L_fn_0B37E_000085;   /* jl 0x0085 */
//     mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C6F], 0xFFFF */
// L_fn_0B37E_000085:;
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
// L_fn_0B37E_00008A:;
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define DG_MONTH_WIDGET  0x3C68   /* byte: leading month widget shown */
#define DG_MONTH_ANIM    0x3C6F   /* word: animation frame, -1 = none */
#define DG_MONTH         0xCCFE   /* word: current month */
#define DG_WIDGET_Y      0x95EB
#define DG_WIDGET_X      0x95ED
#define DG_SCROLL        0x3DEE
#define DG_WIDGET_FONT   0x9AAB
#define MONTH_SPRITE     0x27
#define MONTH_SPRITE_MAX 0x32
#define ANIM_SPRITE      0x21

/* fn_0C392(sprite, 3, DG_SCROLL + ds:[0x95ED], ds:[0x95EB], 0), near call
 * with CS pushed. */
#define DRAW_WIDGET_SHAPE(cpu, sprite_stmt) \
    do { \
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */ \
        push16(cpu, cpu->ax);                /* push ax */ \
        push16(cpu, mem_read16(cpu, cpu->ds, DG_WIDGET_Y)); /* push word ds:[0x95EB] */ \
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_SCROLL)); /* mov ax, word ds:[0x3DEE] */ \
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_WIDGET_X))); /* add ax, word ds:[0x95ED] */ \
        push16(cpu, cpu->ax);                /* push ax */ \
        cpu->al = (uint8_t)(0x3);            /* mov al, 0x3 */ \
        push16(cpu, cpu->ax);                /* push ax */ \
        sprite_stmt; \
        push16(cpu, cpu->ax);                /* push ax */ \
        /* nop */                            /* nop */ \
        push16(cpu, cpu->cs);                /* push cs */ \
        near_call(cpu, fn_0C392);            /* call 0x1014 */ \
        pop_args(cpu, 0xA);                  /* add sp, 0xA */ \
    } while (0)

void draw_month_widget(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B37E");
    push16(cpu, cpu->si);                    /* push si */
    stack_check(cpu, SEG_0B29);

    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, DG_MONTH_WIDGET)); /* mov al, byte ds:[0x3C68] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
    if (!cc_e(cpu)) {                        /* je 0x008A */
        cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_MONTH)); /* mov ax, word ds:[0xCCFE] */
        cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, MONTH_SPRITE)); /* add ax, 0x27 */
        cpu->si = (uint16_t)(cpu->ax);       /* mov si, ax */
        flags_cmp16(cpu, cpu->si, MONTH_SPRITE_MAX); /* cmp si, 0x32 */
        if (!cc_le(cpu))                     /* jle 0x0025 */
            cpu->si = (uint16_t)(MONTH_SPRITE); /* mov si, 0x27 */
        push16(cpu, mem_read16(cpu, cpu->ds, DG_WIDGET_FONT)); /* push word ds:[0x9AAB] */
        far_call(cpu, SEG_0B29, fn_0DC3F);   /* call 0D88:03BF */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */

        DRAW_WIDGET_SHAPE(cpu, cpu->ax = (uint16_t)(cpu->si) /* mov ax, si */);

        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MONTH_ANIM), 0xFFFF); /* cmp word ds:[0x3C6F], 0xFFFF */
        if (!cc_e(cpu)) {                    /* je 0x0085 */
            DRAW_WIDGET_SHAPE(cpu, cpu->ax = (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, DG_MONTH_ANIM), ANIM_SPRITE)) /* mov ax, word ds:[0x3C6F]; add ax, 0x21 */);
            mem_write16(cpu, cpu->ds, DG_MONTH_ANIM, inc16(cpu, mem_read16(cpu, cpu->ds, DG_MONTH_ANIM))); /* inc word ds:[0x3C6F] */
            flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_MONTH_ANIM), 0x6); /* cmp word ds:[0x3C6F], 0x6 */
            if (!cc_l(cpu))                  /* jl 0x0085 */
                mem_write16(cpu, cpu->ds, DG_MONTH_ANIM, (uint16_t)(0xFFFF)); /* mov word ds:[0x3C6F], 0xFFFF */
        }
        far_call(cpu, SEG_0B29, fn_0DC76);   /* call 0D88:03F6 */
    }
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    far_return(cpu);                         /* retf */
}

void fn_0B37E(CPU *cpu) { draw_month_widget(cpu); }
