/*
 * Fidelity test for fn_026B9. The lifted body is copied verbatim as fn_026B9_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED io_delay

static void fn_026B9_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_026B9");
    cpu->sp += 2; return;                    /* ret */
}


int main(void)
{
    fid_init(0x026B9);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        fid_near_frame(&c, args, 0, fid_rand16());
        fid_run(fn_026B9_lifted, CLEANED, &c);
    }
    fid_done("fn_026B9");
    return 0;
}
