/*
 * Fidelity test for set_rect_fill_rows (fn_1092C).
 * Far routine, one word argument. fn_031FF (stack check) is a recording stub.
 * Random word argument, random initial ds:[0x4293], ds:[0x3DE4] is 0 on a
 * quarter of cases else 0xFFFF, stack at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against the verbatim
 * lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void set_rect_fill_rows(CPU *cpu);

static void fn_1092C_lifted(CPU *cpu)
{
    cpu->cs = SEG_0F0B;
    RECOMP_ENTER("fn_1092C");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1092C_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0F0B); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1092C_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x4293, (uint16_t)(cpu->ax)); /* mov word ds:[0x4293], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1092C001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x4293, fid_rand16());
        uint16_t args[1] = { fid_rand16() };
        fid_far_frame(&c, args, 1, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1092C_lifted, set_rect_fill_rows, &c);
    }
    fid_done("fn_1092C");
    return 0;
}
