/*
 * Fidelity test for set_palette_slot (fn_0F01D).
 * Far function, argument slot word [bp+6] (only the low byte is stored),
 * random, sometimes 0, 1 or 2. Byte ds:[0x3FAF] starts random. fn_031FF is
 * a recording stub. ds:[0x3DE4] is 0xFFFF or 0. Return IP 0xFFFF, 0 or a
 * real IP.
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"

void set_palette_slot(CPU *cpu);

static void fn_0F01D_lifted(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0F01D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0F01D_00000E;   /* ja 0x000E */
    push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0F01D_00000E:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    mem_write8(cpu, cpu->ds, 0x3FAF, (uint8_t)(cpu->al)); /* mov byte ds:[0x3FAF], al */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0F01D001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        uint16_t args[1] = { (i % 3 == 0) ? (uint16_t)(fid_rand() % 3) : fid_rand16() };
        fid_poke8(c.ds, 0x3FAF, (uint8_t)fid_rand());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0000 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : (i & 7) == 1 ? 0 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x0D88, ret_ip);
        fid_run(fn_0F01D_lifted, set_palette_slot, &c);
    }
    fid_done("fn_0F01D");
    return 0;
}
