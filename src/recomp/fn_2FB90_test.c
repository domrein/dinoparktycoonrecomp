/*
 * Fidelity test for close_swap_file (fn_2FB90).
 * Near. No register arguments; BX is saved and restored. INT 21h AH=3Eh closes
 * the handle ds:[0x7482]. The interrupt is recorded with its registers. The stack
 * is at 8000:F000. Full CPU (including flags and carry), full memory image and
 * event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void close_swap_file(CPU *cpu);

static void fn_2FB90_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB90");
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7482)); /* mov bx, word ds:[0x7482] */
    cpu->ah = (uint8_t)(0x3E);               /* mov ah, 0x3E */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FB900001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        (void)i;
        fid_poke16(c.ds, 0x7482, fid_rand16());
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FB90_lifted, close_swap_file, &c);
    }
    fid_done("fn_2FB90");
    return 0;
}
