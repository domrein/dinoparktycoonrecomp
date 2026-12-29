/*
 * Fidelity test for lock_resident_handle (fn_2F55B).
 * Far (retf). Argument: far pointer to a handle entry. SI, DI, ES saved.
 * No stack check. Handle flags +4 have bits 0x18 set in half the cases
 * (returns 0:0) and clear otherwise (tail jump into lock_handle at
 * 0x2F50C, recorded by the recomp_dispatch stub, which does not run the
 * tail). The stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy
 * across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void lock_resident_handle(CPU *cpu);


static void fn_2F55B_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F55B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->es);                    /* push es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x18); /* test byte es:[di+0x4], 0x18 */
    if (cc_e(cpu)) { recomp_dispatch(cpu, 0x3F50, 0xC); return; } /* tail-jcc 0x03F50C */ /* je 0xFFB1 */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2F55B001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        args[0] = (uint16_t)(fid_rand() % 60);
        args[1] = 0x3000;
        uint8_t f = (uint8_t)fid_rand();
        if (i & 1)
            f &= (uint8_t)~0x18;
        else
            f |= (uint8_t)(0x08 << (fid_rand() & 1));
        fid_poke8(args[1], (uint16_t)(args[0] + 4), f);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x1000, ret_ip);
        fid_run(fn_2F55B_lifted, lock_resident_handle, &c);
    }
    fid_done("fn_2F55B");
    return 0;
}
