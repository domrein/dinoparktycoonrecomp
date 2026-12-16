/*
 * ail_call_070B.c - cleaned body of fn_0059C (linear 0x0059C).
 *
 * The name ail_call_070B is inferred from behavior. fn_0059C is a
 * one-line shim.
 *
 * Far AIL thunk. AX = 0x070B, then int 0x66. retf pops the return
 * address and does not write CS. No arguments and no stack check.
 *
 * The image continues with two more thunks (0x070C at 0x005A2 and
 * 0x070E at 0x005A8). retf returns before them, they have no dispatch
 * entry, and nothing calls them. They stay in the old lift below.
 *
 * One caller, fn_089F8, stores 2 at ds:[0x47A] afterwards and does not
 * read AX or the flags. Dispatch can still enter, and the interrupt
 * result comes back in the registers, so the test compares everything.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_0059C(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_0059C");
//     cpu->ax = (uint16_t)(0x70B);             /* mov ax, 0x70B */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->ax = (uint16_t)(0x70C);             /* mov ax, 0x70C */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     cpu->ax = (uint16_t)(0x70E);             /* mov ax, 0x70E */
//     int_handler(cpu, 0x66);                  /* int 0x66 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void ail_call_070B(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("ail_call_070B");
    cpu->ax = 0x070B;
    int_handler(cpu, 0x66);
    far_return(cpu);
}

void fn_0059C(CPU *cpu) { ail_call_070B(cpu); }
