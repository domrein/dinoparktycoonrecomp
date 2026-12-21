/*
 * Fidelity test for fn_127F8 (set_dialog_pending_control).
 * Verbatim lifted copy vs cleaned body on full CPU, memory, and event log.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"

void set_dialog_pending_control(CPU *cpu);
#define CLEANED set_dialog_pending_control


static void fn_127F8_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_127F8");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_127F8_00000E;   /* ja 0x000E */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_127F8_00000E:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    mem_write16(cpu, cpu->ds, 0x42C8, (uint16_t)(cpu->ax)); /* mov word ds:[0x42C8], ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x127F8001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        uint16_t args[1] = { fid_rand16() };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x10AE, ret_ip);
        fid_run(fn_127F8_lifted, CLEANED, &c);
    }
    printf("fn_127F8: 4000 cases ok\n");
    return 0;
}
