/*
 * ega_memory_code.c - cleaned body of fn_02522 (linear 0x02522).
 *
 * Near, SEG_0000, no arguments. Asks the INT 10h dispatcher fn_02530
 * for EGA information (AH=0x12, BL=0x10) and returns BL+0xF0 in AX,
 * zero-extended. BL left at 0x10 (adapter does not implement the call)
 * becomes 0. A memory code 0..3 becomes 0xF0..0xF3.
 *
 * The name ega_memory_code is inferred from behavior. fn_02522 is a
 * one-line shim.
 *
 * src/recomp/fn_02522_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_002.c), kept for review:
//
// void fn_02522(CPU *cpu)
// {
//     cpu->cs = SEG_0000;
//     RECOMP_ENTER("fn_02522");
//     cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
//     cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_02530(cpu);                           /* call 0x000E */
//     cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
//     cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xF0)); /* add al, 0xF0 */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->sp += 2; return;                    /* ret */
// }

void ega_memory_code(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("ega_memory_code");
    cpu->ah = 0x12;
    cpu->bl = 0x10;
    push16(cpu, 0xFFFF);
    fn_02530(cpu);
    cpu->al = cpu->bl;
    cpu->al = flags_add8(cpu, cpu->al, 0xF0);
    cpu->ah = 0;
    near_return(cpu);
}

void fn_02522(CPU *cpu) { ega_memory_code(cpu); }
