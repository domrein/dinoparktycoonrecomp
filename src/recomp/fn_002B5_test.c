/*
 * Fidelity test for fn_002B5. The lifted body is copied verbatim as fn_002B5_lifted.
 * Harness: src/recomp/test/harness.h (full CPU, full memory, port/int/
 * dispatch logs).
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED ail_call_0689

static void fn_002B5_lifted(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_002B5");
    cpu->ax = (uint16_t)(0x689);             /* mov ax, 0x689 */
    int_handler(cpu, 0x66);                  /* int 0x66 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}


int main(void)
{
    fid_init(0x002B5);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[8];
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        for (int k = 0; k < 8; k++)
            args[k] = fid_rand16();
        fid_far_frame(&c, args, 4, fid_rand16(), ret);
        fid_run(fn_002B5_lifted, CLEANED, &c);
    }
    fid_done("fn_002B5");
    return 0;
}
