/*
 * Fidelity test for fn_0B342 (start_month_widget_animation).
 * DS = 0x2000. Stack check fn_031FF is a recording stub. Stack limit low or
 * high so both outcomes run; return IP 0xFFFF, 0 and a real IP; ds:[0x3C6F]
 * starts random or -1.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void start_month_widget_animation(CPU *cpu);

static void fn_0B342_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B342");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B342_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B342_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C6F, (uint16_t)(0x0)); /* mov word ds:[0x3C6F], 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B3420001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;

        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x3C6F, (i & 1) ? 0xFFFF : fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF));
        fid_run(fn_0B342_lifted, start_month_widget_animation, &c);
    }
    fid_done("fn_0B342");
    return 0;
}
