/*
 * mark_auction_species_removed.c - cleaned body of fn_27C6A (linear 0x27C6A, 27B0:016A).
 *
 * Far, one word argument ss:[bp+6] (species). BP and SI saved. Stack check.
 * Called far from end_quarter (fn_2D817) for each pen put up for auction
 * whose species is not -1.
 *
 *   byte ds:[0xBF10 + species] = 1
 *
 * The name mark_auction_species_removed is inferred from behavior (the
 * flags are cleared by clear_auction_removed_flags, fn_27B4F).
 * fn_27C6A is a one-line shim.
 *
 * src/recomp/fn_27C6A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27C6A(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27C6A");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27C6A_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27C6A_000012:;
//     mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si - 0x40F0), (uint8_t)(0x1)); /* mov byte ds:[si+-0x40F0], 0x1 */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SPECIES    0x6
#define REMOVED_FLAGS  0xBF10  /* byte[species] "removed" flags */

/* Linear 0x27C6A. */
void mark_auction_species_removed(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27C6A");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = bp16(cpu, ARG_SPECIES);
    stack_check(cpu, SEG_27B0);
    mem_write8(cpu, cpu->ds, (uint16_t)(cpu->si + REMOVED_FLAGS), 0x1); /* mov byte ds:[si-0x40F0], 0x1 */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);
}

/* 0x27C6A: address shim for existing call sites. */
void fn_27C6A(CPU *cpu) { mark_auction_species_removed(cpu); }
