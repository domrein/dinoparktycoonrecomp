/*
 * kbhit.c - cleaned body of fn_02B85 (linear 0x02B85).
 *
 * Far, SEG_0000, no arguments. A non-zero byte at DG_UNGET_FLAG returns
 * AX=1. A zero byte calls DOS AH=0x0B and sign-extends AL. retf leaves
 * SP at entry plus 4 and does not write CS.
 *
 * The name kbhit is inferred from behavior (no symbols or debug info).
 * fn_02B85 is a one-line shim.
 *
 * src/recomp/fn_02B85_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_02B85(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_02B85");
//     flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x7910), 0x0); /* cmp byte ds:[0x7910], 0x0 */
//     if (cc_e(cpu)) goto L_fn_02B85_00000C;   /* je 0x000C */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     goto L_fn_02B85_000011;                  /* jmp 0x0011 */
// L_fn_02B85_00000C:;
//     cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al; /* cbw */
// L_fn_02B85_000011:;
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void kbhit(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("kbhit");
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, DG_UNGET_FLAG), 0);
    if (cc_e(cpu)) {
        cpu->ah = 0x0B;
        dos_int21(cpu);
        cpu->ax = (uint16_t)(int16_t)(int8_t)cpu->al;
    } else {
        cpu->ax = 1;
    }
    far_return(cpu);
}

void fn_02B85(CPU *cpu) { kbhit(cpu); }
