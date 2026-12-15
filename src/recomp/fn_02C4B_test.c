/*
 * Fidelity test for fn_02C4B. The lifted body is copied verbatim as fn_02C4B_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED jump_via_7B5A

static void fn_02C4B_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02C4B");
    recomp_dispatch(cpu, SEG_0000, mem_read16(cpu, cpu->ds, 0x7B5A)); return; /* jmp word ds:[0x7B5A] */
}


int main(void)
{
    fid_init(0x02C4B);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        fid_near_frame(&c, args, 0, fid_rand16());
        fid_run(fn_02C4B_lifted, CLEANED, &c);
    }
    fid_done("fn_02C4B");
    return 0;
}
