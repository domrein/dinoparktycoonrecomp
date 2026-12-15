/*
 * Fidelity test for fn_10F4A. The lifted body is copied verbatim as
 * lifted_fn_10F4A. Harness compares the full CPU, the whole memory
 * image, and the call log. fn_031FF is stubbed.
 */
#define FID_STUB_031FF
#include "gen/recomp_all.h"
#include "test/harness.h"

#define CLEANED font_line_height

#define FONT_PTR 0xA2DA
#define LIM_OFF  0x3DE4
#define FONT_H   0x10

static void lifted_fn_10F4A(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_10F4A");
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_10F4A_00000B;   /* ja 0x000B */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_10F4A_00000B:;
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xA2DA); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xA2DA + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xA2DA] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x10))); /* mov ax, word es:[bx+0x10] */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void one_case(uint16_t limit, uint16_t font_off, uint16_t font_seg,
                     uint16_t height, uint16_t ds, uint16_t ss,
                     uint16_t sp_before, uint16_t ret_cs, uint16_t ret_ip)
{
    CPU c = fid_random_cpu();
    uint16_t h_off;

    c.ds = ds;
    c.ss = ss;
    c.sp = sp_before;
    c.ip = 0x046A;
    fid_far_frame(&c, NULL, 0, ret_cs, ret_ip);
    fid_poke16(ds, LIM_OFF, limit);
    fid_poke16(ds, FONT_PTR, font_off);
    fid_poke16(ds, (uint16_t)(FONT_PTR + 2), font_seg);
    h_off = (uint16_t)(font_off + FONT_H);
    if (h_off != 0xFFFF)
        fid_poke16(font_seg, h_off, height);
    fid_run(lifted_fn_10F4A, CLEANED, &c);
}

int main(void)
{
    int i;
    const uint16_t heights[3] = { 0, 0x0C, 0xFFFF };

    fid_init(0x10F4A);
    for (i = 0; i < 3; i++) {
        one_case(0x1FFD, 0x1000, 0x3000, heights[i], 0x1000, 0x2000, 0x2000, SEG_10AE, 0xFFFF);
        one_case(0x1FFC, 0x1000, 0x3000, heights[i], 0x1000, 0x2000, 0x2000, SEG_10AE, 0xFFFF);
    }
    one_case(0x0000, 0x1000, 0x3000, 0x0C, 0x1000, 0x2000, 0x0004, SEG_10AE, 0xFFFF);
    one_case(0xFFFE, 0x1000, 0x3000, 0x0C, 0x1000, 0x2000, 0x0002, SEG_10AE, 0x1234);
    one_case(0x1FFD, 0x1000, 0x3000, 8, 0x0000, 0x2000, 0x2000, SEG_10AE, 0xFFFF);
    one_case(0x1FFD, 0x1000, 0x3000, 8, 0xFFFF, 0x2000, 0x2000, SEG_10AE, 0xFFFF);
    /* Both pushes cover the font pointer: BX is 0xFFFF and ES is SEG_10AE. */
    one_case(0xA2DE, 0xBEEF, 0x1111, 0x0C, 0x2000, 0x2000, 0xA2E2, SEG_10AE, 0xFFFF);
    /* Second push covers the height word, so AX is 0xFFFF. */
    one_case(0x5000, 0x4FEC, 0x2000, 0xBEEF, 0x2000, 0x2000, 0x5004, SEG_10AE, 0xFFFF);
    /* First push covers the height word, so AX is SEG_10AE. */
    one_case(0x5000, 0x4FEE, 0x2000, 0xBEEF, 0x2000, 0x2000, 0x5004, SEG_10AE, 0xFFFF);
    for (i = 0; i < 127; i++) {
        CPU c = fid_random_cpu();
        uint16_t ds = c.ds;
        uint16_t ss = c.ss;
        uint16_t font_off = fid_rand16();
        if (ds == ss)
            ss = (uint16_t)(ss ^ 0x1000);
        if ((uint16_t)(font_off + FONT_H) == 0xFFFF)
            font_off = (uint16_t)(font_off + 2);
        one_case(fid_rand16(), font_off, fid_rand16(), fid_rand16(), ds, ss, c.sp,
                 fid_rand16(), fid_rand16());
    }
    fid_done("fn_10F4A");
    return 0;
}
