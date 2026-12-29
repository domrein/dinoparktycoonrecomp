/*
 * species_pool_count.c - cleaned body of fn_2D808 (linear 0x2D808).
 *
 * Far (retf), entry 28FF:4818. No arguments, no frame. Stack check.
 * Called by setup_auction_scene (fn_2873B): if the count != 0 and the picked
 * species is in range, the auction is set up.
 *
 * AX = ds:[0x6FDC], the number of species in the pool.
 *
 * The name species_pool_count is inferred from behavior.
 *
 * fn_2D808 is a one-line shim.
 *
 * src/recomp/fn_2D808_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define POOL_COUNT 0x6FDC   /* number of species in the pool ds:0xBF65 */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D808(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D808");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D808_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D808_00000B:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov ax, word ds:[0x6FDC] */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void species_pool_count(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D808");
    stack_check(cpu, SEG_28FF);
    cpu->ax = mem_read16(cpu, cpu->ds, POOL_COUNT); /* mov ax, word ds:[0x6FDC] */
    far_return(cpu);                         /* retf */
}

/* 0x2D808: address shim for existing call sites. */
void fn_2D808(CPU *cpu) { species_pool_count(cpu); }
