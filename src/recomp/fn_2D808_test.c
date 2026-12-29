/*
 * Fidelity test for species_pool_count (fn_2D808).
 * Far (retf). No arguments. Stack check. ds:[0x6FDC] is random.
 * ds:[0x3DE4] is 0xFFFF or 0x0100 (stack check fires). The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void species_pool_count(CPU *cpu);


static void fn_2D808_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2D808");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2D808_00000B;   /* ja 0x000B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2D808_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x6FDC)); /* mov ax, word ds:[0x6FDC] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2D808001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x6FDC, (i % 4 == 0) ? 0 : fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x28FF, ret_ip);
        fid_run(fn_2D808_lifted, species_pool_count, &c);
    }
    fid_done("fn_2D808");
    return 0;
}
