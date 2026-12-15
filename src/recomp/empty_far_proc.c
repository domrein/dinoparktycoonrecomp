/*
 * empty_far_proc.c - cleaned body of fn_0016A (linear 0x0016A).
 *
 * Far. The whole routine is one retf at 0000:016A. Its one direct caller
 * (fn_015AD, recomp_001.c) reaches it with push cs / call 0xEBBD, a far
 * call by hand, and goes straight on to cmp word ss:[bp+0x6], 0, so it reads
 * nothing back. The dispatch table keeps the 0x0016A entry.
 *
 * Behavior: SP += 4. A real return address is dispatched; the 0xFFFF / 0
 * sentinels are not. No register, flag or memory write.
 *
 * The name empty_far_proc is inferred from behavior (no symbols or debug info).
 * fn_0016A is a one-line shim.
 *
 * src/recomp/fn_0016A_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_0016A(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_0016A");
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* retf: pop IP, then CS. A real return address goes through
 * recomp_dispatch; the 0xFFFF and 0 sentinels that lifted far calls push
 * mean "return to the C caller". cpu->cs is not written, as in the lift. */
static void far_return(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void empty_far_proc(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("empty_far_proc");
    far_return(cpu);
}

void fn_0016A(CPU *cpu) { empty_far_proc(cpu); }
