/*
 * evol_screen_enter_hook.c - cleaned body of fn_2742F (linear 0x2742F, 2742:000F).
 *
 * Far, no arguments, no frame. Stack check.
 * Screen enter hook installed as ds:[0x97EF] = 2742:000F by enter_evol_screen
 * (fn_274F1). The lifted body of run_picker_screen (fn_271F1) runs past its
 * retf into this entry, so its labels carry the name fn_271F1.
 *
 *   ds:[0xA8B8] = 1
 *   ds:[0x3C58] = ds:[0x3DEE] = 0 (scroll)
 *   returns 0
 *
 * The lifted body sets cpu->cs = SEG_2619 although the entry is in segment
 * 2742; kept as lifted (cs is only pushed as the stack check's return segment).
 *
 * The name evol_screen_enter_hook is inferred from behavior. fn_2742F is a one-line shim.
 *
 * src/recomp/fn_2742F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2742F(CPU *cpu)
// {
//     cpu->cs = SEG_2619;
//     RECOMP_ENTER("fn_2742F");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_271F1_000249;   /* ja 0x0249 */
//     push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_271F1_000249:;
//     mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     mem_write16(cpu, cpu->ds, 0x3C58, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C58], ax */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(cpu->ax)); /* mov word ds:[0x3DEE], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define PAGE_DIRTY 0xA8B8
#define SCROLL_X   0x3C58
#define DG_SCROLL  0x3DEE

/* Linear 0x2742F. */
void evol_screen_enter_hook(CPU *cpu)
{
    cpu->cs = SEG_2619;                       /* as lifted (the entry is 2742:000F) */
    RECOMP_ENTER("fn_2742F");
    stack_check(cpu, SEG_2619);
    mem_write16(cpu, cpu->ds, PAGE_DIRTY, 0x1); /* mov word ds:[0xA8B8], 0x1 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    mem_write16(cpu, cpu->ds, SCROLL_X, cpu->ax);      /* mov word ds:[0x3C58], ax */
    mem_write16(cpu, cpu->ds, DG_SCROLL, cpu->ax);     /* mov word ds:[0x3DEE], ax */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    far_return(cpu);
}

/* 0x2742F: address shim for existing call sites. */
void fn_2742F(CPU *cpu) { evol_screen_enter_hook(cpu); }
