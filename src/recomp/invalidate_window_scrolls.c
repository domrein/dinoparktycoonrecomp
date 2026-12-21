/*
 * invalidate_window_scrolls.c - cleaned body of fn_0C1E1 (linear 0x0C1E1).
 *
 * Far, entry 0B29:0F51. No arguments, no frame. Stack check.
 *
 * Sets both words of ds:[0x3D13] (the scroll each Mode X window was last
 * drawn at, see refresh_back_window) to 0xFFFF, so the next refresh sees a
 * difference from DG_SCROLL and redraws the whole window. The port does the
 * same when the window size changes (runtime16.c). Called when entering
 * screens such as the land, office, dinomart and pens screens.
 *
 * The name invalidate_window_scrolls is inferred from behavior. fn_0C1E1 is a one-line
 * shim.
 *
 * src/recomp/fn_0C1E1_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_WINDOW_SCROLL 0x3D13   /* word[2]: scroll each window was drawn at */


// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0C1E1(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0C1E1");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0C1E1_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0C1E1_00000B:;
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0x3D15, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
//     mem_write16(cpu, cpu->ds, 0x3D13, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void invalidate_window_scrolls(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C1E1");
    stack_check(cpu, SEG_0B29);

    /* Both windows' cached scroll positions become 0xFFFF (never equal to
     * DG_SCROLL), so the next refresh redraws them */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    mem_write16(cpu, cpu->ds, DG_WINDOW_SCROLL + 2, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D15], ax */
    mem_write16(cpu, cpu->ds, DG_WINDOW_SCROLL, (uint16_t)(cpu->ax)); /* mov word ds:[0x3D13], ax */
    far_return(cpu);                         /* retf */
}

void fn_0C1E1(CPU *cpu) { invalidate_window_scrolls(cpu); }
