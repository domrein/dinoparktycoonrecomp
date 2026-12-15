/*
 * Fidelity test for fn_127EA. The lifted body is copied verbatim as
 * lifted_fn_127EA. Harness compares the full CPU, the whole memory
 * image, and the fn_031FF / dispatch log.
 *
 * FID_STUB_031FF records the stack-check call and pops the far frame
 * the body pushed, as the real retf would. The stub does not change AX
 * or flags. xor ax, ax then forces AX to 0 and the logic flags.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED lifted_fn_127EA

static void lifted_fn_127EA(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_127EA");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_127BB_00003A;   /* ja 0x003A */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_127BB_00003A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void one_case(CPU c, uint16_t ret_cs, uint16_t ret_ip, uint16_t limit)
{
    uint16_t entry_sp;
    const FidEv *ev;
    int n, call, dispatch, i;
    CPU again;

    c.ip = 0x1D0A;
    c.ax = 0xFFFF;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    entry_sp = c.sp;
    fid_poke16(c.ds, DG_STACK_LIM, limit);

    fid_run(lifted_fn_127EA, CLEANED, &c);

    n = fid_events(0, &ev);
    call = limit <= entry_sp;
    dispatch = (ret_ip != 0 && ret_ip != 0xFFFF);
    if (n != call + dispatch)
        fid_fail("event count");
    i = 0;
    if (call) {
        if (ev[i].kind != 'C' || ev[i].a != 0x031FF || ev[i].b != 0xFFFF
            || ev[i].sp != (uint16_t)(entry_sp - 4))
            fid_fail("stack check");
        i++;
    }
    if (dispatch) {
        if (ev[i].kind != 'D' || ev[i].a != ret_cs || ev[i].b != ret_ip
            || ev[i].sp != (uint16_t)(entry_sp + 4))
            fid_fail("dispatch");
    }

    again = c;
    again.mem = fid_mem[0];
    lifted_fn_127EA(&again);
    if (again.ax != 0 || cf(&again) || of(&again) || !zf(&again) || sf(&again))
        fid_fail("xor ax");
}

int main(void)
{
    static const uint16_t rets[] = { 0, 0xFFFF, 0x1234 };
    int i;

    fid_init(0x127EA);

    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_SF | FLAG_OF);
        c.dir = 1;
        /* limit > SP: ja skips the overflow call. */
        one_case(c, 0x10AE, rets[i], (uint16_t)(0x1000 + 1));
    }
    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_AF);
        c.dir = 0;
        /* limit == SP: the overflow call runs. */
        one_case(c, 0x10AE, rets[i], 0x1000);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0 + 4);
        one_case(c, 0x1111, 0x2222, 0);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0xFFFE + 4);
        one_case(c, 0x3333, 0, 0xFFFE);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0;
        c.ss = 0x4000;
        c.sp = (uint16_t)(0x200 + 4);
        one_case(c, 1, 0xFFFF, 0);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0xFFFF;
        c.ss = 0x5000;
        c.sp = (uint16_t)(0x300 + 4);
        one_case(c, 2, 0x4444, 0xFFFF);
    }

    for (i = 0; i < 130; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        uint16_t entry, limit;
        c.sp = (uint16_t)(c.sp + 4);
        entry = (uint16_t)(c.sp - 4);
        limit = (i & 1) ? (uint16_t)(entry + 1) : entry;
        one_case(c, fid_rand16(), ret, limit);
    }

    fid_done("fn_127EA");
    return 0;
}
