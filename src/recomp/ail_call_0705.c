/*
 * ail_call_0705.c - cleaned body of fn_00530 (linear 0x00530).
 *
 * Far. One of the game's little Miles Sound System (AIL) thunks:
 * mov ax, 0x0705 / int 0x66 / retf. runtime16.c handles int 0x66 as AIL.
 * Arguments the driver reads are left on the caller's stack; the result
 * comes back in the registers the driver sets.
 *
 * Callers: fn_089F8 (three sites) and fn_08A72 (two sites), recomp_005.c, call it around a near call 0x021F and mov byte ds:[0x47A], 3 or a retf; they do not read a register from it.
 *
 * Behavior: AX = 0x0705, int 0x66, then retf (SP += 4, a real return
 * address is dispatched).
 *
 * The name ail_call_0705 is inferred from behavior (no symbols or debug info).
 * fn_00530 is a one-line shim.
 *
 * src/recomp/fn_00530_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_00530(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_00530");
//     cpu->ax = (uint16_t)(0x705);             /* mov ax, 0x705 */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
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

void ail_call_0705(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("ail_call_0705");
    cpu->ax = 0x0705;
    int_handler(cpu, 0x66);
    far_return(cpu);
}

void fn_00530(CPU *cpu) { ail_call_0705(cpu); }
