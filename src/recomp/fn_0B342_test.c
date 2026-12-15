/*
 * Fidelity test for fn_0B342. The lifted body is copied verbatim as
 * lifted_fn_0B342. Harness compares the full CPU, the whole memory
 * image, and the fn_031FF / dispatch log.
 *
 * FID_STUB_031FF records the stack-check call and pops the far frame
 * the body pushed, as the real retf would.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED reset_frame_index

#define INDEX_OFF 0x3C6F

static void lifted_fn_0B342(CPU *cpu)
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

static void one_case(CPU c, uint16_t ret_cs, uint16_t ret_ip, uint16_t limit, uint16_t index)
{
    uint16_t entry_sp, ds;
    const FidEv *ev;
    int n, call, dispatch, i;
    CPU look;

    c.ip = 0x00B2;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    entry_sp = c.sp;
    ds = c.ds;
    fid_poke16(ds, DG_STACK_LIM, limit);
    fid_poke16(ds, INDEX_OFF, index);

    fid_run(lifted_fn_0B342, CLEANED, &c);

    look = c;
    look.mem = fid_mem[0];
    if (mem_read16(&look, ds, INDEX_OFF) != 0)
        fid_fail("frame index was not stored as 0");

    n = fid_events(0, &ev);
    /* cmp limit, sp / ja skips the call. ja is limit > sp. Both
     * values are uint16, so the C compare matches that unsigned test. */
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
}

int main(void)
{
    static const uint16_t rets[] = { 0, 0xFFFF, 0x1234 };
    int i;

    fid_init(0x0B342);

    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_ZF);
        c.dir = 1;
        /* limit > SP: ja skips the overflow call. */
        one_case(c, 0x28FF, rets[i], (uint16_t)(0x1000 + 1), 0xABCD);
    }
    for (i = 0; i < 3; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0x1000 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_SF | FLAG_OF);
        c.dir = 0;
        /* limit == SP: the overflow call runs. */
        one_case(c, 0x28FF, rets[i], 0x1000, 0x0001);
    }

    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0 + 4);
        one_case(c, 0x1111, 0x2222, 0xFFFF, 0x7FFF);
    }
    {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x3000;
        c.sp = (uint16_t)(0xFFFE + 4);
        /* entry SP 0xFFFE, limit 0xFFFE: call runs, retf's first pop wraps. */
        one_case(c, 0x3333, 0, 0xFFFE, 0x8000);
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
        one_case(c, 2, 0x4444, 0xFFFF, 0x0100);
    }
    {
        /* Pushes of the stack check land on the index word, then the store writes 0. */
        CPU c = fid_random_cpu();
        c.ds = 0x1800;
        c.ss = 0x1800;
        c.sp = (uint16_t)(INDEX_OFF + 2 + 4);
        c.flags = (uint16_t)(0x0002 | FLAG_DF);
        c.dir = 1;
        one_case(c, SEG_0B29, 0x5555, (uint16_t)(INDEX_OFF + 2), 0xBEEF);
    }

    for (i = 0; i < 129; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        uint16_t entry, limit;
        c.sp = (uint16_t)(c.sp + 4);
        if (c.ds == c.ss)
            c.ss = (uint16_t)(c.ss ^ 0x1000);
        entry = (uint16_t)(c.sp - 4);
        /* Equal runs the overflow call. entry+1 skips it, except when
         * entry is 0xFFFF and the add wraps. */
        limit = (i & 1) ? (uint16_t)(entry + 1) : entry;
        one_case(c, fid_rand16(), ret, limit, fid_rand16() | 1);
    }

    fid_done("fn_0B342");
    return 0;
}
