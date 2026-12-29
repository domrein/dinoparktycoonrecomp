/*
 * Fidelity test for fn_193A8 (enter_credits_screen).
 * DS = 0x2000. No arguments, no frame. Only the stack check fn_031FF
 * (recording stub). ds:[0xBB1A], [0xBB42], [0xBE58], [0xBA90] random.
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases. Both
 * stack-check paths are covered.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void enter_credits_screen(CPU *cpu);

static void fn_193A8_lifted(CPU *cpu)
{
    cpu->cs = SEG_17E5;
    RECOMP_ENTER("fn_193A8");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_19224_00018F;   /* ja 0x018F */
    push16(cpu, SEG_17E5); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_19224_00018F:;
    mem_write16(cpu, cpu->ds, 0xBB1A, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB1A], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0xBB42, (uint16_t)(0x5)); /* mov word ds:[0xBB42], 0x5 */
    mem_write16(cpu, cpu->ds, 0xBE58, (uint16_t)(0x0)); /* mov word ds:[0xBE58], 0x0 */
    mem_write16(cpu, cpu->ds, 0xBA90, (uint16_t)(0x0)); /* mov word ds:[0xBA90], 0x0 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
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
    fid_init(0x193A80001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0xBB1A, fid_rand16());
        fid_poke16(c.ds, 0xBB42, fid_rand16());
        fid_poke16(c.ds, 0xBE58, fid_rand16());
        fid_poke16(c.ds, 0xBA90, fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip_for(i));
        fid_run(fn_193A8_lifted, enter_credits_screen, &c);
    }
    fid_done("fn_193A8");
    return 0;
}
