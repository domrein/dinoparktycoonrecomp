/*
 * clear_species_pool.c - cleaned body of fn_2D760 (linear 0x2D760).
 *
 * Far (retf), entry 28FF:4770. No arguments, no frame. Stack check.
 * Called twice by setup_auction_scene (fn_2873B).
 *
 * ds:[0x6FDC] = 0: empties the species pool used by the auction setup.
 *
 * The name clear_species_pool is inferred from behavior.
 *
 * fn_2D760 is a one-line shim.
 *
 * src/recomp/fn_2D760_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

#define POOL_COUNT 0x6FDC   /* number of species in the pool ds:0xBF65 */

// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2D760(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2D760");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2D760_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2D760_00000B:;
//     mem_write16(cpu, cpu->ds, 0x6FDC, (uint16_t)(0x0)); /* mov word ds:[0x6FDC], 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void clear_species_pool(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D760");
    stack_check(cpu, SEG_28FF);
    mem_write16(cpu, cpu->ds, POOL_COUNT, 0x0); /* mov word ds:[0x6FDC], 0x0 */
    far_return(cpu);                         /* retf */
}

/* 0x2D760: address shim for existing call sites. */
void fn_2D760(CPU *cpu) { clear_species_pool(cpu); }
