/*
 * draw_food_stock_counts.c - cleaned body of fn_1FB8B (linear 0x1FB8B).
 *
 * Far (retf), entry 1D0A:2AEB. No arguments. Frame of 0x16 bytes: text
 * buffer [bp-0x16], cell y [bp-0xC], cell x [bp-0xA], cell pointer
 * [bp-0x8]:[bp-0x6], field width [bp-0x4], colour [bp-0x2]. SI and DI
 * saved. Stack check. Called near (push cs / call near) from
 * food_shop_handler (fn_1F773, three sites), start_view3 (fn_1F360) and
 * refresh_selection_panel (fn_1F47F).
 *
 * Draws the three food stock counts of the current food page:
 *   width = string_pixel_width("000") + 4; height = font_height()
 *   if food page ds:[0x5EE1] is 0..2 (signed):
 *     colour = ds:0x5ED7[page]; select_font(0)
 *     for i = 0..2:
 *       cell = ds:0x5ECB + i*4 (x, y)
 *       sprintf(text, "%d", ds:0xB9E4[page*3 + i])  (saved stock)
 *       fill_rect_on_page(2, x - width, y - height, width, height, colour)
 *       draw_string(text, x - string_pixel_width(text), ...) right aligned
 *       mark_dirty_rect_both(x - width, y - height, width, height)
 *
 * The name draw_food_stock_counts is inferred from behavior.
 * fn_1FB8B is a one-line shim.
 *
 * src/recomp/fn_1FB8B_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define LOCAL_TEXT      (-0x16)
#define LOCAL_CELL_Y    (-0xC)
#define LOCAL_CELL_X    (-0xA)
#define LOCAL_CELL_OFF  (-0x8)
#define LOCAL_CELL_SEG  (-0x6)
#define LOCAL_WIDTH     (-0x4)
#define LOCAL_COLOUR    (-0x2)
#define FOOD_PAGE       0x5EE1   /* 0..2 */
#define PAGE_COLOUR     0x5ED7   /* word per page */
#define CELL_POS        0x5ECB   /* x, y pairs for the three cells */
#define SAVED_STOCK     0xB9E4   /* int16 [page][3], encoded as ds:[bx-0x461C] */
#define STR_000         0x6153   /* "000" */
#define FMT_D           0x608A   /* "%d" */

// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1FB8B(CPU *cpu)
// {
//     cpu->cs = SEG_1D0A;
//     RECOMP_ENTER("fn_1FB8B");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1FB8B_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1FB8B_000013:;
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6153);            /* mov ax, 0x6153 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F4A(cpu);                           /* call 10AE:046A */
//     cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x0); /* cmp word ds:[0x5EE1], 0x0 */
//     if (cc_ge(cpu)) goto L_fn_1FB8B_000037;  /* jge 0x0037 */
//     goto L_fn_1FB8B_000112;                  /* jmp 0x0112 */
// L_fn_1FB8B_000037:;
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x5EE1), 0x2); /* cmp word ds:[0x5EE1], 0x2 */
//     if (cc_le(cpu)) goto L_fn_1FB8B_000041;  /* jle 0x0041 */
//     goto L_fn_1FB8B_000112;                  /* jmp 0x0112 */
// L_fn_1FB8B_000041:;
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov bx, word ds:[0x5EE1] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x5ED7))); /* mov ax, word ds:[bx+0x5ED7] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_1FB8B_00010A;                  /* jmp 0x010A */
// L_fn_1FB8B_00005E:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x5ECB)); /* add ax, 0x5ECB */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ds)); /* mov word ss:[bp+-0x6], ds */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x5EE1)); /* mov ax, word ds:[0x5EE1] */
//     cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->dx = (uint16_t)(cpu->di);           /* mov dx, di */
//     { uint16_t _v = cpu->dx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->dx = (uint16_t)(_r); } } /* shl dx, 0x1 */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->dx)); /* add ax, dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x461C))); /* push word ds:[bx+-0x461C] */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x608A);            /* mov ax, 0x608A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->al = (uint8_t)(0xF9);               /* mov al, 0xF9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov dx, word ss:[bp+-0xA] */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC))); /* mov ax, word ss:[bp+-0xC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* mov ax, word ss:[bp+-0xA] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)))); /* sub ax, word ss:[bp+-0x4] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_1D0A); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
// L_fn_1FB8B_00010A:;
//     flags_cmp16(cpu, cpu->di, 0x3);          /* cmp di, 0x3 */
//     if (cc_ge(cpu)) goto L_fn_1FB8B_000112;  /* jge 0x0112 */
//     RECOMP_TICK(cpu);
//     goto L_fn_1FB8B_00005E;                  /* jmp 0x005E */
// L_fn_1FB8B_000112:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void draw_food_stock_counts(CPU *cpu)
{
    cpu->cs = SEG_1D0A;
    RECOMP_ENTER("fn_1FB8B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x16); /* sub sp, 0x16 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    stack_check(cpu, SEG_1D0A);

    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STR_000;                       /* mov ax, 0x6153 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_1D0A, fn_10FD9);        /* call 10AE:04F9 string_pixel_width */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->ax = flags_add16(cpu, cpu->ax, 0x4); /* add ax, 0x4 */
    set_bp16(cpu, LOCAL_WIDTH, cpu->ax);      /* mov word ss:[bp+-0x4], ax */
    far_call(cpu, SEG_1D0A, fn_10F4A);        /* call 10AE:046A font_height */
    cpu->si = cpu->ax;                       /* mov si, ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_PAGE), 0x0); /* cmp word ds:[0x5EE1], 0x0 */
    if (cc_ge(cpu)) {                        /* jge 0x0037 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, FOOD_PAGE), 0x2); /* cmp word ds:[0x5EE1], 0x2 */
    if (cc_le(cpu)) {                        /* jle 0x0041 */
        cpu->bx = mem_read16(cpu, cpu->ds, FOOD_PAGE); /* mov bx, word ds:[0x5EE1] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PAGE_COLOUR)); /* mov ax, word ds:[bx+0x5ED7] */
        set_bp16(cpu, LOCAL_COLOUR, cpu->ax); /* mov word ss:[bp+-0x2], ax */
        cpu->ax = logic16(cpu, (uint16_t)(cpu->ax ^ cpu->ax)); /* xor ax, ax */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_1D0A, fn_10F17);    /* call 10AE:0437 select_font */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        cpu->di = logic16(cpu, (uint16_t)(cpu->di ^ cpu->di)); /* xor di, di */
        for (;;) {
            flags_cmp16(cpu, cpu->di, 0x3);  /* cmp di, 0x3 */
            if (cc_ge(cpu))                  /* jge 0x0112 */
                break;
            RECOMP_TICK(cpu);

            cpu->ax = cpu->di;               /* mov ax, di */
            cpu->cl = 0x2;                   /* mov cl, 0x2 */
            cpu->ax = shl16(cpu, cpu->ax, cpu->cl); /* shl ax, cl */
            cpu->ax = flags_add16(cpu, cpu->ax, CELL_POS); /* add ax, 0x5ECB */
            set_bp16(cpu, LOCAL_CELL_SEG, cpu->ds); /* mov word ss:[bp+-0x6], ds */
            set_bp16(cpu, LOCAL_CELL_OFF, cpu->ax); /* mov word ss:[bp+-0x8], ax */
            {
                uint16_t o = bp16(cpu, LOCAL_CELL_OFF);
                uint16_t s = bp16(cpu, LOCAL_CELL_OFF + 2);
                cpu->bx = o;
                cpu->es = s;
            }                                /* les bx, word ss:[bp+-0x8] */
            cpu->ax = mem_read16(cpu, cpu->es, cpu->bx); /* mov ax, word es:[bx] */
            set_bp16(cpu, LOCAL_CELL_X, cpu->ax); /* mov word ss:[bp+-0xA], ax */
            cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* mov ax, word es:[bx+0x2] */
            set_bp16(cpu, LOCAL_CELL_Y, cpu->ax); /* mov word ss:[bp+-0xC], ax */
            cpu->ax = mem_read16(cpu, cpu->ds, FOOD_PAGE); /* mov ax, word ds:[0x5EE1] */
            cpu->dx = 0x6;                   /* mov dx, 0x6 */
            imul16(cpu, cpu->dx);            /* imul dx */
            cpu->dx = cpu->di;               /* mov dx, di */
            cpu->dx = shl16(cpu, cpu->dx, 0x1); /* shl dx, 0x1 */
            cpu->ax = flags_add16(cpu, cpu->ax, cpu->dx); /* add ax, dx */
            cpu->bx = cpu->ax;               /* mov bx, ax */
            push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + SAVED_STOCK))); /* push word ds:[bx+-0x461C] */
            push16(cpu, cpu->ds);            /* push ds */
            cpu->ax = FMT_D;                 /* mov ax, 0x608A */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ss);            /* push ss */
            cpu->ax = (uint16_t)(cpu->bp + LOCAL_TEXT); /* lea ax, word ss:[bp+-0x16] */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1D0A, fn_05BE8); /* call 0000:5BE8 sprintf */
            pop_args(cpu, 0xA);              /* add sp, 0xA */

            cpu->al = bp8(cpu, LOCAL_COLOUR); /* mov al, byte ss:[bp+-0x2] */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->si);            /* push si */
            push16(cpu, bp16(cpu, LOCAL_WIDTH)); /* push word ss:[bp+-0x4] */
            cpu->ax = bp16(cpu, LOCAL_CELL_Y); /* mov ax, word ss:[bp+-0xC] */
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si); /* sub ax, si */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOCAL_CELL_X); /* mov ax, word ss:[bp+-0xA] */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_WIDTH)); /* sub ax, word ss:[bp+-0x4] */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->al = 0x2;                   /* mov al, 0x2 */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1D0A, fn_0FA1E); /* call 0F0B:096E fill_rect_on_page */
            pop_args(cpu, 0xC);              /* add sp, 0xC */

            cpu->al = 0xF9;                  /* mov al, 0xF9 */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = 0x2;                   /* mov ax, 0x2 */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOCAL_CELL_Y); /* mov ax, word ss:[bp+-0xC] */
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si); /* sub ax, si */
            push16(cpu, cpu->ax);            /* push ax */
            push16(cpu, cpu->ss);            /* push ss */
            cpu->ax = (uint16_t)(cpu->bp + LOCAL_TEXT); /* lea ax, word ss:[bp+-0x16] */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1D0A, fn_10FD9); /* call 10AE:04F9 string_pixel_width */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
            cpu->dx = bp16(cpu, LOCAL_CELL_X); /* mov dx, word ss:[bp+-0xA] */
            cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax); /* sub dx, ax */
            push16(cpu, cpu->dx);            /* push dx */
            push16(cpu, cpu->ss);            /* push ss */
            cpu->ax = (uint16_t)(cpu->bp + LOCAL_TEXT); /* lea ax, word ss:[bp+-0x16] */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1D0A, fn_1101A); /* call 10AE:053A draw_string */
            pop_args(cpu, 0xC);              /* add sp, 0xC */

            push16(cpu, cpu->si);            /* push si */
            push16(cpu, bp16(cpu, LOCAL_WIDTH)); /* push word ss:[bp+-0x4] */
            cpu->ax = bp16(cpu, LOCAL_CELL_Y); /* mov ax, word ss:[bp+-0xC] */
            cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si); /* sub ax, si */
            push16(cpu, cpu->ax);            /* push ax */
            cpu->ax = bp16(cpu, LOCAL_CELL_X); /* mov ax, word ss:[bp+-0xA] */
            cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, LOCAL_WIDTH)); /* sub ax, word ss:[bp+-0x4] */
            push16(cpu, cpu->ax);            /* push ax */
            far_call(cpu, SEG_1D0A, fn_0C33E); /* call 0B29:10AE mark_dirty_rect_both */
            pop_args(cpu, 0x8);              /* add sp, 0x8 */
            cpu->di = inc16(cpu, cpu->di);   /* inc di */
        }
    }
    }
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x1FB8B: address shim for existing call sites. */
void fn_1FB8B(CPU *cpu) { draw_food_stock_counts(cpu); }
