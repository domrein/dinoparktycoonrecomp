/*
 * Fidelity test for open_swap_file (fn_2FC9C).
 * Near. No register arguments; DS is saved and restored. INT 21h AX=3D02h opens
 * the name at the far pointer ds:[0x747E]; the handle (or error) in AX is stored
 * in ds:[0x7482], and CF is left as DOS returned it. The far pointer's segment is
 * kept in 0x2000..0x2FFF. The stack is at 8000:F000. Full CPU (including flags
 * and carry), full memory image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

void open_swap_file(CPU *cpu);

static void fn_2FC9C_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FC9C");
    push16(cpu, cpu->ds);                    /* push ds */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0x747E); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x747E + 2)); cpu->dx = _o; cpu->ds = _s; } /* lds dx, word ds:[0x747E] */
    cpu->ax = (uint16_t)(0x3D02);            /* mov ax, 0x3D02 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
    mem_write16(cpu, cpu->ds, 0x7482, (uint16_t)(cpu->ax)); /* mov word ds:[0x7482], ax */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FC9C0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        (void)i;
        fid_poke16(c.ds, 0x747E, fid_rand16());
        fid_poke16(c.ds, 0x7480, (uint16_t)(0x2000 + (fid_rand() % 0x1000)));
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FC9C_lifted, open_swap_file, &c);
    }
    fid_done("fn_2FC9C");
    return 0;
}
