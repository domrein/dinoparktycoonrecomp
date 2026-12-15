/*
 * Fidelity test for fn_0C5D0. The lifted body is copied verbatim as
 * lifted_fn_0C5D0. Harness compares the full CPU, the whole memory
 * image, and the fn_031FF / dispatch log.
 *
 * FID_STUB_031FF records the stack-check call and pops the far frame
 * the body pushed, as the real retf would. The stub does not change AX.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED park_update_held

#define HOLD_OFF 0x3C60

static void lifted_fn_0C5D0(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C5D0");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C5D0_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C5D0_00000B:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C60)); /* mov ax, word ds:[0x3C60] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* The load happens after the stack-check pushes. When DS==SS and a
 * push covers the hold word, AX is that pushed word. */
static uint16_t expected_ax(uint16_t ds, uint16_t ss, uint16_t entry_sp,
                            uint16_t hold, int call)
{
    if (call && ds == ss) {
        uint16_t at = (uint16_t)(entry_sp - 2);
        if (at == HOLD_OFF || (uint16_t)(at + 1) == HOLD_OFF)
            return SEG_0B29;
        at = (uint16_t)(entry_sp - 4);
        if (at == HOLD_OFF || (uint16_t)(at + 1) == HOLD_OFF)
            return 0xFFFF;
    }
    return hold;
}

static void one_case(CPU c, uint16_t ret_cs, uint16_t ret_ip, uint16_t limit, uint16_t hold)
{
    uint16_t entry_sp, ds, ss, bx, cx, dx, si, di, bp, es;
    const FidEv *ev;
    int n, call, dispatch, i;
    CPU look;
    uint16_t want;

    c.ip = 0x1340;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    entry_sp = c.sp;
    ds = c.ds;
    ss = c.ss;
    bx = c.bx; cx = c.cx; dx = c.dx;
    si = c.si; di = c.di; bp = c.bp; es = c.es;
    fid_poke16(ds, DG_STACK_LIM, limit);
    fid_poke16(ds, HOLD_OFF, hold);

    fid_run(lifted_fn_0C5D0, CLEANED, &c);

    look = c;
    look.mem = fid_mem[0];
    call = limit <= entry_sp;
    want = expected_ax(ds, ss, entry_sp, hold, call);
    if (mem_read16(&look, ds, HOLD_OFF) != want)
        fid_fail("hold word");

    n = fid_events(0, &ev);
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
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)es;
}

int main(void)
{
    static const uint16_t rets[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t holds[] = { 0, 1, 0xFFFF };
    int i;

    fid_init(0x0C5D0);

    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_ZF);
        c.dir = 1;
        /* limit > SP: ja skips the overflow call. */
        one_case(c, 0x0B29, rets[i], (uint16_t)(0x1000 + 1), holds[i]);
    }
    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_SF | FLAG_OF);
        c.dir = 0;
        /* limit == SP: the overflow call runs. */
        one_case(c, 0x0B29, rets[i], 0x1000, holds[i]);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0 + 4);
        one_case(c, 0x1111, 0x2222, 0, 0x0001);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0xFFFE + 4);
        one_case(c, 0x3333, 0, 0xFFFE, 0);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0;
        c.ss = 0x4000;
        c.sp = (uint16_t)(0x200 + 4);
        one_case(c, 1, 0xFFFF, 0, 0x00FF);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0xFFFF;
        c.ss = 0x5000;
        c.sp = (uint16_t)(0x300 + 4);
        one_case(c, 2, 0x4444, 0xFFFF, 1);
    }
    {
        /* Second push lands on the hold word, then AX loads that word. */
        CPU c = fid_random_cpu();
        c.ds = 0x1800;
        c.ss = 0x1800;
        c.sp = (uint16_t)(HOLD_OFF + 4 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_DF);
        c.dir = 1;
        one_case(c, SEG_0B29, 0x5555, (uint16_t)(HOLD_OFF + 4), 0xBEEF);
    }

    for (i = 0; i < 129; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        uint16_t entry, limit;
        c.sp = (uint16_t)(c.sp + 4);
        if (c.ds == c.ss)
            c.ss = (uint16_t)(c.ss ^ 0x1000);
        entry = (uint16_t)(c.sp - 4);
        limit = (i & 1) ? (uint16_t)(entry + 1) : entry;
        one_case(c, fid_rand16(), ret, limit, (i & 2) ? 0 : (fid_rand16() | 1));
    }

    fid_done("fn_0C5D0");
    return 0;
}
