/*
 * reset_auction_state.c - cleaned body of fn_27B0F (linear 0x27B0F, 27B0:000F).
 *
 * Far (also reached by near calls that push cs first), no arguments, no frame.
 * Stack check. Called from run_auction_scene (fn_28DF1, near call) when the
 * auction ends with byte ds:[0x3E02] == 1, and from end_quarter (fn_2D817)
 * when the report flags have bit 1 and there are young pens.
 *
 *   ds:[0x6BFA] = -1   (current bidder, inferred)
 *   ds:[0xBF30] = 1
 *   ds:[0x6C42] = -1   (previous bidder, inferred)
 *   ds:[0xBF32] = 0
 *   ds:[0x6BFE] = -1   (selection, inferred)
 *
 * The name reset_auction_state is inferred from behavior. fn_27B0F is a one-line shim.
 *
 * src/recomp/fn_27B0F_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_27B0F(CPU *cpu)
// {
//     cpu->cs = SEG_27B0;
//     RECOMP_ENTER("fn_27B0F");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_27B0F_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_27B0); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_27B0F_00000B:;
//     mem_write16(cpu, cpu->ds, 0x6BFA, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFA], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF30, (uint16_t)(0x1)); /* mov word ds:[0xBF30], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x6C42, (uint16_t)(0xFFFF)); /* mov word ds:[0x6C42], 0xFFFF */
//     mem_write16(cpu, cpu->ds, 0xBF32, (uint16_t)(0x0)); /* mov word ds:[0xBF32], 0x0 */
//     mem_write16(cpu, cpu->ds, 0x6BFE, (uint16_t)(0xFFFF)); /* mov word ds:[0x6BFE], 0xFFFF */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define BIDDER        0x6BFA  /* current bidder, -1 = none (inferred) */
#define BID_FLAG_BF30 0xBF30
#define PREV_BIDDER   0x6C42  /* previous bidder (inferred) */
#define BID_FLAG_BF32 0xBF32
#define SELECTION     0x6BFE  /* selection, -1 = none (inferred) */

/* Linear 0x27B0F. */
void reset_auction_state(CPU *cpu)
{
    cpu->cs = SEG_27B0;
    RECOMP_ENTER("fn_27B0F");
    stack_check(cpu, SEG_27B0);
    mem_write16(cpu, cpu->ds, BIDDER, 0xFFFF);        /* mov word ds:[0x6BFA], 0xFFFF */
    mem_write16(cpu, cpu->ds, BID_FLAG_BF30, 0x1);     /* mov word ds:[0xBF30], 0x1 */
    mem_write16(cpu, cpu->ds, PREV_BIDDER, 0xFFFF);    /* mov word ds:[0x6C42], 0xFFFF */
    mem_write16(cpu, cpu->ds, BID_FLAG_BF32, 0x0);     /* mov word ds:[0xBF32], 0x0 */
    mem_write16(cpu, cpu->ds, SELECTION, 0xFFFF);      /* mov word ds:[0x6BFE], 0xFFFF */
    far_return(cpu);
}

/* 0x27B0F: address shim for existing call sites. */
void fn_27B0F(CPU *cpu) { reset_auction_state(cpu); }
