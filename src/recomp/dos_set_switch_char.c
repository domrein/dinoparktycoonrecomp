/*
 * dos_set_switch_char.c - cleaned body of fn_016FF (linear 0x016FF).
 *
 * Far, SEG_0000, one argument. DOS INT 21h with AX = 0x3701 is
 * set-switch-character: DL is the new character, the low byte of the
 * word at ss:[bp+6]. DH is left as it was. No caller in the image.
 *
 * The name dos_set_switch_char is inferred from behavior. fn_016FF is
 * a one-line shim.
 *
 * src/recomp/fn_016FF_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_001.c), kept for review:
//
// void fn_016FF(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_016FF");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->ax = (uint16_t)(0x3701);            /* mov ax, 0x3701 */
//     cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void dos_set_switch_char(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("dos_set_switch_char");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->ax = 0x3701;
    cpu->dl = mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    dos_int21(cpu);
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

void fn_016FF(CPU *cpu) { dos_set_switch_char(cpu); }
