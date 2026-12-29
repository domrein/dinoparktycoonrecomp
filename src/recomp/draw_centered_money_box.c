/*
 * draw_centered_money_box.c - cleaned body of fn_258BB (linear 0x258BB).
 *
 * Far, entry 234B:240B. Six word arguments: value lo/hi ss:[bp+6]/[bp+8],
 * x1 [bp+0xA], y1 [bp+0xC], x2 [bp+0xE], y2 [bp+0x10]. Frame of 0x1A
 * bytes: text buffer [bp-0x1A], text y [bp-6], text x [bp-4], height
 * [bp-2]. SI (x1) and DI saved.
 *
 * Called from draw_bank_figures for each money figure.
 *
 *   text = format_money(value) copied to the stack buffer
 *   text x = (x1 + x2) / 2 - string_pixel_width / 2 (halves toward zero)
 *   text y = y2 - font_height - 1
 *   w = x2 - x1 + 1; h = y2 - y1 + 1
 *   fill_rect_on_page(2, x1, y1, w, h, 0xF7)
 *   draw_string(text, text x, text y, 2, 0x30)
 *   mark_dirty_rect_both(x1, y1, w, h)
 *   (the colour / style byte pushes keep AH)
 *
 * Name inferred from behavior. fn_258BB is a one-line shim.
 *
 * src/recomp/fn_258BB_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_258BB(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_258BB");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x1A)); /* sub sp, 0x1A */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_258BB_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_258BB_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_21D62(cpu);                           /* call 202C:1AA2 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE)))); /* add ax, word ss:[bp+0xE] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)))); /* sub ax, word ss:[bp+-0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x10))); /* mov ax, word ss:[bp+0x10] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC)))); /* sub ax, word ss:[bp+0xC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->al = (uint8_t)(0xF7);               /* mov al, 0xF7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0x30);               /* mov al, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1A)); /* lea ax, word ss:[bp+-0x1A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_VALUE_LO    0x6
#define ARG_VALUE_HI    0x8
#define ARG_X1          0xA
#define ARG_Y1          0xC
#define ARG_X2          0xE
#define ARG_Y2          0x10
#define LOC_TEXT        (-0x1A)   /* formatted money string, 20 bytes */
#define LOC_TEXT_Y      (-0x6)
#define LOC_TEXT_X      (-0x4)
#define LOC_HEIGHT      (-0x2)
#define BOX_COLOUR      0xF7
#define TEXT_STYLE      0x30

/* Halve toward zero: cwd; sub ax, dx; sar ax, 1. */
static uint16_t half_toward_zero(CPU *cpu, uint16_t v)
{
    cpu->ax = v;
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000;
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    return sar16(cpu, cpu->ax, 1);
}

/* Linear 0x258BB. */
void draw_centered_money_box(CPU *cpu)
{

    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_258BB");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x1A);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->si = bp16(cpu, ARG_X1);
    stack_check(cpu, SEG_234B);

    push16(cpu, bp16(cpu, ARG_VALUE_HI));
    push16(cpu, bp16(cpu, ARG_VALUE_LO));
    far_call(cpu, SEG_234B, fn_21D62);                /* format_money */
    pop_args(cpu, 0x4);
    push16(cpu, cpu->dx);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOC_TEXT);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_05E79);                /* string copy */
    pop_args(cpu, 0x8);
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOC_TEXT);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_10FD9);                /* string_pixel_width */
    pop_args(cpu, 0x4);
    cpu->di = cpu->ax;
    far_call(cpu, SEG_234B, fn_10F4A);                /* font_height */
    set_bp16(cpu, LOC_HEIGHT, cpu->ax);

    /* text x = (x1 + x2) / 2 - width / 2 */
    cpu->ax = flags_add16(cpu, cpu->si, bp16(cpu, ARG_X2));
    cpu->dx = half_toward_zero(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    cpu->ax = half_toward_zero(cpu, cpu->di);
    cpu->dx = pop16(cpu);
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    set_bp16(cpu, LOC_TEXT_X, cpu->dx);

    /* text y = y2 - font height - 1 */
    cpu->ax = bp16(cpu, ARG_Y2);
    cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOC_HEIGHT));
    cpu->ax = dec16(cpu, cpu->ax);
    set_bp16(cpu, LOC_TEXT_Y, cpu->ax);

    cpu->ax = flags_sub16(cpu, bp16(cpu, ARG_X2), cpu->si);
    cpu->ax = inc16(cpu, cpu->ax);
    cpu->di = cpu->ax;                               /* width = x2 - x1 + 1 */
    cpu->ax = flags_sub16(cpu, bp16(cpu, ARG_Y2), bp16(cpu, ARG_Y1));
    cpu->ax = inc16(cpu, cpu->ax);
    set_bp16(cpu, LOC_HEIGHT, cpu->ax);               /* height = y2 - y1 + 1 */

    cpu->al = BOX_COLOUR;                            /* AH kept */
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOC_HEIGHT));
    push16(cpu, cpu->di);
    push16(cpu, bp16(cpu, ARG_Y1));
    push16(cpu, cpu->si);
    cpu->al = 0x2;                                   /* AH kept */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0FA1E);                /* fill_rect_on_page */
    pop_args(cpu, 0xC);

    cpu->al = TEXT_STYLE;                            /* AH kept */
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, LOC_TEXT_Y));
    push16(cpu, bp16(cpu, LOC_TEXT_X));
    push16(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->bp + LOC_TEXT);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_1101A);                /* draw_string */
    pop_args(cpu, 0xC);

    push16(cpu, bp16(cpu, LOC_HEIGHT));
    push16(cpu, cpu->di);
    push16(cpu, bp16(cpu, ARG_Y1));
    push16(cpu, cpu->si);
    far_call(cpu, SEG_234B, fn_0C33E);                /* mark_dirty_rect_both */
    pop_args(cpu, 0x8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x258BB: address shim for existing call sites. */
void fn_258BB(CPU *cpu) { draw_centered_money_box(cpu); }
