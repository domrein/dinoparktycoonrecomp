/*
 * draw_report_year_button.c - cleaned body of fn_20ADE (linear 0x20ADE).
 *
 * Far, entry 202C:081E. One word argument: ss:[bp+6] (year button index).
 * Frame of 0x16 bytes: text [bp-0x16], hotspot record far pointer
 * [bp-0xC]/[bp-0xA], bit [bp-0x8], color [bp-0x6], height [bp-0x4],
 * width [bp-0x2]. SI and DI saved.
 *
 * Office report year buttons (controls 0xFB..0x100 call it with
 * control - 0xFB; fn_20BF0 draws the row of buttons):
 *   select_font(1)
 *   record = find_object_by_id(index + 0xFB)
 *   if record != 0:0:
 *     width = x2 - x1 + 1; height = y2 - y1 + 1 of the record rectangle
 *     draw_bevel_panel(2, x1, y1, width, height)
 *     sprintf(text, "Year %d" (ds:0x653A), year ds:[0xCCFC] - index + 1)
 *     bit = 1 << index; mask = ds:0xBAEC[ds:[0x6254]]
 *     color = (mask & bit) ? ds:0x633C[index] : 0xF9
 *     draw_string(text, x1 + width / 2 - text width / 2, y1 + 4, 2, color)
 *       (halves round toward zero)
 *     mark_dirty_rect_both(x1, y1, width, height)
 *     select_font(0)
 *
 * Name inferred from behavior. fn_20ADE is kept as a one-line shim.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_20ADE(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_20ADE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x16)); /* sub sp, 0x16 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_20ADE_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_20ADE_000013:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFB)); /* add ax, 0xFB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0xA], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xC], ax */
//     { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0xA] */
//     if (cc_ne(cpu)) goto L_fn_20ADE_00003C;  /* jne 0x003C */
//     goto L_fn_20ADE_00010C;                  /* jmp 0x010C */
// L_fn_20ADE_00003C:;
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xC)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0xC) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0xC] */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov si, word es:[bx] */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov di, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* mov ax, word es:[bx+0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx))); /* sub ax, word es:[bx] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* mov ax, word es:[bx+0x6] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)))); /* sub ax, word es:[bx+0x2] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_12D5F(cpu);                           /* call 10AE:227F */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xCCFC)); /* mov ax, word ds:[0xCCFC] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)))); /* sub ax, word ss:[bp+0x6] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x653A);            /* mov ax, 0x653A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05BE8(cpu);                           /* call 0000:5BE8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->cl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov cl, byte ss:[bp+0x6] */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x8], ax */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6254)); /* mov bx, word ds:[0x6254] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x4514)) & cpu->ax); /* test word ds:[bx+-0x4514], ax */
//     if (cc_e(cpu)) goto L_fn_20ADE_0000AE;   /* je 0x00AE */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x633C))); /* mov ax, word ds:[bx+0x633C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     goto L_fn_20ADE_0000B3;                  /* jmp 0x00B3 */
// L_fn_20ADE_0000AE:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(0xF9)); /* mov word ss:[bp+-0x6], 0xF9 */
// L_fn_20ADE_0000B3:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* mov al, byte ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4)); /* add ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10FD9(cpu);                           /* call 10AE:04F9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->dx)); /* sub ax, dx */
//     { int16_t _v = (int16_t)cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint8_t _s = (_c >= 16) ? 15 : _c; int16_t _r = _v >> _s; int _cf = (_c >= 16) ? (_v < 0) : ((_v >> (_s - 1)) & 1); cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0); flags_shift16(cpu, (uint16_t)_r); cpu->ax = (uint16_t)((uint16_t)_r); } } /* sar ax, 0x1 */
//     cpu->dx = (uint16_t)(cpu->si);           /* mov dx, si */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     push16(cpu, cpu->dx);                    /* push dx */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16)); /* lea ax, word ss:[bp+-0x16] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1101A(cpu);                           /* call 10AE:053A */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10F17(cpu);                           /* call 10AE:0437 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
// L_fn_20ADE_00010C:;
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_INDEX        0x6
#define LOCAL_WIDTH      (-0x2)
#define LOCAL_HEIGHT     (-0x4)
#define LOCAL_COLOR      (-0x6)
#define LOCAL_BIT        (-0x8)
#define LOCAL_RECT_SEG   (-0xA)
#define LOCAL_RECT_OFF   (-0xC)
#define LOCAL_TEXT       (-0x16)
#define YEAR             0xCCFC   /* current year */
#define REPORT_PAGE      0x6254   /* selected report / page (inferred) */
#define PAGE_MASKS       (-0x4514) /* ds:0xBAEC, page bit masks per report (inferred) */
#define PAGE_COLORS      0x633C   /* color per year button index (inferred) */
#define FMT_YEAR         0x653A   /* "Year %d" */
#define HOTSPOT_BASE     0xFB     /* hotspot id = index + 0xFB */
#define COLOR_DISABLED   0xF9

/* push ss; lea ax, [bp+off]; push ax */
#define PUSH_LOCAL(off) push16(cpu, cpu->ss); cpu->ax = (uint16_t)(cpu->bp + (off)); push16(cpu, cpu->ax)
/* les bx, ss:[bp+off] */
#define LES_LOCAL(off) { uint16_t _o = bp16(cpu, off); uint16_t _s = bp16(cpu, (off) + 2); cpu->bx = _o; cpu->es = _s; }

/* Linear 0x20ADE. */
void draw_report_year_button(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_20ADE");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x16);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_202C);

    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_10F17);        /* select_font(1) */
    pop_args(cpu, 0x2);

    /* Hotspot rectangle of this year button. */
    cpu->ax = bp16(cpu, ARG_INDEX);
    cpu->ax = flags_add16(cpu, cpu->ax, HOTSPOT_BASE);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0BACC);        /* find_object_by_id */
    pop_args(cpu, 0x2);
    set_bp16(cpu, LOCAL_RECT_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_RECT_OFF, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax | bp16(cpu, LOCAL_RECT_SEG));
    if (cc_ne(cpu)) {
        LES_LOCAL(LOCAL_RECT_OFF);
        cpu->si = mem_read16(cpu, cpu->es, cpu->bx);              /* x1 */
        cpu->di = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)); /* y1 */
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4));
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, cpu->bx));
        cpu->ax = inc16(cpu, cpu->ax);
        set_bp16(cpu, LOCAL_WIDTH, cpu->ax);
        cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6));
        cpu->ax = flags_sub16(cpu, cpu->ax, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
        cpu->ax = inc16(cpu, cpu->ax);
        set_bp16(cpu, LOCAL_HEIGHT, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, LOCAL_WIDTH));
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        cpu->ax = 0x2;
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_12D5F);    /* draw_bevel_panel(2, x1, y1, w, h) */
        pop_args(cpu, 0xA);

        /* Text: "Year %d" with year - index + 1. */
        cpu->ax = mem_read16(cpu, cpu->ds, YEAR);
        cpu->ax = flags_sub16(cpu, cpu->ax, bp16(cpu, ARG_INDEX));
        cpu->ax = inc16(cpu, cpu->ax);
        push16(cpu, cpu->ax);
        push16(cpu, cpu->ds);
        cpu->ax = FMT_YEAR;
        push16(cpu, cpu->ax);
        PUSH_LOCAL(LOCAL_TEXT);
        far_call(cpu, SEG_202C, fn_05BE8);    /* sprintf */
        pop_args(cpu, 0xA);

        /* Color: the button's color if its page bit is set, else 0xF9. */
        cpu->ax = 0x1;
        cpu->cl = bp8(cpu, ARG_INDEX);
        cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
        set_bp16(cpu, LOCAL_BIT, cpu->ax);
        cpu->bx = mem_read16(cpu, cpu->ds, REPORT_PAGE);
        cpu->bx = shl16(cpu, cpu->bx, 0x1);
        flags_logic16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PAGE_MASKS)) & cpu->ax);
        if (!cc_e(cpu)) {
            cpu->bx = bp16(cpu, ARG_INDEX);
            cpu->bx = shl16(cpu, cpu->bx, 0x1);
            cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PAGE_COLORS));
            set_bp16(cpu, LOCAL_COLOR, cpu->ax);
        } else {
            set_bp16(cpu, LOCAL_COLOR, COLOR_DISABLED);
        }

        /* Draw the text centered horizontally, 4 rows below y1. */
        cpu->al = bp8(cpu, LOCAL_COLOR);
        push16(cpu, cpu->ax);
        cpu->ax = 0x2;
        push16(cpu, cpu->ax);
        cpu->ax = cpu->di;
        cpu->ax = flags_add16(cpu, cpu->ax, 0x4);
        push16(cpu, cpu->ax);
        PUSH_LOCAL(LOCAL_TEXT);
        far_call(cpu, SEG_202C, fn_10FD9);    /* string_pixel_width */
        pop_args(cpu, 0x4);
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
        cpu->ax = sar16(cpu, cpu->ax, 0x1);
        push16(cpu, cpu->ax);
        cpu->ax = bp16(cpu, LOCAL_WIDTH);
        cpu->dx = (cpu->ax & 0x8000) ? 0xFFFF : 0x0000; /* cwd */
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->dx);
        cpu->ax = sar16(cpu, cpu->ax, 0x1);
        cpu->dx = cpu->si;
        cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
        cpu->ax = pop16(cpu);
        cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
        push16(cpu, cpu->dx);
        PUSH_LOCAL(LOCAL_TEXT);
        far_call(cpu, SEG_202C, fn_1101A);    /* draw_string */
        pop_args(cpu, 0xC);

        push16(cpu, bp16(cpu, LOCAL_HEIGHT));
        push16(cpu, bp16(cpu, LOCAL_WIDTH));
        push16(cpu, cpu->di);
        push16(cpu, cpu->si);
        far_call(cpu, SEG_202C, fn_0C33E);    /* mark_dirty_rect_both */
        pop_args(cpu, 0x8);
        cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
        push16(cpu, cpu->ax);
        far_call(cpu, SEG_202C, fn_10F17);    /* select_font(0) */
        pop_args(cpu, 0x2);
    }

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x20ADE: address shim for existing call sites. */
void fn_20ADE(CPU *cpu) { draw_report_year_button(cpu); }
