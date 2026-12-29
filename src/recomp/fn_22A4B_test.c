/*
 * Fidelity test for fn_22A4B (plural_suffix).
 * DS = 0x2000. One word argument ss:[bp+6]: a count, 0, 1, 2 or random.
 * BP saved. Only the stack check fn_031FF is a stub. Stack limit low or
 * high; return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases. Both return paths covered.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"



void plural_suffix(CPU *cpu);

static void fn_22A4B_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_22A4B");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_22A4B_00000E;   /* ja 0x000E */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_22A4B_00000E:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)), 0x1); /* cmp word ss:[bp+0x6], 0x1 */
    if (cc_e(cpu)) goto L_fn_22A4B_00001B;   /* je 0x001B */
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6382);            /* mov ax, 0x6382 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_22A4B_00001B:;
    cpu->dx = (uint16_t)(cpu->ds);           /* mov dx, ds */
    cpu->ax = (uint16_t)(0x6355);            /* mov ax, 0x6355 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x22A4B0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        switch (i % 4) {
        case 0: args[0] = 1; break;
        case 1: args[0] = 0; break;
        case 2: args[0] = 2; break;
        default: args[0] = fid_rand16(); break;
        }
        fid_far_frame(&c, args, 1, 0x1111, ret_ip_for(i));
        fid_run(fn_22A4B_lifted, plural_suffix, &c);
    }
    fid_done("fn_22A4B");
    return 0;
}
