/*
 * draw_money_value.c - cleaned body of fn_21EB6 (linear 0x21EB6).
 *
 * Far, entry 202C:1BF6, called with push cs + near call from fn_21F3B.
 * Arguments:
 *   ss:[bp+6]:[bp+8]  int32 amount
 *   ss:[bp+0xA]       x (right edge)
 *   ss:[bp+0xC]       y (bottom edge)
 * Frame of 0x18 bytes: text [bp-0x18], height [bp-0x4], width [bp-0x2].
 * SI (x) and DI (y) saved.
 *
 *   text = format_money(amount) copied to the local buffer
 *   width = string_pixel_width(text); height = font_height()
 *   x -= width; y -= height
 *   fill_rect_on_page(2, x, y, width, height, 0x9F)
 *   draw_string(text, x, y, 2, 0xF9)
 *
 * Name inferred from behavior. fn_21EB6 is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_21EB6(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_21EB6");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x18)); /* sub sp, 0x18 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov di, word ss:[bp+0xC] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_21EB6_000019;   /* ja 0x0019 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_21EB6_000019:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_202C);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_21D62(cpu);                           /* call 0xFEAC */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->si = (uint16_t)(flags_sub16(cpu, cpu->si, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* sub si, word ss:[bp+-0x2] */
//     cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub di, word ss:[bp+-0x4] */
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18)); /* lea ax, word ss:[bp+-0x18] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_AMOUNT_LO    0x6
#define ARG_AMOUNT_HI    0x8
#define ARG_X            0xA    /* right edge */
#define ARG_Y            0xC    /* bottom edge */
#define LOCAL_WIDTH      (-0x2)
#define LOCAL_HEIGHT     (-0x4)
#define LOCAL_TEXT       (-0x18)
#define PAGE             0x2
#define FILL_COLOR       0x9F
#define TEXT_COLOR       0xF9

#define PUSH_LOCAL(off) push16(cpu, cpu->ss); cpu->ax = (uint16_t)(cpu->bp + (off)); push16(cpu, cpu->ax)

/* Linear 0x21EB6. */
void draw_money_value(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21EB6");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x18);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, ARG_X);
    cpu->di = bp16(cpu, ARG_Y);
    stack_check(cpu, SEG_202C);

    push16(cpu, bp16(cpu, ARG_AMOUNT_HI));
    push16(cpu, bp16(cpu, ARG_AMOUNT_LO));
    push16(cpu, SEG_202C);
    near_call(cpu, fn_21D62);                 /* format_money */
    pop_args(cpu, 0x4);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    PUSH_LOCAL(LOCAL_TEXT);
    far_call(cpu, SEG_202C, fn_05E79);        /* strcpy */
    pop_args(cpu, 0x8);
    PUSH_LOCAL(LOCAL_TEXT);
    far_call(cpu, SEG_202C, fn_10FD9);        /* string_pixel_width */
    pop_args(cpu, 0x4);
    set_bp16(cpu, LOCAL_WIDTH, cpu->ax);
    far_call(cpu, SEG_202C, fn_10F4A);        /* font_height */
    set_bp16(cpu, LOCAL_HEIGHT, cpu->ax);

    /* Place the text so it ends at (x, y). */
    cpu->si = flags_sub16(cpu, cpu->si, bp16(cpu, LOCAL_WIDTH));
    cpu->di = flags_sub16(cpu, cpu->di, bp16(cpu, LOCAL_HEIGHT));
    cpu->al = FILL_COLOR;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOCAL_HEIGHT));
    push16(cpu, bp16(cpu, LOCAL_WIDTH));
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    cpu->al = PAGE;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0FA1E);        /* fill_rect_on_page */
    pop_args(cpu, 0xC);
    cpu->al = TEXT_COLOR;
    push16(cpu, cpu->ax);
    cpu->ax = PAGE;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->di);
    push16(cpu, cpu->si);
    PUSH_LOCAL(LOCAL_TEXT);
    far_call(cpu, SEG_202C, fn_1101A);        /* draw_string */
    pop_args(cpu, 0xC);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x21EB6: address shim for existing call sites. */
void fn_21EB6(CPU *cpu) { draw_money_value(cpu); }
