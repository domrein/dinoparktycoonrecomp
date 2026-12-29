/*
 * Fidelity test for get_timer_deadline (fn_0C631).
 * Far function, no arguments. Deadline words ds:[0x8E96] and ds:[0x8E94]
 * are random. ds:[0x3DE4] is 0xFFFF or a value above SP (stack check
 * fires).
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

void get_timer_deadline(CPU *cpu);

static void fn_0C631_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C631");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C631_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C631_00000B:;
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E96)); /* mov dx, word ds:[0x8E96] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x8E94)); /* mov ax, word ds:[0x8E94] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C631_00001E;   /* ja 0x001E */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C631_00001E:;
    mem_write16(cpu, cpu->ds, 0x8E96, (uint16_t)(0x0)); /* mov word ds:[0x8E96], 0x0 */
    mem_write16(cpu, cpu->ds, 0x8E94, (uint16_t)(0x0)); /* mov word ds:[0x8E94], 0x0 */
    mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x0)); /* mov word ds:[0x3D19], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C631001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x8E94, fid_rand16());
        fid_poke16(c.ds, 0x8E96, fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0xF100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x0B29, ret_ip);
        fid_run(fn_0C631_lifted, get_timer_deadline, &c);
    }
    fid_done("fn_0C631");
    return 0;
}
