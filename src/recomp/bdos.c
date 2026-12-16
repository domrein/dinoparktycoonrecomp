/*
 * bdos.c - cleaned body of fn_03478 (linear 0x03478).
 *
 * Far, SEG_0000. AH is the low byte of the first argument, AL the low
 * byte of the third, DX the second argument, then int 21h. pop bp
 * restores the caller and retf leaves the three argument words.
 *
 * The name bdos is inferred from behavior (no symbols or debug info).
 * fn_03478 is a one-line shim.
 *
 * src/recomp/fn_03478_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_003.c), kept for review:
//
// void fn_03478(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_03478");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ah = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ah, byte ss:[bp+0x6] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov al, byte ss:[bp+0xA] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void bdos(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("bdos");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->ah = (uint8_t)arg16(cpu, 6);
    cpu->al = (uint8_t)arg16(cpu, 0xA);
    cpu->dx = arg16(cpu, 8);
    dos_int21(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_03478(CPU *cpu) { bdos(cpu); }
