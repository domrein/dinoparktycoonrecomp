/*
 * dos_get_switch_char.c - cleaned body of fn_016F5 (linear 0x016F5).
 *
 * Far, SEG_0000, no arguments. DOS INT 21h with AX = 0x3700 is
 * get-switch-character: the character comes back in DL, and this
 * routine returns it zero-extended in AX. One caller, fn_03211
 * (recomp_002.c), stores AL and ignores the rest.
 *
 * The name dos_get_switch_char is inferred from behavior. fn_016F5 is
 * a one-line shim.
 *
 * src/recomp/fn_016F5_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_001.c), kept for review:
//
// void fn_016F5(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_016F5");
//     cpu->ax = (uint16_t)(0x3700);            /* mov ax, 0x3700 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void dos_get_switch_char(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("dos_get_switch_char");
    cpu->ax = 0x3700;
    dos_int21(cpu);
    cpu->al = cpu->dl;
    cpu->ah = 0;
    far_return(cpu);
}

void fn_016F5(CPU *cpu) { dos_get_switch_char(cpu); }
