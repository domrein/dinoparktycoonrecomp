/*
 * Fidelity test for reset_object_tables (fn_0BB0B).
 * No arguments. fn_031FF (stack check) is stubbed; the stack limit
 * sometimes triggers it. The three words it clears start random.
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

void reset_object_tables(CPU *cpu);


static void fn_0BB0B_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BB0B");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0BB0B_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0BB0B_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C54, (uint16_t)(0x0)); /* mov word ds:[0x3C54], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C56, (uint16_t)(0x0)); /* mov word ds:[0x3C56], 0x0 */
    mem_write16(cpu, cpu->ds, 0x95F3, (uint16_t)(0xFFFF)); /* mov word ds:[0x95F3], 0xFFFF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i) { (void)c; (void)args; (void)i; }
int main(void)
{
    fid_init(0x0BB0B001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C54, fid_rand16());
        fid_poke16(c.ds, 0x3C56, fid_rand16());
        fid_poke16(c.ds, 0x95F3, fid_rand16());
        uint16_t args[1] = { 0 };
        for (int k = 0; k < 0; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 0, 0x0B29, ret_ip);
        fid_run(fn_0BB0B_lifted, reset_object_tables, &c);
    }
    fid_done("fn_0BB0B");
    return 0;
}
