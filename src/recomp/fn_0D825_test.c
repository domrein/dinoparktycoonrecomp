/*
 * Fidelity test for is_running_under_windows (fn_0D825).
 * Far routine, no arguments, no frame pointer. Stub quirks: fn_0D75A
 * (get_windows_mode) and fn_0D794 (get_win30_mode) return AX=0 half the
 * time so all three paths (first true, second true, both false) are
 * exercised. ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF.
 * DS is 0x2000, stack at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_0D75A(CPU *cpu)
{
    fid_stub(cpu, 0x0D75A, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

void fn_0D794(CPU *cpu)
{
    fid_stub(cpu, 0x0D794, 1);
    if (fid_input() & 1)
        cpu->ax = 0;
}

static void fn_0D825_lifted(CPU *cpu)
{
    cpu->cs = SEG_0C6A;
    RECOMP_ENTER("fn_0D825");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0D825_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0C6A); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0D825_00000B:;
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D75A(cpu);                           /* call 0xFF35 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_0D825_00001B;  /* jne 0x001B */
    push16(cpu, SEG_0C6A);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0D794(cpu);                           /* call 0xFF6F */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0D825_00001F;   /* je 0x001F */
L_fn_0D825_00001B:;
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0D825_00001F:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

void is_running_under_windows(CPU *cpu);

int main(void)
{
    fid_init(0x0D8250001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0D825_lifted, is_running_under_windows, &c);
    }
    fid_done("fn_0D825");
    return 0;
}
