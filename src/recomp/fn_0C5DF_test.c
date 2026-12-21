/*
 * Fidelity test for check_timer_expired (fn_0C5DF).
 * No arguments. fn_031FF is the harness stub; fn_0C631 is a recording
 * stub returning a scripted DX:AX deadline. Tick count
 * ds:[0x25A]:ds:[0x258] and the expired flag ds:[0x3D19] are random or
 * near the deadline boundaries (equal, +-1, sign edges). The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"
FID_NEAR_STUB(fn_0C631, 0x0C631)

void check_timer_expired(CPU *cpu);

static void fn_0C5DF_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5DF");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C5DF_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C5DF_00000B:;
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C631(cpu);                           /* call 0x0052 */
    flags_cmp16(cpu, cpu->dx, mem_read16(cpu, cpu->ds, 0x25A)); /* cmp dx, word ds:[0x25A] */
    if (cc_g(cpu)) goto L_fn_0C5DF_000024;   /* jg 0x0024 */
    if (cc_l(cpu)) goto L_fn_0C5DF_00001E;   /* jl 0x001E */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x258)); /* cmp ax, word ds:[0x258] */
    if (cc_ae(cpu)) goto L_fn_0C5DF_000024;  /* jae 0x0024 */
L_fn_0C5DF_00001E:;
    mem_write16(cpu, cpu->ds, 0x3D19, (uint16_t)(0x1)); /* mov word ds:[0x3D19], 0x1 */
L_fn_0C5DF_000024:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3D19)); /* mov ax, word ds:[0x3D19] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C5DF0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t hi, lo;
        switch (i % 5) {
        case 0: hi = 0; lo = 0; break;
        case 1: hi = 0x7FFF; lo = 0xFFFF; break;
        case 2: hi = 0x8000; lo = 0; break;
        case 3: hi = (uint16_t)(fid_rand() % 4); lo = fid_rand16(); break;
        default: hi = fid_rand16(); lo = fid_rand16(); break;
        }
        uint32_t t = ((uint32_t)hi << 16) | lo;
        if (i % 7 == 1) t += 1;
        if (i % 7 == 2) t -= 1;
        fid_poke16(c.ds, 0x25A, (uint16_t)(t >> 16));
        fid_poke16(c.ds, 0x258, (uint16_t)t);
        fid_poke16(c.ds, 0x3D19, (i & 1) ? 0 : fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_0C5DF_lifted, check_timer_expired, &c);
    }
    fid_done("fn_0C5DF");
    return 0;
}
