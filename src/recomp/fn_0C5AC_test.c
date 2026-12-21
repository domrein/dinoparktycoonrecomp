/*
 * Fidelity test for unmark_state_changed (fn_0C5AC).
 * No arguments. fn_031FF is the harness stub. ds:[0x3DE4] is 0 on a
 * quarter of the cases (stack check fires) else 0xFFFF. The change count
 * ds:[0x3D17] is 0, 1, 2 or random; ds:[0x3C60] is random. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void unmark_state_changed(CPU *cpu);

static void fn_0C5AC_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5AC");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C5AC_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C5AC_00000B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
    if (cc_e(cpu)) goto L_fn_0C5AC_000016;   /* je 0x0016 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3D17] */
L_fn_0C5AC_000016:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 0x0); /* cmp word ds:[0x3D17], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0C5AC_000023;  /* jne 0x0023 */
    mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x0)); /* mov word ds:[0x3C60], 0x0 */
L_fn_0C5AC_000023:;
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0C5AC0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t cnt;
        switch (i % 4) {
        case 0: cnt = 0; break;
        case 1: cnt = 1; break;
        case 2: cnt = 2; break;
        default: cnt = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x3D17, cnt);
        fid_poke16(c.ds, 0x3C60, fid_rand16());
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_0C5AC_lifted, unmark_state_changed, &c);
    }
    fid_done("fn_0C5AC");
    return 0;
}
