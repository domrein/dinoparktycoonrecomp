/*
 * Fidelity test for fn_02522. The lifted body is copied verbatim as
 * lifted_fn_02522. Harness compares the full CPU, the whole memory
 * image, and the call log.
 *
 * fn_02530 is the INT 10h dispatcher. This binary does not link it.
 * The stub records AH and BL, drops the near return the caller pushed,
 * and plants the registers a BIOS call can change. stub_bl is the BL
 * the BIOS call returns.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED ega_memory_code

static uint8_t stub_bl;

void fn_02530(CPU *cpu)
{
    uint32_t r;
    fid_rec(cpu, 'C', 0x02530, ((uint32_t)cpu->ah << 8) | cpu->bl);
    cpu->sp = (uint16_t)(cpu->sp + 2);
    r = fid_input();
    cpu->ax = (uint16_t)r;
    cpu->bh = (uint8_t)(r >> 16);
    cpu->bl = stub_bl;
    cpu->cx = (uint16_t)fid_input();
    cpu->dx = (uint16_t)fid_input();
    cpu->flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_ZF);
}

static void lifted_fn_02522(CPU *cpu)
{
    cpu->cs = SEG_0000;
    RECOMP_ENTER("fn_02522");
    cpu->ah = (uint8_t)(0x12);               /* mov ah, 0x12 */
    cpu->bl = (uint8_t)(0x10);               /* mov bl, 0x10 */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_02530(cpu);                           /* call 0x000E */
    cpu->al = (uint8_t)(cpu->bl);            /* mov al, bl */
    cpu->al = (uint8_t)(flags_add8(cpu, cpu->al, 0xF0)); /* add al, 0xF0 */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->sp += 2; return;                    /* ret */
}

/* AH is 0 and AL is BL+0xF0. Flags are the add's flags; DF planted by
 * the stub survives the add. The near ret does not erase the return word. */
static void scratch(const CPU *start, uint16_t ret_ip)
{
    CPU c = *start;
    CPU flags;
    uint16_t sp0 = c.sp;
    uint16_t si = c.si, di = c.di, bp = c.bp;
    uint16_t es = c.es, ss = c.ss, ds = c.ds;
    uint16_t fs = c.fs, gs = c.gs;
    uint16_t ip = c.ip;
    int dir = c.dir;
    c.mem = fid_mem[0];
    fid_side = 0;
    fid_nlog[0] = 0;
    fid_in_seed = 0x2522u;
    lifted_fn_02522(&c);
    memset(&flags, 0, sizeof flags);
    flags.flags = (uint16_t)(0x0002 | FLAG_DF | FLAG_CF | FLAG_ZF);
    flags.al = flags_add8(&flags, stub_bl, 0xF0);
    if (c.ah != 0 || c.al != flags.al || c.bl != stub_bl)
        fid_fail("ax/bl");
    if (c.flags != flags.flags)
        fid_fail("add flags");
    if (c.cs != SEG_0000 || c.sp != (uint16_t)(sp0 + 2) || c.ip != ip)
        fid_fail("cs/sp/ip");
    if (c.si != si || c.di != di || c.bp != bp || c.es != es || c.ss != ss || c.ds != ds)
        fid_fail("untouched regs");
    if (c.fs != fs || c.gs != gs || c.dir != dir)
        fid_fail("fs/gs/dir");
    if (mem_read16(&c, c.ss, sp0) != ret_ip)
        fid_fail("return ip erased");
}

static void one_case(CPU c, uint16_t ret_ip)
{
    uint16_t entry_sp;
    const FidEv *ev;
    int n;

    c.ip = 0x02522;
    fid_near_frame(&c, NULL, 0, ret_ip);
    entry_sp = c.sp;
    scratch(&c, ret_ip);
    fid_run(lifted_fn_02522, CLEANED, &c);

    n = fid_events(0, &ev);
    if (n != 1)
        fid_fail("event count");
    if (ev[0].kind != 'C' || ev[0].a != 0x02530 || ev[0].b != 0x1210
        || ev[0].sp != (uint16_t)(entry_sp - 2))
        fid_fail("call fn_02530 with ah 0x12 bl 0x10");
}

int main(void)
{
    static const uint8_t bls[] = { 0x10, 0, 1, 2, 3, 0x0F, 0x11, 0xFF };
    static const uint16_t entry_sp[] = { 0, 2, 0xFFFE };
    static const uint16_t stacks[] = { 0, 0xFFFF };
    static const uint8_t wrap_bl[] = { 0x10, 0, 0xFF };
    int i, s, k;

    fid_init(0x02522);
    for (i = 0; i < 8; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x2000;
        c.sp = (uint16_t)(0x0100 + 2);
        c.ax = 0xABCD;
        c.bx = 0xBEEF;
        c.flags = (uint16_t)(0x0002 | FLAG_CF | FLAG_PF | FLAG_AF | FLAG_ZF | FLAG_SF | FLAG_OF);
        c.dir = 0;
        stub_bl = bls[i];
        one_case(c, 0x1234);
    }
    for (s = 0; s < 3; s++) {
        for (k = 0; k < 2; k++) {
            for (i = 0; i < 3; i++) {
                CPU c = fid_random_cpu();
                c.ss = stacks[k];
                c.sp = (uint16_t)(entry_sp[s] + 2);
                c.ax = 0xABCD;
                c.bx = 0xBEEF;
                stub_bl = wrap_bl[i];
                one_case(c, 0x1234);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x2000;
        c.sp = (uint16_t)(0x0200 + 2);
        c.ax = 0xABCD;
        c.bx = 0xBEEF;
        stub_bl = (i == 0) ? 0x10 : 3;
        one_case(c, (i == 0) ? 0 : 0xFFFF);
    }
    for (i = 0; i < 108; i++) {
        CPU c = fid_random_cpu();
        stub_bl = (uint8_t)fid_rand16();
        one_case(c, fid_rand16());
    }
    fid_done("fn_02522");
    return 0;
}
