/*
 * dos_terminate.c - cleaned body of fn_0016B (linear 0x0016B).
 *
 * Near, one byte argument already on the stack. Entry 0000:016B.
 * mov bp, sp, then AH=0x4C and AL = byte ss:[bp+4], then int 0x21.
 * If that interrupt returns, CX=0xE, DX=0x2F, and a jump to linear
 * 0x280, which the lifter models as recomp_dispatch(0x28, 0). SP is
 * left where it was. mov does not change flags.
 *
 * The name dos_terminate is inferred from behavior. fn_0016B is a one-line shim.
 *
 * src/recomp/fn_0016B_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_000.c), kept for review:
//
// void fn_0016B(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_0016B");
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ah = (uint8_t)(0x4C);               /* mov ah, 0x4C */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x4))); /* mov al, byte ss:[bp+0x4] */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->cx = (uint16_t)(0xE);               /* mov cx, 0xE */
//     cpu->dx = (uint16_t)(0x2F);              /* mov dx, 0x2F */
//     recomp_dispatch(cpu, 0x28, 0x0); return; /* tail-jmp 0x000280 */ /* jmp 0x0115 */
// }

void dos_terminate(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("dos_terminate");
    cpu->bp = cpu->sp;
    cpu->ah = 0x4C;
    cpu->al = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 4));
    dos_int21(cpu);
    cpu->cx = 0xE;
    cpu->dx = 0x2F;
    recomp_dispatch(cpu, 0x28, 0);
}

void fn_0016B(CPU *cpu) { dos_terminate(cpu); }
