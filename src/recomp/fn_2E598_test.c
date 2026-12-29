/*
 * Fidelity test for end_park_session (fn_2E598).
 * Far (retf; one caller uses push cs / near call). No arguments. Stack
 * check. mark_state_changed (fn_0C596) and top_ten_insert (fn_1834F) are
 * recording stubs. ds:[0x6873] (end reason) is -1 half the time (top ten
 * path), otherwise a random reason or one of the ending codes. ds:[0x3DE4]
 * is 0xFFFF or 0x0100. The stack is at 8000:F000. Full CPU (including
 * flags), full memory image and event logs compared against a verbatim
 * lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void end_park_session(CPU *cpu);

FID_FAR_STUB(fn_0C596, 0x0C596)
FID_FAR_STUB(fn_1834F, 0x1834F)

static void fn_2E598_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2E598");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2E598_00000B;   /* ja 0x000B */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2E598_00000B:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0C596(cpu);                           /* call 0B29:1306 */
    mem_write8(cpu, cpu->ds, 0x3E02, (uint8_t)(0x0)); /* mov byte ds:[0x3E02], 0x0 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6873), 0xFFFF); /* cmp word ds:[0x6873], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2E598_000023;   /* je 0x0023 */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0xF)); /* mov word ds:[0x3C5C], 0xF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_2E598_000023:;
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1834F(cpu);                           /* call 17E5:04FF */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2E598001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x6873, (i & 1) ? 0xFFFF : (i % 4 == 0) ? (uint16_t)(0xE7 + fid_rand() % 10) : fid_rand16());
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x28FF, ret_ip);
        fid_run(fn_2E598_lifted, end_park_session, &c);
    }
    fid_done("fn_2E598");
    return 0;
}
