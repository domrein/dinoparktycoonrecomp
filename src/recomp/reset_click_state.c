/*
 * reset_click_state.c - cleaned body of fn_1C27D (linear 0x1C27D).
 *
 * Far, entry 1B5D:0CAD. No arguments, no frame. Stack check.
 *
 * Clears the far pointer ds:[0x5913]:[0x5915] (the object under the mouse
 * when pressed, used by park_frame), the button-held flag ds:[0x5917] and
 * ds:[0x5919], then calls fn_07A6D, which clears the mouse button state
 * (ds:[0x9AAF], ds:[0x9AB1], ds:[0x9C], ds:[0x9ABB], ds:[0x9ABD] = 0xFFFF).
 * Called when leaving the auction (auction_bid_step tail, fn_28063).
 *
 * The name reset_click_state is inferred from behavior. fn_1C27D is a one-line
 * shim.
 *
 * src/recomp/fn_1C27D_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define DG_PRESSED_OBJ_OFF    0x5913  /* far pointer to the pressed object: offset */
#define DG_PRESSED_OBJ_SEG    0x5915  /* far pointer to the pressed object: segment */
#define DG_BUTTON_HELD        0x5917  /* mouse button held flag */
#define DG_PRESSED_OBJ_FIELD8 0x5919  /* +8 word of the pressed object */


// Old lifted code (src/recomp/gen/recomp_011.c), kept for review:
//
// void fn_1C27D(CPU *cpu)
// {
//     cpu->cs = SEG_1B5D;
//     RECOMP_ENTER("fn_1C27D");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_1C27D_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_1C27D_00000B:;
//     mem_write16(cpu, cpu->ds, 0x5919, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5917, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5915, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x5913, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */
//     push16(cpu, SEG_1B5D); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07A6D(cpu);                           /* call 0693:113D */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void reset_click_state(CPU *cpu)
{
    cpu->cs = SEG_1B5D;
    RECOMP_ENTER("fn_1C27D");
    stack_check(cpu, SEG_1B5D);

    /* Clear the pressed-object pointer ds:[0x5913]:[0x5915], the button-held
     * flag ds:[0x5917] and ds:[0x5919] */
    mem_write16(cpu, cpu->ds, DG_PRESSED_OBJ_FIELD8, (uint16_t)(0x0)); /* mov word ds:[0x5919], 0x0 */
    mem_write16(cpu, cpu->ds, DG_BUTTON_HELD, (uint16_t)(0x0)); /* mov word ds:[0x5917], 0x0 */
    mem_write16(cpu, cpu->ds, DG_PRESSED_OBJ_SEG, (uint16_t)(0x0)); /* mov word ds:[0x5915], 0x0 */
    mem_write16(cpu, cpu->ds, DG_PRESSED_OBJ_OFF, (uint16_t)(0x0)); /* mov word ds:[0x5913], 0x0 */

    /* Reset the mouse button state */
    far_call(cpu, SEG_1B5D, fn_07A6D);        /* call 0693:113D */
    far_return(cpu);                         /* retf */
}

void fn_1C27D(CPU *cpu) { reset_click_state(cpu); }
