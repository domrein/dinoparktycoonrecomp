/*
 * draw_types_page.c - cleaned body of fn_27925 (linear 0x27925).
 *
 * Near call (push cs / call), entry 2619:1810. No arguments, no frame.
 * Stack check. Called by fn_2769D, fn_2796E and fn_279A7 (the types screen
 * button handler, which moves ds:[0x6BBC] to the previous/next page).
 *
 *   - fill_rect_on_page(2, 9, 0x31, 0x12D, 0x78, 0): clear the picture area;
 *   - draw_library_picture(ds:0x6BED "whatare.pic", ds:[0x6BBC] + 1, 9, 0x31);
 *   - mark_all_dirty_tiles().
 *
 * The lifted body runs past its retf into fn_2796E; that stays only in the
 * commented lifted copy.
 *
 * The name draw_types_page is inferred from behavior. fn_27925 is a one-line
 * shim.
 *
 * src/recomp/fn_27925_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_TYPES_PAGE   0x6BBC  /* current whatare.pic page, 0-based */
#define TYPES_PIC_NAME  0x6BED  /* ds: "whatare.pic" */
#define PAGE_2          0x2
#define AREA_X          0x9
#define AREA_Y          0x31
#define AREA_WIDTH      0x12D
#define AREA_HEIGHT     0x78


// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_27925(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_27925");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27925_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27925_00000B:;
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x12D);             /* mov ax, 0x12D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     cpu->ax = (uint16_t)(0x31);              /* mov ax, 0x31 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6BBC)); /* mov ax, word ds:[0x6BBC] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BED);            /* mov ax, 0x6BED */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27925_000054;   /* ja 0x0054 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27925_000054:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(0x0)); /* mov word ds:[0x6BBC], 0x0 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_27925(cpu);                           /* call 0x0000 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void draw_types_page(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_27925");
    stack_check(cpu, SEG_2619);

    /* Clear the picture area on page 2: (9, 0x31) size 0x12D x 0x78, colour 0 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(AREA_HEIGHT);       /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(AREA_WIDTH);        /* mov ax, 0x12D */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(AREA_Y);            /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(AREA_X);            /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(PAGE_2);             /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2619, fill_rect_on_page); /* call 0F0B:096E */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* Draw picture ds:[0x6BBC] + 1 of "whatare.pic" at (9, 0x31) */
    cpu->ax = (uint16_t)(AREA_Y);            /* mov ax, 0x31 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(AREA_X);            /* mov ax, 0x9 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, DG_TYPES_PAGE)); /* mov ax, word ds:[0x6BBC] */
    cpu->ax = inc16(cpu, cpu->ax);           /* inc ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(TYPES_PIC_NAME);    /* mov ax, 0x6BED */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2619, draw_library_picture); /* call 0D88:13E8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    far_call(cpu, SEG_2619, mark_all_dirty_tiles); /* call 0B29:105F */
    far_return(cpu);                         /* retf */
}

void fn_27925(CPU *cpu) { draw_types_page(cpu); }
