/*
 * compact_heap_far.c - cleaned body of fn_2F0C3 (linear 0x2F0C3).
 *
 * Far (retf), entry 2EE1:02B3. No arguments, no frame. ES, SI and DI saved.
 * No stack check. Called by load_view_level (fn_0D885).
 *
 * Far wrapper around the near compact_heap (fn_2F0CD).
 *
 * The name compact_heap_far is inferred from behavior.
 *
 * fn_2F0C3 is a one-line shim.
 *
 * src/recomp/fn_2F0C3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"


// Old lifted code (src/recomp/gen/recomp_014.c), kept for review:
//
// void fn_2F0C3(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2F0C3");
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_2F0CD(cpu);                           /* call 0x000A */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
void compact_heap_far(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F0C3");
    push16(cpu, cpu->es);                    /* push es */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    near_call(cpu, fn_2F0CD);                 /* call 0x000A compact_heap */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->es = pop16(cpu);                    /* pop es */
    far_return(cpu);                         /* retf */
}

/* 0x2F0C3: address shim for existing call sites. */
void fn_2F0C3(CPU *cpu) { compact_heap_far(cpu); }
