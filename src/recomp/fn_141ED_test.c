/*
 * Fidelity test for clear_draw_list (fn_141ED).
 * No arguments. fn_031FF and memset fn_05000 are recording stubs. The
 * list pointer ds:[0xA490]:[0xA492] is random. The stack is at 8000:F000.
 * Full CPU (including flags), full memory image and event logs compared
 * against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

FID_FAR_STUB(fn_05000, 0x05000)

void clear_draw_list(CPU *cpu);

static void fn_141ED_lifted(CPU *cpu)
{
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_141ED");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_141ED_00000B;   /* ja 0x000B */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_141ED_00000B:;
    cpu->ax = (uint16_t)(0x960);             /* mov ax, 0x960 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFF);              /* mov ax, 0xFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA492)); /* push word ds:[0xA492] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0xA490)); /* push word ds:[0xA490] */
    push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05000(cpu);                           /* call 0000:5000 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x141ED0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0xA490, fid_rand16());
        fid_poke16(c.ds, 0xA492, fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_141ED_lifted, clear_draw_list, &c);
    }
    fid_done("fn_141ED");
    return 0;
}
