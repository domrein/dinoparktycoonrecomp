/*
 * show_picture_page.c - cleaned body of fn_275D2 (linear 0x275D2).
 *
 * Far, entry 2619:1442 One word argument: ss:[bp+6] page number. SI saved.
 * (Callers: the ages / types picture viewers, which step the page with
 * ds:[0x6BBC] - 1 and ds:[0x6BBC] + 1.)
 *
 * Shows one page of a multi-page picture file:
 *   - load_picture_slot(far ds:[0xBE46] file name, page, 0);
 *   - ds:[0x6BBC] = page (current page);
 *   - mark_all_dirty_tiles(); ds:[0xA8B8] = 1;
 *   - set_icon_state(6, page != 0): previous-page icon;
 *   - set_icon_state(7, page != ds:[0xBE56] - 1): next-page icon
 *     (ds:[0xBE56] = page count).
 *
 * The lifted body runs past its retf into the screen-enter code that the
 * lifter split out as fn_2763E; that stays only in the commented lifted
 * copy.
 *
 * The name show_picture_page is inferred from behavior. fn_275D2 is a
 * one-line shim.
 *
 * src/recomp/fn_275D2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define ARG_PAGE          0x6    /* page number to show */
#define DG_PAGE_FILE_OFF  0xBE46 /* far pointer: picture file name */
#define DG_PAGE_FILE_SEG  0xBE48
#define DG_PAGE_COUNT     0xBE56 /* word: number of pages */
#define DG_CUR_PAGE       0x6BBC /* word: current page */
#define DG_SCREEN_FLAG    0xA8B8 /* word: set to 1 on screen changes */
#define ICON_PREV_PAGE    0x6
#define ICON_NEXT_PAGE    0x7


// Old lifted code (src/recomp/gen/recomp_013.c), kept for review:
//
// void fn_275D2(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_275D2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_275D2_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_275D2_000012:;
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE48)); /* push word ds:[0xBE48] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE46)); /* push word ds:[0xBE46] */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x6BBC, (uint16_t)(cpu->si)); /* mov word ds:[0x6BBC], si */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2EF(cpu);                           /* call 0B29:105F */
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
//     if (cc_ne(cpu)) goto L_fn_275D2_00003D;  /* jne 0x003D */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_275D2_000040;                  /* jmp 0x0040 */
// L_fn_275D2_00003D:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_275D2_000040:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE56)); /* mov ax, word ds:[0xBE56] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     if (cc_ne(cpu)) goto L_fn_275D2_000059;  /* jne 0x0059 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     goto L_fn_275D2_00005C;                  /* jmp 0x005C */
// L_fn_275D2_000059:;
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
// L_fn_275D2_00005C:;
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_275D2_000077;   /* ja 0x0077 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_275D2_000077:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x6);               /* mov ax, 0x6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BF31(cpu);                           /* call 0B29:0CA1 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBE48, (uint16_t)(cpu->ds)); /* mov word ds:[0xBE48], ds */
//     mem_write16(cpu, cpu->ds, 0xBE46, (uint16_t)(0x6BD1)); /* mov word ds:[0xBE46], 0x6BD1 */
//     mem_write16(cpu, cpu->ds, 0xBE56, (uint16_t)(0x4)); /* mov word ds:[0xBE56], 0x4 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F5C8(cpu);                           /* call 0F0B:0518 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_2619);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_275D2(cpu);                           /* call 0x0000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void show_picture_page(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_275D2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_PAGE);           /* mov si, word ss:[bp+0x6] */
    stack_check(cpu, SEG_2619);

    /* Load page SI of the picture file named by far ds:[0xBE46] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_PAGE_FILE_SEG)); /* push word ds:[0xBE48] */
    push16(cpu, mem_read16(cpu, cpu->ds, DG_PAGE_FILE_OFF)); /* push word ds:[0xBE46] */
    far_call(cpu, SEG_2619, fn_0F033);        /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    mem_write16(cpu, cpu->ds, DG_CUR_PAGE, (uint16_t)(cpu->si)); /* mov word ds:[0x6BBC], si */
    far_call(cpu, SEG_2619, fn_0C2EF);        /* call 0B29:105F */
    mem_write16(cpu, cpu->ds, DG_SCREEN_FLAG, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */

    /* Icon 6 (previous page): enabled unless this is page 0 */
    { uint16_t _r = cpu->si | cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* or si, si */
    if (cc_ne(cpu))                          /* jne 0x003D */
        cpu->ax = (uint16_t)(0x1);           /* mov ax, 0x1 */
    else {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    }
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(ICON_PREV_PAGE);    /* mov ax, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2619, fn_0BF31);        /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */

    /* Icon 7 (next page): enabled unless this is the last page (count - 1) */
    cpu->ax = mem_read16(cpu, cpu->ds, DG_PAGE_COUNT); /* mov ax, word ds:[0xBE56] */
    cpu->ax = dec16(cpu, cpu->ax);           /* dec ax */
    flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
    if (cc_ne(cpu))                          /* jne 0x0059 */
        cpu->ax = (uint16_t)(0x1);           /* mov ax, 0x1 */
    else {
        { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    }
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(ICON_NEXT_PAGE);    /* mov ax, 0x7 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_2619, fn_0BF31);        /* call 0B29:0CA1 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_275D2(CPU *cpu) { show_picture_page(cpu); }
