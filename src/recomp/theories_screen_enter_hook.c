/*
 * theories_screen_enter_hook.c - cleaned body of fn_266F3 (linear 0x266F3, 2619:0563).
 *
 * Far, no arguments, no frame. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 2619:0563 by
 * enter_theories_screen (fn_26E05) and draw_text_lines_panel's screen setup.
 * The lifter left it after a retf, so the far call missed; its labels carry
 * the name fn_26544.
 *
 *   ds:[0xA8B8] = 1
 *   returns 0
 *
 * The name theories_screen_enter_hook is inferred from behavior. fn_266F3 is a one-line shim.
 *
 * src/recomp/fn_266F3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_266F3(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_266F3");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_26544_0001BA:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PAGE_DIRTY 0xA8B8

/* Linear 0x266F3. */
void theories_screen_enter_hook(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_266F3");
    stack_check(cpu, SEG_2619);
    mem_write16(cpu, cpu->ds, PAGE_DIRTY, 0x1); /* mov word ds:[0xA8B8], 0x1 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    far_return(cpu);
}

/* 0x266F3: address shim for existing call sites. */
void fn_266F3(CPU *cpu) { theories_screen_enter_hook(cpu); }
