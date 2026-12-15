/*
 * Fidelity test for fn_016FF. The lifted body is copied verbatim as
 * lifted_fn_016FF. Harness compares the full CPU, the whole memory
 * image, and the interrupt and dispatch logs.
 *
 * The game's dos_int21 lives in runtime16.c, which this binary does
 * not link. The wrapper below is that same one-line call, so the
 * harness records the interrupt.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED dos_set_switch_char

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_016FF(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_016FF");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->ax = (uint16_t)(0x3701);            /* mov ax, 0x3701 */
    cpu->dl = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dl, byte ss:[bp+0x6] */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Run the lifted body once. push/pop/mov do not touch flags; only CF
 * may change, from the interrupt stub. Pops do not erase the stack
 * slots. BP comes back as the entry BP. SP rises by 4. */
static void scratch(const CPU *start, uint16_t ret_ip, uint16_t ret_cs, uint16_t entry_bp)
{
    CPU c = *start;
    uint16_t sp0 = c.sp;
    uint16_t si = c.si, di = c.di;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    uint16_t flags = c.flags;
    int dir = c.dir;
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    fid_in_seed = 0x3701u;
    lifted_fn_016FF(&c);
    if (c.bp != entry_bp)
        fid_fail("bp not restored");
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip)
        fid_fail("cs/sp/ip");
    if (c.si != si || c.di != di || c.es != es || c.ss != ss || c.ds != ds)
        fid_fail("untouched regs");
    if (c.fs != fs || c.gs != gs || c.dir != dir)
        fid_fail("fs/gs/dir");
    if ((uint16_t)(c.flags ^ flags) & (uint16_t)~FLAG_CF)
        fid_fail("flags other than CF changed");
    if (mem_read16(&c, c.ss, sp0) != ret_ip)
        fid_fail("return ip erased");
    if (mem_read16(&c, c.ss, (uint16_t)(sp0 + 2)) != ret_cs)
        fid_fail("return cs erased");
    if (mem_read16(&c, c.ss, (uint16_t)(sp0 - 2)) != entry_bp)
        fid_fail("saved bp erased");
}

static void one_case(CPU c, uint16_t arg, uint16_t ret_cs, uint16_t ret_ip)
{
    uint16_t entry_bx, entry_cx, entry_dx, entry_ds, entry_sp, entry_bp;
    uint16_t expect_dx;
    const FidEv *ev;
    int n, dispatch;

    c.ip = 0x016FF;
    fid_far_frame(&c, &arg, 1, ret_cs, ret_ip);
    entry_sp = c.sp;
    entry_bp = c.bp;
    entry_bx = c.bx;
    entry_cx = c.cx;
    entry_dx = c.dx;
    entry_ds = c.ds;
    /* DL is the argument's low byte. DH is the entry DH, not the
     * argument's high byte. */
    expect_dx = (uint16_t)((entry_dx & 0xFF00) | (arg & 0x00FF));
    scratch(&c, ret_ip, ret_cs, entry_bp);
    fid_run(lifted_fn_016FF, CLEANED, &c);

    n = fid_events(0, &ev);
    dispatch = (ret_ip != 0 && ret_ip != 0xFFFF);
    if (n != (dispatch ? 3 : 2))
        fid_fail("event count");
    if (ev[0].kind != 'I' || ev[0].a != 0x21 || ev[0].b != 0x3701
        || ev[0].sp != (uint16_t)(entry_sp - 2))
        fid_fail("int 21 with ax 0x3701");
    if (ev[1].kind != 'i'
        || ev[1].a != (entry_bx | ((uint32_t)entry_cx << 16))
        || ev[1].b != (expect_dx | ((uint32_t)entry_ds << 16))
        || ev[1].sp != (uint16_t)(entry_sp - 2))
        fid_fail("int register record");
    if (dispatch) {
        if (ev[2].kind != 'D' || ev[2].a != ret_cs || ev[2].b != ret_ip
            || ev[2].sp != (uint16_t)(entry_sp + 4))
            fid_fail("dispatch");
    }
}

int main(void)
{
    static const uint16_t chars[] = { '/', '\\', 0, 0xFF, 'A', 0xAB2F };
    static const uint16_t rets[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t entry_sp[] = { 0, 2, 4, 0xFFFE };
    static const uint16_t stacks[] = { 0, 0xFFFF };
    int i, r, s, k;

    fid_init(0x016FF);
    for (i = 0; i < 6; i++) {
        for (r = 0; r < 3; r++) {
            CPU c = fid_random_cpu();
            c.ss = 0x2000;
            c.sp = (uint16_t)(0x0100 + 6);
            c.dx = 0x5AEE;
            c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
            c.dir = 1;
            one_case(c, chars[i], 0x16FF, rets[r]);
        }
    }
    for (s = 0; s < 4; s++) {
        for (k = 0; k < 2; k++) {
            for (r = 0; r < 3; r++) {
                CPU c = fid_random_cpu();
                c.ss = stacks[k];
                c.sp = (uint16_t)(entry_sp[s] + 6);
                c.dx = 0x5AEE;
                c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
                c.dir = 1;
                one_case(c, '/', 0x16FF, rets[r]);
            }
        }
    }
    for (i = 0; i < 96; i++) {
        CPU c = fid_random_cpu();
        uint16_t arg = fid_rand16();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        one_case(c, arg, fid_rand16(), ret);
    }
    fid_done("fn_016FF");
    return 0;
}
