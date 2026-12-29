/*
 * draw_centered_text_lines.c - cleaned body of fn_27D79 (linear 0x27D79, 27B0:0279).
 *
 * Near call (push cs / call) from animate_auction_scene (fn_28063), and far
 * call from park_tick_and_click (fn_1C6F8). Two word arguments: x ss:[bp+6],
 * y ss:[bp+8]. Frame of 4 bytes (line x bp-2, line width bp-4). SI and DI
 * saved. Stack check.
 *
 *   fill_rect_on_page(3, x, y + 1, ds:[0xBE5E], 0x22, 0xF5): clear the box
 *   select_font(0); h = font_height() + 1
 *   line y = y + 1 + (0x21 - h * ds:[0x6C40]) / 2 (signed, toward zero)
 *   for each line i < ds:[0x6C40] (signed):
 *     line x = x + (ds:[0xBE5E] - string_pixel_width(line i)) / 2
 *     draw_string(line i, line x, line y, 3, 0xF9)
 *     line y += font_height() + 1
 *   The line pointers are the far pointers at ds:0xBE70 written by
 *   wrap_text_into_lines (fn_27C84).
 *
 * The name draw_centered_text_lines is inferred from behavior. fn_27D79 is a
 * one-line shim.
 *
 * src/recomp/fn_27D79_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27D79(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27D79");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov di, word ss:[bp+0x8] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27D79_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27D79_000016:;
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
//     cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x22);              /* mov ax, 0x22 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE5E)); /* push word ds:[0xBE5E] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)mem_read16(cpu, cpu->ds, 0x6C40); cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul word ds:[0x6C40] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x21);              /* mov ax, 0x21 */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_27D79_0000AC;                  /* jmp 0x00AC */
// L_fn_27D79_000058:;
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE5E)); /* mov ax, word ds:[0xBE5E] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->bx = (uint16_t)(cpu->si);           /* mov bx, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, cl */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x418E))); /* push word ds:[bx+-0x418E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4190))); /* push word ds:[bx+-0x4190] */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, cpu->ax)); /* add di, ax */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_27D79_0000AC:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0x6C40)); /* cmp si, word ds:[0x6C40] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_27D79_000058;   /* jl 0x0058 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_X          0x6
#define ARG_Y          0x8
#define LOCAL_X        (-0x2)
#define LOCAL_WIDTH    (-0x4)
#define WRAP_WIDTH     0xBE5E  /* pixel width set by set_text_wrap_width */
#define LINE_COUNT     0x6C40  /* lines produced by wrap_text_into_lines */
#define LINE_PTRS      0xBE70  /* far pointer to each line */

/* Signed divide by 2, rounding toward zero: cwd; sub ax, dx; sar ax, 1. */
static uint16_t half_toward_zero(CPU *cpu)
{
    cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->ax = sar16(cpu, cpu->ax, 0x1);
    return cpu->ax;
}

static void push_line_ptr(CPU *cpu)
{
    cpu->bx = cpu->si;
    cpu->cl = 0x2;
    cpu->bx = shl16(cpu, cpu->bx, cpu->cl);
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LINE_PTRS + 2)));
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LINE_PTRS)));
}

/* Linear 0x27D79. */
void draw_centered_text_lines(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27D79");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_Y);
    stack_check(cpu, SEG_27B0);

    /* Clear the text box: fill_rect_on_page(3, x, y + 1, width, 0x22, 0xF5). */
    cpu->di = inc16(cpu, cpu->di);
    cpu->al = 0xF5;
    push16(cpu, cpu->ax);
    cpu->ax = 0x22;
    push16(cpu, cpu->ax);
    push16(cpu, mem_read16(cpu, cpu->ds, WRAP_WIDTH));
    push16(cpu, cpu->di);
    push16(cpu, bp16(cpu, ARG_X));
    cpu->al = 0x3;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, fn_0FA1E);        /* fill_rect_on_page */
    pop_args(cpu, 0xC);

    /* First baseline: y + 1 + (0x21 - (font_height + 1) * line count) / 2. */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_27B0, fn_10F17);        /* select_font(0) */
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_27B0, fn_10F4A);        /* font_height */
    cpu->ax = inc16(cpu, cpu->ax);
    imul16(cpu, mem_read16(cpu, cpu->ds, LINE_COUNT));
    push16(cpu, cpu->ax);
    cpu->ax = 0x21;
    cpu->dx = pop16(cpu);
    cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
    cpu->di = flags_add16(cpu, cpu->di, half_toward_zero(cpu));

    cpu->si = logic16(cpu, cpu->si ^ cpu->si);
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, LINE_COUNT));
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))
            break;
        /* Center the line: x + (width - string width) / 2. */
        push_line_ptr(cpu);
        far_call(cpu, SEG_27B0, fn_10FD9);    /* string_pixel_width */
        pop_args(cpu, 0x4);
        set_bp16(cpu, LOCAL_WIDTH, cpu->ax);
        cpu->ax = mem_read16(cpu, cpu->ds, WRAP_WIDTH);
        cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_WIDTH));
        cpu->dx = bp16(cpu, ARG_X);
        cpu->dx = flags_add16(cpu, cpu->dx, half_toward_zero(cpu));
        set_bp16(cpu, LOCAL_X, cpu->dx);
        cpu->al = 0xF9;
        push16(cpu, cpu->ax);
        cpu->ax = 0x3;
        push16(cpu, cpu->ax);
        push16(cpu, cpu->di);
        push16(cpu, cpu->dx);
        push_line_ptr(cpu);
        far_call(cpu, SEG_27B0, fn_1101A);    /* draw_string */
        pop_args(cpu, 0xC);
        far_call(cpu, SEG_27B0, fn_10F4A);    /* font_height */
        cpu->ax = inc16(cpu, cpu->ax);
        cpu->di = flags_add16(cpu, cpu->di, cpu->ax);
        cpu->si = inc16(cpu, cpu->si);
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);
}

/* 0x27D79: address shim for existing call sites. */
void fn_27D79(CPU *cpu) { draw_centered_text_lines(cpu); }
