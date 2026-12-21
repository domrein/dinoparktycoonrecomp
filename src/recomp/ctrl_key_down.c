/*
 * ctrl_key_down.c - cleaned body of fn_0B4CC (linear 0x0B4CC).
 *
 * Far, entry 0B29:023C. No arguments, no frame. Stack check.
 *
 * AX = fn_02353(2) & 4. fn_02353(2) is INT 16h AH=02h, the keyboard shift
 * flags, whose bit 2 (0x4) is Ctrl: AX = 4 when Ctrl is held, else 0.
 * Called from park_tick_and_click.
 *
 * The name ctrl_key_down is inferred from behavior. fn_0B4CC is a one-line
 * shim.
 *
 * src/recomp/fn_0B4CC_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define BIOS_GET_SHIFT_FLAGS 0x2   /* INT 16h AH=02h */
#define KBD_CTRL_FLAG        0x4   /* shift flags bit 2: Ctrl */


// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B4CC(CPU *cpu)
// {
//     cpu->cs = SEG_0B29;
//     RECOMP_ENTER("fn_0B4CC");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0B4CC_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0B4CC_00000B:;
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_02353(cpu);                           /* call 0000:2353 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax & 0x4; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* and ax, 0x4 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void ctrl_key_down(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B4CC");
    stack_check(cpu, SEG_0B29);

    /* AX = keyboard shift flags (INT 16h AH=02h via fn_02353(2)) */
    cpu->ax = (uint16_t)(BIOS_GET_SHIFT_FLAGS); /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_0B29, fn_02353);        /* call 0000:2353 */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */

    /* Keep only the Ctrl bit: AX = 4 if Ctrl is held, else 0 */
    cpu->ax = and16(cpu, cpu->ax, KBD_CTRL_FLAG); /* and ax, 0x4 */
    far_return(cpu);                         /* retf */
}

void fn_0B4CC(CPU *cpu) { ctrl_key_down(cpu); }
