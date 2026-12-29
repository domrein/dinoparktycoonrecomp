/*
 * clear_auction_removed_flags.c - cleaned body of fn_27B4F (linear 0x27B4F, 27B0:004F).
 *
 * Far (also reached by near calls that push cs first), no arguments, no frame.
 * Stack check. Called from auction_removed_proceeds (fn_27B6F, near call)
 * after it sums the removed species, and from end_quarter (fn_2D817) after
 * the dinos put up for auction are removed.
 *
 *   fn_05000(ds:0xBF10, 0, 0x14): zero the 0x14 bytes of removed-species flags
 *
 * The name clear_auction_removed_flags is inferred from behavior. fn_27B4F is a one-line shim.
 *
 * src/recomp/fn_27B4F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27B4F(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27B4F");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27B4F_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27B4F_00000B:;
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF10);            /* mov ax, 0xBF10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define REMOVED_FLAGS 0xBF10  /* byte[species] "removed" flags */

/* Linear 0x27B4F. */
void clear_auction_removed_flags(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B4F");
    stack_check(cpu, SEG_27B0);
    cpu->ax = 0x14;
    push16(cpu, cpu->ax);                    /* count 0x14 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);                    /* value 0 */
    push16(cpu, cpu->ds);
    cpu->ax = REMOVED_FLAGS;
    push16(cpu, cpu->ax);                    /* ds:0xBF10 */
    far_call(cpu, SEG_27B0, fn_05000);        /* memset */
    pop_args(cpu, 0x8);
    far_return(cpu);
}

/* 0x27B4F: address shim for existing call sites. */
void fn_27B4F(CPU *cpu) { clear_auction_removed_flags(cpu); }
