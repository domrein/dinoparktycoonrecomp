/*
 * enter_credits_screen.c - cleaned body of fn_193A8 (linear 0x193A8, 17E5:1558).
 *
 * Far, no arguments, no frame. Stack check. Screen enter hook installed as
 * ds:[0x97EF] = 17E5:1558 by the exit sequence fn_19509 (state 0x13), and
 * also stored by the credits setup that follows step_credits_slide.
 *
 * Resets the credits/intro counters:
 *   ds:[0xBB1A] = 0xFFFF, ds:[0xBB42] = 5, ds:[0xBE58] = 0 (slide index),
 *   ds:[0xBA90] = 0 (slide countdown). AX = 0.
 *
 * The lifter left this entry after the retf of fn_19224, so its body is
 * also the unreachable tail of fn_19224 (and of fn_19158). It has its own
 * dispatch entry here.
 *
 * The name enter_credits_screen is inferred from behavior. fn_193A8 is a
 * one-line shim.
 *
 * src/recomp/fn_193A8_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


/* Lifted body from src/recomp/gen/recomp_010.c (verbatim): */
// void fn_193A8(CPU *cpu)
// {
//     cpu->cs = SEG_17E5;
//     RECOMP_ENTER("fn_193A8");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_19224_00018F;   /* ja 0x018F */
//     push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_19224_00018F:;
//     mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x5)); /* mov word ds:[0xBB42], 0x5 */
//     mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
//     mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Linear 0x193A8. */
void enter_credits_screen(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_193A8");
    stack_check(cpu, SEG_17E5);

    mem_write16(cpu, cpu->ds, 0xBB1A, 0xFFFF);
    mem_write16(cpu, cpu->ds, 0xBB42, 0x5);
    mem_write16(cpu, cpu->ds, 0xBE58, 0x0);     /* slide index */
    mem_write16(cpu, cpu->ds, 0xBA90, 0x0);     /* slide countdown */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);  /* xor ax, ax */
    far_return(cpu);
}

/* 0x193A8: address shim for existing call sites. */
void fn_193A8(CPU *cpu) { enter_credits_screen(cpu); }
