/*
 * Fidelity test for get_state_changed (fn_0C5D0).
 * Far routine, no arguments. fn_031FF (stack check) is the harness stub.
 * Word ds:[0x3C60] (state-changed flag) is 0, 1 or random. ds:[0x3DE4] is
 * 0 on a quarter of the cases else 0xFFFF. DS is 0x2000, the stack at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "runtime16.h"
#include "test/callee_stub.h"

void get_state_changed(CPU *cpu);



static void fn_0C5D0_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5D0");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C5D0_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C5D0_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C60)); /* mov ax, word ds:[0x3C60] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C5D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C60, (i % 3) == 0 ? 0 : (i % 3) == 1 ? 1 : fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0C5D0_lifted, get_state_changed, &c);
    }
    fid_done("fn_0C5D0");
    return 0;
}
