/*
 * Fidelity test for fn_0C596. The lifted body is copied verbatim as
 * lifted_fn_0C596. Harness compares the full CPU, the whole memory
 * image, and the call log. fn_031FF is stubbed.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED hold_park_update

#define HOLD_OFF  0x3C60
#define COUNT_OFF 0x3D17
#define LIM_OFF   0x3DE4

static void lifted_fn_0C596(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0C596");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0C596_00000B;   /* ja 0x000B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0C596_00000B:;
    mem_write16(cpu, cpu->ds, 0x3C60, (uint16_t)(0x1)); /* mov word ds:[0x3C60], 0x1 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3D17, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0x3D17), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0x3D17] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static uint16_t word_at(uint16_t ds, uint16_t off)
{
    uint32_t a = seg_off(ds, off);
    return (uint16_t)(fid_mem[0][a] | ((uint16_t)fid_mem[0][a + 1] << 8));
}

/* The increment reads the count after the stack-check pushes. A push
 * that lands on that word supplies the value that is incremented. */
static uint16_t expected_count(uint16_t entry, uint16_t ds, uint16_t ss,
                               uint16_t limit, uint16_t count)
{
    if (limit <= entry && ds == ss) {
        if (COUNT_OFF == (uint16_t)(entry - 2))
            count = SEG_0B29;
        else if (COUNT_OFF == (uint16_t)(entry - 4))
            count = 0xFFFF;
    }
    return (uint16_t)(count + 1);
}

static void one_case(uint16_t limit, uint16_t hold, uint16_t count,
                     uint16_t ds, uint16_t ss, uint16_t sp_before,
                     uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    uint16_t entry;

    c.ds = ds;
    c.ss = ss;
    c.sp = sp_before;
    c.ip = 0x1306;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    entry = c.sp;
    fid_poke16(ds, LIM_OFF, limit);
    fid_poke16(ds, HOLD_OFF, hold);
    fid_poke16(ds, COUNT_OFF, count);
    fid_run(lifted_fn_0C596, CLEANED, &c);
    if (word_at(ds, HOLD_OFF) != 1)
        fid_fail("hold");
    if (word_at(ds, COUNT_OFF) != expected_count(entry, ds, ss, limit, count))
        fid_fail("count");
}

int main(void)
{
    int i;
    const uint16_t counts[3] = { 0, 1, 0xFFFF };

    fid_init(0x0C596);
    for (i = 0; i < 3; i++) {
        one_case(0x1FFD, 0, counts[i], 0x1000, 0x2000, 0x2000, SEG_0B29, 0xFFFF);
        one_case(0x1FFC, 0, counts[i], 0x1000, 0x2000, 0x2000, SEG_0B29, 0xFFFF);
    }
    one_case(0x0000, 0, 1, 0x1000, 0x2000, 0x0004, SEG_0B29, 0xFFFF);
    one_case(0xFFFE, 0, 0, 0x1000, 0x2000, 0x0002, SEG_0B29, 0x1234);
    one_case(0x1FFD, 0, 5, 0x0000, 0x2000, 0x2000, SEG_0B29, 0xFFFF);
    one_case(0x1FFD, 0, 5, 0xFFFF, 0x2000, 0x2000, SEG_0B29, 0xFFFF);
    /* First push covers the hold word. The store still writes 1. */
    one_case(0x3C62, 0xBEEF, 4, 0x2000, 0x2000, 0x3C66, SEG_0B29, 0xFFFF);
    /* Second push covers the count, so the increment starts from 0xFFFF. */
    one_case(0x3D1B, 0, 0xBEEF, 0x2000, 0x2000, 0x3D1F, SEG_0B29, 0xFFFF);
    /* First push covers the count, so the increment starts from SEG_0B29. */
    one_case(0x3D19, 0, 0xBEEF, 0x2000, 0x2000, 0x3D1D, SEG_0B29, 0xFFFF);
    for (i = 0; i < 127; i++) {
        CPU c = fid_random_cpu();
        uint16_t ds = c.ds;
        uint16_t ss = c.ss;
        if (ds == ss)
            ss = (uint16_t)(ss ^ 0x1000);
        one_case(fid_rand16(), fid_rand16(), fid_rand16(), ds, ss, c.sp,
                 fid_rand16(), fid_rand16());
    }
    fid_done("fn_0C596");
    return 0;
}
