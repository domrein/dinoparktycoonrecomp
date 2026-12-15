/*
 * io_delay.c - cleaned body of fn_026B9 (linear 0x026B9).
 *
 * Near. The whole routine is one ret at 0000:26B9. fn_025D8 and fn_026BA
 * call it between the PIT accesses (out 0x43, al / in al, 0x40): the
 * classic do-nothing call that spaces out I/O on slow buses. Callers read
 * no register after it.
 *
 * Behavior: SP += 2 (the lift drops the near return address). No register,
 * flag or memory write.
 *
 * The name io_delay is inferred from behavior (no symbols or debug info).
 * fn_026B9 is a one-line shim.
 *
 * src/recomp/fn_026B9_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_026B9(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_026B9");
//     cpu->sp += 2; return;                    /* ret */
// }

/* ret: the lift drops the near return address (SP += 2); the C
 * caller continues. */
static void near_return(CPU *cpu)
{
    cpu->sp = (uint16_t)(cpu->sp + 2);
}

void io_delay(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("io_delay");
    near_return(cpu);
}

void fn_026B9(CPU *cpu) { io_delay(cpu); }
