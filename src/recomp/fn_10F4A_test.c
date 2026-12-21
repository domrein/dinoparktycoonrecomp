/*
 * Fidelity test for font_height (fn_10F4A).
 * No arguments. fn_031FF is the harness stub. The current font record far
 * pointer ds:[0xA2DA] points at a random offset in segment 0x3000, whose
 * word +0x10 is random; on some cases the pointer is ds:0xA2EE.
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

void font_height(CPU *cpu);


static void fn_10F4A_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F4A");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10F4A_00000B;   /* ja 0x000B */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10F4A_00000B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2DA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2DA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x10F4A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);

        uint16_t args[1] = { 0 };
        (void)args;
        uint16_t off = (i & 1) ? 0xA2EE : (uint16_t)(fid_rand() % 0xF000);
        uint16_t seg = (i & 1) ? c.ds : 0x3000;
        fid_poke16(c.ds, 0xA2DA, off);
        fid_poke16(c.ds, 0xA2DC, seg);
        fid_poke16(seg, (uint16_t)(off + 0x10), fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1111, ret_ip);
        fid_run(fn_10F4A_lifted, font_height, &c);
    }
    fid_done("fn_10F4A");
    return 0;
}
