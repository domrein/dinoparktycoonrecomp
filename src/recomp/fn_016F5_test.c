/*
 * Fidelity test for fn_016F5. The lifted body is copied verbatim as
 * lifted_fn_016F5. Harness compares the full CPU, the whole memory
 * image, and the interrupt and dispatch logs.
 *
 * The game's dos_int21 lives in runtime16.c, which this binary does
 * not link. The wrapper below is that same one-line call, so the
 * harness records the interrupt.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED dos_get_switch_char

void dos_int21(CPU *cpu) { int_handler(cpu, 0x21); }

static void lifted_fn_016F5(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_016F5");
    cpu->ax = (uint16_t)(0x3700);            /* mov ax, 0x3700 */
    dos_int21(cpu);                          /* int 0x21 */
    cpu->al = (uint8_t)(cpu->dl);            /* mov al, dl */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Run the lifted body once and check the contract the caller uses:
 * AH is 0, AL is the DL the interrupt returned, CS stays SEG_0000,
 * SP rises by 4, and nothing else the caller could read moves.
 * mov al / mov ah do not touch flags; only CF may change, from the
 * interrupt stub. Pops do not erase the return words. */
static void scratch(const CPU *start, uint16_t ret_ip, uint16_t ret_cs)
{
    CPU c = *start;
    uint16_t sp0 = c.sp;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    uint16_t flags = c.flags;
    int dir = c.dir;
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    fid_in_seed = 0x3700u;
    lifted_fn_016F5(&c);
    if (c.ah != 0 || c.al != (uint8_t)c.dl || c.ax != (uint16_t)c.al)
        fid_fail("ax is not the zero-extended switch character");
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 4) || c.ip != ip)
        fid_fail("cs/sp/ip");
    if (c.si != si || c.di != di || c.bp != bp || c.es != es || c.ss != ss || c.ds != ds)
        fid_fail("untouched regs");
    if (c.fs != fs || c.gs != gs || c.dir != dir)
        fid_fail("fs/gs/dir");
    if ((uint16_t)(c.flags ^ flags) & (uint16_t)~FLAG_CF)
        fid_fail("flags other than CF changed");
    if (mem_read16(&c, c.ss, sp0) != ret_ip)
        fid_fail("return ip erased");
    if (mem_read16(&c, c.ss, (uint16_t)(sp0 + 2)) != ret_cs)
        fid_fail("return cs erased");
}

static void one_case(CPU c, uint16_t ret_cs, uint16_t ret_ip)
{
    uint16_t entry_bx, entry_cx, entry_dx, entry_ds, entry_sp;
    const FidEv *ev;
    int n, dispatch;

    c.ip = 0x016F5;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    entry_sp = c.sp;
    entry_bx = c.bx;
    entry_cx = c.cx;
    entry_dx = c.dx;
    entry_ds = c.ds;
    scratch(&c, ret_ip, ret_cs);
    fid_run(lifted_fn_016F5, CLEANED, &c);

    n = fid_events(0, &ev);
    dispatch = (ret_ip != 0 && ret_ip != 0xFFFF);
    if (n != (dispatch ? 3 : 2))
        fid_fail("event count");
    if (ev[0].kind != 'I' || ev[0].a != 0x21 || ev[0].b != 0x3700 || ev[0].sp != entry_sp)
        fid_fail("int 21 with ax 0x3700");
    if (ev[1].kind != 'i'
        || ev[1].a != (entry_bx | ((uint32_t)entry_cx << 16))
        || ev[1].b != (entry_dx | ((uint32_t)entry_ds << 16))
        || ev[1].sp != entry_sp)
        fid_fail("int register record");
    if (dispatch) {
        if (ev[2].kind != 'D' || ev[2].a != ret_cs || ev[2].b != ret_ip
            || ev[2].sp != (uint16_t)(entry_sp + 4))
            fid_fail("dispatch");
    }
}

int main(void)
{
    static const uint16_t rets[] = { 0, 0xFFFF, 0x1234 };
    static const uint16_t entry_sp[] = { 0x0100, 0, 2, 4, 0xFFFE };
    static const uint16_t dss[] = { 0, 0xFFFF };
    int i;

    fid_init(0x016F5);
    for (i = 0; i < 3; i++) {
        for (int s = 0; s < 5; s++) {
            for (int d = 0; d < 2; d++) {
                CPU c = fid_random_cpu();
                c.ss = 0x2000;
                c.sp = (uint16_t)(entry_sp[s] + 4);
                c.ds = dss[d];
                c.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
                c.dir = 1;
                one_case(c, 0x16F5, rets[i]);
            }
        }
    }
    for (i = 0; i < 110; i++) {
        CPU c = fid_random_cpu();
        uint16_t ret = (i % 3 == 0) ? 0xFFFF : (i % 3 == 1) ? 0 : fid_rand16();
        c.sp = (uint16_t)(c.sp + 4);
        one_case(c, fid_rand16(), ret);
    }
    fid_done("fn_016F5");
    return 0;
}
