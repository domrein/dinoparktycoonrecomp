/*
 * open_path_read_write.c - cleaned body of fn_2FC9C (linear 0x2FC9C).
 *
 * Near, SEG_2EE1, no stack argument. Loads the path far pointer at
 * ds:[DG_FILE_PATH], opens it with DOS access 2, restores DS, and
 * stores AX at ds:[DG_FILE_HANDLE].
 *
 * The name open_path_read_write is inferred from behavior.
 * fn_2FC9C is a one-line shim.
 *
 * src/recomp/fn_2FC9C_test.c runs a verbatim lifted copy beside this body.
 */
#include "x86ops.h"

// Old lifted code (src/recomp/gen/recomp_015.c), kept for review:
//
// void fn_2FC9C(CPU *cpu)
// {
//     cpu->cs = SEG_2EE1;
//     RECOMP_ENTER("fn_2FC9C");
//     push16(cpu, cpu->ds);                    /* push ds */
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x747E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x747E + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x747E] */
//     cpu->ax = (uint16_t)(0x3D02);            /* mov ax, 0x3D02 */
//     dos_int21(cpu);                          /* int 0x21 */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     mem_write16(cpu, cpu->ds, 0x7482, (uint16_t)(cpu->ax)); /* mov word ds:[0x7482], ax */
//     cpu->sp += 2; return;                    /* ret */
// }

void open_path_read_write(CPU *cpu)
{
    uint16_t path_off;
    uint16_t path_seg;

    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("open_path_read_write");
    push16(cpu, cpu->ds);
    path_off = mem_read16(cpu, cpu->ds, DG_FILE_PATH);
    path_seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_FILE_PATH + 2));
    cpu->dx = path_off;
    cpu->ds = path_seg;
    cpu->ax = 0x3D02;
    dos_int21(cpu);
    cpu->ds = pop16(cpu);
    mem_write16(cpu, cpu->ds, DG_FILE_HANDLE, cpu->ax);
    near_return(cpu);
}

void fn_2FC9C(CPU *cpu) { open_path_read_write(cpu); }
