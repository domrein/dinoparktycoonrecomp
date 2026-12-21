/*
 * Fidelity test for mark_state_changed (fn_0C596).
 * No arguments. fn_031FF is the harness stub. Words ds:[0x3C60] and
 * ds:[0x3D17] start random (0x3D17 is 0xFFFF on some cases).
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void mark_state_changed(CPU *cpu);


static void fn_0C596_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C596");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C596_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C596_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3D17] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C5960001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        (void)args;
        fid_poke16(c.ds, 0x3C60, fid_rand16());
        fid_poke16(c.ds, 0x3D17, (i % 5) == 0 ? 0xFFFF : fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 0, 0x1111, ret_ip);
        fid_run(fn_0C596_lifted, mark_state_changed, &c);
    }
    fid_done("fn_0C596");
    return 0;
}
