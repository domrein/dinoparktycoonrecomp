/*
 * store_hex_digit.c - cleaned body of fn_01DB5 (linear 0x01DB5).
 *
 * Near, no arguments. Entry 0000:01DB5. add/daa/adc/daa turns AL into
 * an ASCII hex digit ('0'..'9' or 'A'..'F' when AL is a nibble), stosb
 * stores it at ES:DI, and DI steps with DF. AH is not written. ret
 * drops the near return (SP += 2) and does not write IP.
 *
 * The name store_hex_digit is inferred from behavior. fn_01DB5 is a one-line shim.
 *
 * src/recomp/fn_01DB5_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_01DB5(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_01DB5");
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0x90)); /* add al, 0x90 */
//     bcd_daa(cpu);                            /* daa */
//     cpu->al = (uint8_t)(flags_adc(cpu, cpu->al, 0x40, 8)); /* adc al, 0x40 */
//     bcd_daa(cpu);                            /* daa */
//     mem_write8(cpu, cpu->es, cpu->di, cpu->al); cpu->di += df(cpu) ? -1 : 1; /* stosb */
//     cpu->sp += 2; return;                    /* ret */
// }

void store_hex_digit(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("store_hex_digit");
    cpu->al = (uint8_t)flags_add8(cpu, cpu->al, 0x90);
    bcd_daa(cpu);
    cpu->al = (uint8_t)flags_adc(cpu, cpu->al, 0x40, 8);
    bcd_daa(cpu);
    mem_write8(cpu, cpu->es, cpu->di, cpu->al);
    cpu->di = (uint16_t)(cpu->di + (df(cpu) ? -1 : 1));
    cpu->sp = (uint16_t)(cpu->sp + 2);
}

void fn_01DB5(CPU *cpu) { store_hex_digit(cpu); }
