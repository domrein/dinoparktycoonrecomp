/*
 * draw_pen_selection_marker.c - cleaned body of fn_21CAC (linear 0x21CAC, 202C:19EC).
 *
 * Far, near-called. One word argument ss:[bp+6]: pen index. Frame of 6 bytes:
 * shape [bp-0x6], width [bp-0x2], height [bp-0x4]. SI and DI saved. Stack check.
 * Called from office_screen_handler (fn_2220C) for each pen whose record
 * +0x10 is set, and twice from office_report_handler (fn_22A6D) when a pen
 * selection is toggled (controls 0x12C..0x135).
 *
 *   push_font(ds:[0x9AAB])
 *   shape = ds:0xB92E[index * 0x14] + 0x4B
 *   y = 0x2D - byte es:[font+0x75A] + index * 0xC
 *   width = word es:[font+0x76C]; height = byte es:[font+0x76E]
 *     (the font pointer DG_FONT ds:[0x97F9] is re-read after push_font)
 *   fill_rect_on_page(2, 0x24F, y, width, height, 0x9F)  (AL = 2, AH 0)
 *   draw_shape_clipped(shape, 2, 0x24F, y, 0)
 *   pop_font()
 *   mark_dirty_rect_both(0x24F, y, width, height)
 *
 * 0x24F is a world x, kept as in the image.
 *
 * The name draw_pen_selection_marker is inferred from behavior. fn_21CAC is a one-line shim.
 *
 * src/recomp/fn_21CAC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_21CAC(CPU *cpu)
// {
//     cpu->cs = SEG_202C;
//     RECOMP_ENTER("fn_21CAC");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x6)); /* sub sp, 0x6 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_21CAC_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_21CAC_000016:;
//     push16(cpu, mem_read16(cpu, cpu->ds, 0x9AAB)); /* push word ds:[0x9AAB] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC3F(cpu);                           /* call 0D88:03BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->dx = (uint16_t)(0x14);              /* mov dx, 0x14 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x46D2))); /* mov ax, word ds:[bx+-0x46D2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x4B)); /* add ax, 0x4B */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x97F9); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x97F9 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x97F9] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x75A))); /* mov al, byte es:[bx+0x75A] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->dx = (uint16_t)(0x2D);              /* mov dx, 0x2D */
//     cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, cpu->ax)); /* sub dx, ax */
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->bx = (uint16_t)(0xC);               /* mov bx, 0xC */
//     push16(cpu, cpu->dx);                    /* push dx */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->bx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul bx */
//     cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, cpu->ax)); /* add dx, ax */
//     cpu->si = (uint16_t)(cpu->dx);           /* mov si, dx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov bx, word ds:[0x97F9] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C))); /* mov ax, word es:[bx+0x76C] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76E))); /* mov al, byte es:[bx+0x76E] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->al = (uint8_t)(0x9F);               /* mov al, 0x9F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->dx);                    /* push dx */
//     cpu->ax = (uint16_t)(0x24F);             /* mov ax, 0x24F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x24F);             /* mov ax, 0x24F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6))); /* push word ss:[bp+-0x6] */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0DC76(cpu);                           /* call 0D88:03F6 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(0x24F);             /* mov ax, 0x24F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_INDEX    0x6
#define L_HEIGHT     (-0x4)
#define L_WIDTH      (-0x2)
#define L_SHAPE      (-0x6)
#define FONT_ID      0x9AAB
#define FONT_PTR     0x97F9
#define PEN_TABLE    (-0x46D2)  /* ds:0xB92E, stride 0x14 */

/* Linear 0x21CAC. */
void draw_pen_selection_marker(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_21CAC");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x6);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    cpu->di = bp16(cpu, ARG_INDEX);
    stack_check(cpu, SEG_202C);

    push16(cpu, mem_read16(cpu, cpu->ds, FONT_ID));
    far_call(cpu, SEG_202C, fn_0DC3F);        /* push_font */
    pop_args(cpu, 0x2);
    cpu->ax = cpu->di;
    cpu->dx = 0x14;
    imul16(cpu, cpu->dx);
    cpu->bx = cpu->ax;
    cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + PEN_TABLE));
    cpu->ax = flags_add16(cpu, cpu->ax, 0x4B);
    set_bp16(cpu, L_SHAPE, cpu->ax);

    {
        uint16_t _o = mem_read16(cpu, cpu->ds, FONT_PTR);
        uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(FONT_PTR + 2));
        cpu->bx = _o;
        cpu->es = _s;
    }
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x75A));
    cpu->ah = 0x0;
    cpu->dx = 0x2D;
    cpu->dx = flags_sub16(cpu, cpu->dx, cpu->ax);
    cpu->ax = cpu->di;
    cpu->bx = 0xC;
    push16(cpu, cpu->dx);
    imul16(cpu, cpu->bx);
    cpu->dx = pop16(cpu);
    cpu->dx = flags_add16(cpu, cpu->dx, cpu->ax);
    cpu->si = cpu->dx;
    cpu->bx = mem_read16(cpu, cpu->ds, FONT_PTR);
    cpu->ax = mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76C));
    set_bp16(cpu, L_WIDTH, cpu->ax);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x76E));
    cpu->ah = 0x0;
    set_bp16(cpu, L_HEIGHT, cpu->ax);

    cpu->al = 0x9F;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, L_HEIGHT));
    push16(cpu, bp16(cpu, L_WIDTH));
    push16(cpu, cpu->dx);
    cpu->ax = 0x24F;
    push16(cpu, cpu->ax);
    cpu->al = 0x2;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0FA1E);        /* fill_rect_on_page */
    pop_args(cpu, 0xC);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->si);
    cpu->ax = 0x24F;
    push16(cpu, cpu->ax);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, L_SHAPE));
    far_call(cpu, SEG_202C, fn_10224);        /* draw_shape_clipped */
    pop_args(cpu, 0xA);
    far_call(cpu, SEG_202C, fn_0DC76);        /* pop_font */
    push16(cpu, bp16(cpu, L_HEIGHT));
    push16(cpu, bp16(cpu, L_WIDTH));
    push16(cpu, cpu->si);
    cpu->ax = 0x24F;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_202C, fn_0C33E);        /* mark_dirty_rect_both */
    pop_args(cpu, 0x8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x21CAC: address shim for existing call sites. */
void fn_21CAC(CPU *cpu) { draw_pen_selection_marker(cpu); }
