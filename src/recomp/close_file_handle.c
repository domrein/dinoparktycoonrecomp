/*
 * close_file_handle.c - cleaned body of fn_2FB90 (linear 0x2FB90).
 *
 * Near, no arguments. Entry 2EE1:0D80. Pushes BX, loads the DOS file
 * handle at ds:[DG_FILE_HANDLE], sets AH to 0x3E, and calls DOS.
 * pop restores BX. The near return adds 2 to SP and does not write IP.
 * mov ah does not change flags. The load is after the push.
 *
 * The name close_file_handle is inferred from behavior. fn_2FB90 is a one-line shim.
 *
 * src/recomp/fn_2FB90_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_015.c), kept for review:
//
// void fn_2FB90(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FB90");
//     push16(cpu, cpu->bx);                    /* push bx */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7482)); /* mov bx, word ds:[0x7482] */
//     cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
//     cpu->sp += 2; return;                    /* ret */
// }

void close_file_handle(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("close_file_handle");
    push16(cpu, cpu->bx);
    cpu->bx = mem_read16(cpu, cpu->ds, DG_FILE_HANDLE);
    cpu->ah = 0x3E;
    dos_int21(cpu);
    cpu->bx = pop16(cpu);
    cpu->sp += 2;
}

void fn_2FB90(CPU *cpu) { close_file_handle(cpu); }
