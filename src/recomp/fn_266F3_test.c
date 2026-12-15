/*
 * Fidelity test for fn_266F3. The lifted body is copied verbatim as
 * lifted_fn_266F3. Harness compares the full CPU, the whole memory
 * image, and the call log. fn_031FF is stubbed.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED mark_screen_entered

#define FLAG_OFF 0xA8B8
#define LIM_OFF  0x3DE4

static void lifted_fn_266F3(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_266F3");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_26544_0001BA;   /* ja 0x01BA */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_26544_0001BA:;
    mem_write16(cpu, cpu->ds, 0xA8B8, (uint16_t)(0x1)); /* mov word ds:[0xA8B8], 0x1 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static uint16_t word_at(uint16_t ds, uint16_t off)
{
    uint32_t a = seg_off(ds, off);
    return (uint16_t)(fid_mem[0][a] | ((uint16_t)fid_mem[0][a + 1] << 8));
}

static void one_case(uint16_t limit, uint16_t flag, uint16_t ds, uint16_t ss,
                     uint16_t sp_before, uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();

    c.ds = ds;
    c.ss = ss;
    c.sp = sp_before;
    c.ip = 0x0563;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    fid_poke16(ds, LIM_OFF, limit);
    fid_poke16(ds, FLAG_OFF, flag);
    fid_run(lifted_fn_266F3, CLEANED, &c);
    if (word_at(ds, FLAG_OFF) != 1)
        fid_fail("flag");
}

int main(void)
{
    int i;
    const uint16_t flags0[3] = { 0, 1, 0xBEEF };

    fid_init(0x266F3);
    for (i = 0; i < 3; i++) {
        one_case(0x1FFD, flags0[i], 0x1000, 0x2000, 0x2000, SEG_2619, 0xFFFF);
        one_case(0x1FFC, flags0[i], 0x1000, 0x2000, 0x2000, SEG_2619, 0xFFFF);
    }
    one_case(0x0000, 0, 0x1000, 0x2000, 0x0004, SEG_2619, 0xFFFF);
    one_case(0xFFFE, 0, 0x1000, 0x2000, 0x0002, SEG_2619, 0x1234);
    one_case(0x1FFD, 5, 0x0000, 0x2000, 0x2000, SEG_2619, 0xFFFF);
    one_case(0x1FFD, 5, 0xFFFF, 0x2000, 0x2000, SEG_2619, 0xFFFF);
    /* Second push covers the flag. The store still writes 1. */
    one_case(0xA8BC, 0xBEEF, 0x2000, 0x2000, 0xA8C0, SEG_2619, 0xFFFF);
    /* First push covers the flag. The store still writes 1. */
    one_case(0xA8BA, 0xBEEF, 0x2000, 0x2000, 0xA8BE, SEG_2619, 0xFFFF);
    for (i = 0; i < 128; i++) {
        CPU c = fid_random_cpu();
        uint16_t ds = c.ds;
        uint16_t ss = c.ss;
        if (ds == ss)
            ss = (uint16_t)(ss ^ 0x1000);
        one_case(fid_rand16(), fid_rand16(), ds, ss, c.sp, fid_rand16(), fid_rand16());
    }
    fid_done("fn_266F3");
    return 0;
}
