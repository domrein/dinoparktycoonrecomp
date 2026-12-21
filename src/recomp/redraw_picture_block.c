/*
 * redraw_picture_block.c - cleaned body of fn_262B0 (linear 0x262B0).
 *
 * Far, entry 234B:2F20 (called with push cs / near calls from segment
 * 2619). No arguments, no frame. Stack check.
 *
 * Uses the picture request block ds:0xBE46..0xBE58:
 *   fill_rect_on_page(2, [0xBE54], [0xBE52], [0xBE50], [0xBE4E],
 *                    byte [0xBE4A])
 *   draw_library_picture(far [0xBE46], [0xBE4C] + [0xBE58], [0xBE54],
 *                        [0xBE52])
 *   mark_dirty_rect_both([0xBE54], [0xBE52], [0xBE50], [0xBE4E])
 *   ds:[0xA8B8] = 1
 * Called from start_picture_screen, enter_text_screen and fn_261C0.
 *
 * The name redraw_picture_block is inferred from behavior. fn_262B0 is
 * a one-line shim.
 *
 * src/recomp/fn_262B0_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define REQ_FILE_OFF     0xBE46  /* far library file name */
#define REQ_FILE_SEG     0xBE48
#define REQ_COLOUR       0xBE4A  /* byte */
#define REQ_PICTURE      0xBE4C
#define REQ_Y2           0xBE4E
#define REQ_X2           0xBE50
#define REQ_Y            0xBE52
#define REQ_X            0xBE54
#define REQ_PICTURE_ADD  0xBE58
#define REDRAW_FLAG      0xA8B8


// Old lifted code (src/recomp/gen/recomp_012.c), kept for review:
//
// void fn_262B0(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_262B0");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_262B0_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_262B0_00000B:;
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0xBE4A)); /* mov al, byte ds:[0xBE4A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
//     cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0FA1E(cpu);                           /* call 0F0B:096E */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE4C)); /* mov ax, word ds:[0xBE4C] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBE58))); /* add ax, word ds:[0xBE58] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE48)); /* push word ds:[0xBE48] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE46)); /* push word ds:[0xBE46] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0EC68(cpu);                           /* call 0D88:13E8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE4E)); /* push word ds:[0xBE4E] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE50)); /* push word ds:[0xBE50] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE52)); /* push word ds:[0xBE52] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBE54)); /* push word ds:[0xBE54] */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void redraw_picture_block(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_262B0");
    stack_check(cpu, SEG_234B);

    /* fill_rect_on_page(2, x, y, x2, y2, colour): clear the request
     * rectangle on page 2 with colour byte ds:[0xBE4A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, REQ_COLOUR)); /* mov al, byte ds:[0xBE4A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_Y2)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_X2)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_Y)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_X)); /* push word ds:[0xBE54] */
    cpu->al = (uint8_t)(0x2);                /* mov al, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_234B, fn_0FA1E);        /* call 0F0B:096E */
    pop_args(cpu, 0xC);                      /* add sp, 0xC */

    /* draw_library_picture(file, picture ds:[0xBE4C] + ds:[0xBE58], x, y) */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_Y)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_X)); /* push word ds:[0xBE54] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, REQ_PICTURE)); /* mov ax, word ds:[0xBE4C] */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, REQ_PICTURE_ADD))); /* add ax, word ds:[0xBE58] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_FILE_SEG)); /* push word ds:[0xBE48] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_FILE_OFF)); /* push word ds:[0xBE46] */
    far_call(cpu, SEG_234B, fn_0EC68);        /* call 0D88:13E8 */
    pop_args(cpu, 0xA);                      /* add sp, 0xA */

    /* mark_dirty_rect_both(x, y, x2, y2) */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_Y2)); /* push word ds:[0xBE4E] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_X2)); /* push word ds:[0xBE50] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_Y)); /* push word ds:[0xBE52] */
    push16(cpu, mem_read16(cpu, cpu->ds, REQ_X)); /* push word ds:[0xBE54] */
    far_call(cpu, SEG_234B, fn_0C33E);        /* call 0B29:10AE */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */

    mem_write16(cpu, cpu->ds, REDRAW_FLAG, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    far_return(cpu);                         /* retf */
}

void fn_262B0(CPU *cpu) { redraw_picture_block(cpu); }
